#include <windows.h>
#include <string.h>
#include <wchar.h>

// Resolve the required NVAPI interfaces from the installed x64 driver.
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

// EDID bytes 8-11 encode the manufacturer and little-endian product code.
typedef struct {
    const WCHAR *id;
    BYTE edid[4];
    BYTE source, vcp, dp, hdmi1, hdmi2;
} Monitor;

static const Monitor monitors[] = {
    {L"DELD0E6", {0x10,0xAC,0xE6,0xD0}, 0x51, 0x60, 15, 17, 18},
    {L"DEL40EA", {0x10,0xAC,0xEA,0x40}, 0x51, 0x60, 15, 17,  0},
    {L"DELA0EC", {0x10,0xAC,0xEC,0xA0}, 0x51, 0x60, 15, 17,  0},
    {L"GSM5C33", {0x1E,0x6D,0x33,0x5C}, 0x50, 0xF4, 0xD0, 0x90, 0x91},
};

static BOOL matches(const Monitor *monitor, const BYTE *edid) {
    BYTE sum = 0;
    for (int i = 0; i < 128; ++i) sum += edid[i];
    return sum == 0 && !memcmp(edid + 8, monitor->edid, sizeof(monitor->edid));
}

const WCHAR *switch_input(WCHAR *command) {
    WCHAR *input = wcschr(command, L' ');
    if (!input) return L"Expected a monitor ID and input in monitor.ini.";
    *input++ = 0;
    const Monitor *monitor = NULL;
    for (size_t i = 0; i < ARRAYSIZE(monitors); ++i) {
        if (!lstrcmpiW(command, monitors[i].id)) {
            monitor = &monitors[i];
            break;
        }
    }
    if (!monitor) return L"Unknown monitor ID. Check monitor.ini against monitor.example.ini.";
    BYTE value = 0;
    if (!lstrcmpiW(input, L"DP")) value = monitor->dp;
    else if (!lstrcmpiW(input, L"HDMI1")) value = monitor->hdmi1;
    else if (!lstrcmpiW(input, L"HDMI2")) value = monitor->hdmi2;
    if (!value) return L"Unsupported input for this monitor. Check monitor.ini.";

    Query query = load_nvapi();
    if (!query) return L"Input switching requires the 64-bit NVIDIA display driver.";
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
            if (read(gpus[i], bit, &edid) != 0 || !matches(monitor, edid.data)) continue;
            if (target) return L"Multiple matching monitors found. No input changed.";
            target = gpus[i];
            port = bit;
        }
    }
    if (!target) return L"The configured monitor is unavailable on NVIDIA outputs.";

    // DDC/CI Set VCP Feature. Include the destination address in the checksum.
    BYTE packet[] = {monitor->source, 0x84, 0x03, monitor->vcp, 0, value, 0x6E};
    for (int i = 0; i < 6; ++i) packet[6] ^= packet[i];
    I2cV3 request = {0};
    request.version = (3u << 16) | sizeof(request);
    request.displayMask = port;
    request.isDdcPort = 1;
    request.deviceAddress = 0x6E;
    request.data = packet;
    request.size = sizeof(packet);
    request.speed = 0xFFFF;
    return write(target, &request) == 0 ? NULL : L"NVIDIA could not send the input command.";
}
