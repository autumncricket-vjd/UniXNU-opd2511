// SPDX-License-Identifier: BSD-2-Clause-Patent
// macOS: registers the software AES-CBC provider (UniXNU drivers/SoftwareAES, NativeAES, an IOAESAccelerator of the original
// IOCryptoAcceleratorFamily). AppleImage4 starts on the device tree's "defaults" node and, in kmod_expert_finalize, waits for an
// IOAESAccelerator service without a limit while it holds its expert lock (26C5035r and 24A446 alike). This board has no AES engine node
// (an Apple SoC's AppleS8000AES matches "aes,s8000"), so the wait never ended: "defaults" never finished matching, IOKit never went quiet,
// and the network configuration, the TimeSync clock manager and through it WindowServer waited on that (macOS run29/run30). NativeAES
// registers itself after its known-answer test passes; it serves software keys only and refuses hardware key selectors.
#include <IOKit/IOLib.h>
#include <IOKit/IOKitKeys.h>
#include <IOKit/IODeviceTreeSupport.h>
#include <IOKit/IOPlatformExpert.h>
#include <IOKit/IOService.h>
#include <libkern/c++/OSData.h>
#include <libkern/c++/OSMetaClass.h>
#include <libkern/c++/OSString.h>
#include <libkern/OSKextLib.h>
#include <kern/thread.h>
#include <string.h>

extern kmod_info_t g_kernel_kmod_info;
extern "C" void native_aes_static_init(void) __asm__("__GLOBAL__sub_I_NativeAES.cpp");
// 0 not run, 1 started (NativeAES registered itself), negative: the step that failed.
extern "C" volatile int sheng_software_aes_state = 0;

namespace {

void fail(int step)
{
    sheng_software_aes_state = -step;
    IOLog("SoftwareAES: not started (%d)\n", -step);
    thread_terminate(current_thread());
}

void worker(void *, wait_result_t)
{
    // The family has no personality on this board; loading it makes the parent class before NativeAES registers.
    const OSReturn loaded = OSKextLoadKextWithIdentifier("com.apple.iokit.IOCryptoAcceleratorFamily");
    if (loaded != kOSReturnSuccess && loaded != kOSKextReturnStartStopError) fail(1);
    void *handle = OSMetaClass::preModLoad(g_kernel_kmod_info.name);
    if (!handle) fail(2);
    native_aes_static_init();
    if (OSMetaClass::postModLoad(handle)) fail(3);
    OSObject *object = OSMetaClass::allocClassWithName("NativeAES");
    IOService *aes = OSDynamicCast(IOService, object);
    IOService *parent = IOService::getResourceService();
    if (!aes || !parent || !aes->init()) {OSSafeReleaseNULL(object); fail(4);}
    if (!aes->attach(parent)) {aes->release(); fail(5);}
    // NativeAES::start runs the NIST known-answer tests and registers the service only when they pass.
    if (!aes->start(parent)) {aes->detach(parent); aes->release(); fail(6);}
    aes->release();
    sheng_software_aes_state = 1;
    IOLog("SoftwareAES: IOAESAccelerator registered\n");
    thread_terminate(current_thread());
}

}  // namespace

