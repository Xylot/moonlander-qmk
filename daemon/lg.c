#include <windows.h>

// Only the NVAPI interfaces used by the 27GR95QE. Load the driver lazily
// so other monitors work without NVIDIA software or a separate SDK.
typedef struct {
    DWORD version;
    BYTE data[256];
} EdidV1;

typedef struct {
    DWORD version, displayMask;
    BYTE isDdcPort, deviceAddress;
    BYTE *reg;
    DWORD regSize;
    BYTE *data;
    DWORD size, speed, speedKhz;
    BYTE portId;
    DWORD usePortId;
} I2cV3;

typedef void *(__cdecl *Query)(DWORD);
typedef int (__cdecl *Initialize)(void);
typedef int (__cdecl *EnumGpus)(void **, DWORD *);
typedef int (__cdecl *Outputs)(void *, DWORD *);
typedef int (__cdecl *ReadEdid)(void *, DWORD, EdidV1 *);
typedef int (__cdecl *WriteI2c)(void *, I2cV3 *);

static Query load_nvapi(void) {
    static Query ready;
    if (ready) return ready;
    HMODULE dll = LoadLibraryExW(L"nvapi64.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!dll) return NULL;
    union { FARPROC proc; Query query; } entry;
    entry.proc = GetProcAddress(dll, "nvapi_QueryInterface");
    Initialize init = entry.query ? (Initialize)entry.query(0x0150E828) : NULL;
    if (!init || init() != 0) {
        FreeLibrary(dll);
        return NULL;
    }
    ready = entry.query;
    return ready;
}

// Output masks can change when a monitor reconnects. Only send a command
// if exactly one connected display has a valid GSM5C33 EDID.
static BOOL is_lg(const BYTE *edid) {
    BYTE sum = 0;
    for (int i = 0; i < 128; ++i) sum += edid[i];
    return sum == 0 && edid[8] == 0x1E && edid[9] == 0x6D &&
           edid[10] == 0x33 && edid[11] == 0x5C;
}

const WCHAR *switch_lg(const WCHAR *input) {
    BYTE value;
    if (!lstrcmpiW(input, L"DP")) value = 0xD0;
    else if (!lstrcmpiW(input, L"HDMI1")) value = 0x90;
    else if (!lstrcmpiW(input, L"HDMI2")) value = 0x91;
    else return L"Expected DP, HDMI1 or HDMI2 for LG GSM5C33.";

    Query query = load_nvapi();
    if (!query) return L"LG switching requires the 64-bit NVIDIA display driver.";
    EnumGpus enumerate = (EnumGpus)query(0xE5AC921F);
    Outputs outputs = (Outputs)query(0x1730BFC9);
    ReadEdid read = (ReadEdid)query(0x37D32E69);
    WriteI2c write = (WriteI2c)query(0xE812EB07);
    void *gpus[64], *target = NULL;
    DWORD count = 0, port = 0;
    if (!enumerate || !outputs || !read || !write || enumerate(gpus, &count) != 0)
        return L"Unable to query NVIDIA display outputs.";
    for (DWORD i = 0; i < count; ++i) {
        DWORD mask;
        if (outputs(gpus[i], &mask) != 0) continue;
        for (DWORD bit = 1; bit; bit <<= 1) {
            if (!(mask & bit)) continue;
            EdidV1 edid = {(1u << 16) | sizeof(EdidV1)};
            if (read(gpus[i], bit, &edid) != 0 || !is_lg(edid.data)) continue;
            if (target) return L"Multiple LG GSM5C33 monitors found. No input changed.";
            target = gpus[i];
            port = bit;
        }
    }
    if (!target) return L"LG GSM5C33 is unavailable on NVIDIA outputs.";

    // LG input selection uses DDC source 0x50 and VCP 0xF4.
    BYTE packet[] = {0x50, 0x84, 0x03, 0xF4, 0, value, 0x6E};
    for (int i = 0; i < 6; ++i) packet[6] ^= packet[i];
    I2cV3 request = {0};
    request.version = (3u << 16) | sizeof(request);
    request.displayMask = port;
    request.isDdcPort = 1;
    request.deviceAddress = 0x6E;
    request.data = packet;
    request.size = sizeof(packet);
    request.speed = 0xFFFF;
    return write(target, &request) == 0 ? NULL : L"NVIDIA could not send the LG input command.";
}