// Publish a deterministic 10-character Apple Silicon style serial number derived from /chosen/unique-chip-id
// if the device tree did not provide one. AppleAccount (AADeviceInfo / AALoginAccountRequest) and Absinthe NAC
// require a non-empty IOPlatformSerialNumber on IOPlatformExpertDevice.
static void publishDerivedPlatformSerial(void)
{
    IOPlatformExpert *platform = IOService::getPlatform();
    if (!platform) return;
    IORegistryEntry *expertDev = platform->getProvider();
    if (expertDev && expertDev->getProperty(kIOPlatformSerialNumberKey) != nullptr) return;
    if (!expertDev && platform->getProperty(kIOPlatformSerialNumberKey) != nullptr) return;

    uint64_t seed = 0;
    if (IORegistryEntry *chosen = IORegistryEntry::fromPath("/chosen", gIODTPlane)) {
        if (OSData *id = OSDynamicCast(OSData, chosen->getProperty("unique-chip-id"))) {
            if (id->getLength() >= sizeof(seed)) {
                memcpy(&seed, id->getBytesNoCopy(), sizeof(seed));
            }
        }
        chosen->release();
    }
    if (!seed) return;

    static const char kAlphabet[] = "0123456789CDFGHJKLMNPQRSTVWXYZ"; // 30-char Apple serial alphabet (no I/O/A/B/E/U)
    constexpr unsigned kAlphaLen = sizeof(kAlphabet) - 1;
    uint64_t h = 0xcbf29ce484222325ull;
    for (unsigned i = 0; i < 8; ++i) {
        h = (h ^ ((seed >> (8 * i)) & 0xffu)) * 0x100000001b3ull;
    }
    char serial[11];
    // Mix FNV-1a + splitmix64 steps so all 10 characters are well-distributed and start with a letter.
    for (unsigned i = 0; i < 10; ++i) {
        h += 0x9e3779b97f4a7c15ull;
        uint64_t z = h;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
        z = z ^ (z >> 31);
        if (i == 0) {
            serial[i] = kAlphabet[10u + (unsigned)(z % (kAlphaLen - 10u))];
        } else {
            serial[i] = kAlphabet[(unsigned)(z % kAlphaLen)];
        }
    }
    serial[10] = '\0';

    if (OSString *s = OSString::withCString(serial)) {
        if (expertDev) expertDev->setProperty(kIOPlatformSerialNumberKey, s);
        platform->setProperty(kIOPlatformSerialNumberKey, s);
        s->release();
    }
    if (IORegistryEntry *dtRoot = IORegistryEntry::fromPath("/", gIODTPlane)) {
        if (dtRoot->getProperty("serial-number") == nullptr) {
            if (OSData *d = OSData::withBytes(serial, sizeof(serial))) {
                dtRoot->setProperty("serial-number", d);
                d->release();
            }
        }
        if (dtRoot->getProperty(kIOPlatformSerialNumberKey) == nullptr) {
            if (OSString *s = OSString::withCString(serial)) {
                dtRoot->setProperty(kIOPlatformSerialNumberKey, s);
                s->release();
            }
        }
        if (dtRoot->getProperty("mlb-serial-number") == nullptr) {
            char mlb[18];
            uint64_t mh = h ^ 0x6d6c623137736572ull;
            mlb[0] = 'C'; mlb[1] = '0'; mlb[2] = '2';
            for (unsigned i = 3; i < 17; ++i) {
                mh += 0x9e3779b97f4a7c15ull;
                uint64_t z = mh;
                z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
                z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
                z = z ^ (z >> 31);
                mlb[i] = kAlphabet[(unsigned)(z % kAlphaLen)];
            }
            mlb[17] = '\0';
            if (OSData *md = OSData::withBytes(mlb, sizeof(mlb))) {
                dtRoot->setProperty("mlb-serial-number", md);
                md->release();
            }
        }
        dtRoot->release();
    }
    if (IORegistryEntry *chosen = IORegistryEntry::fromPath("/chosen", gIODTPlane)) {
        if (chosen->getProperty("mac-address-wifi0") == nullptr) {
            uint64_t mh = 0xcbf29ce484222325ull;
            for (unsigned i = 0; i < 8; ++i) mh = (mh ^ ((seed >> (8 * i)) & 0xffu)) * 0x100000001b3ull;
            uint8_t mac[6];
            for (unsigned i = 0; i < 6; ++i) mac[i] = (uint8_t)(mh >> (8 * i));
            mac[0] = (uint8_t)((mac[0] & 0xfe) | 0x02);
            chosen->setProperty("mac-address-wifi0", mac, 6);
        }
        chosen->release();
    }
    IOLog("SoftwareAES: published IOPlatformSerialNumber=%s\n", serial);
}

// The board entry (LegacyDisplayProbe.cpp's late probes), macOS only.
extern "C" void sheng_software_aes_probe(void)
{
    publishDerivedPlatformSerial();
    thread_t thread = nullptr;
    if (kernel_thread_start(worker, nullptr, &thread) == KERN_SUCCESS) thread_deallocate(thread);
    else sheng_software_aes_state = -7;
}
