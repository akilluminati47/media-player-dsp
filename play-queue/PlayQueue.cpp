// PlayQueue.exe: opens the new Media Player on its Play queue page.
//
// Media Player has no link to that page, so this starts Media Player (or
// brings it up if it's open) and asks the Media Player DSP mod, which runs
// inside it, to open the page: a WM_APP + 1 posted to the mod's message-only
// window (class "MediaPlayerDsp.Commands"). Without the mod it just opens
// Media Player.
//
// Build: bash build.sh (Windhawk's clang).

#include <windows.h>
#include <shobjidl.h>

namespace {

const CLSID kClsidActivationManager = {
    0x45BA127D, 0x10A8, 0x46EA, {0x8A, 0xB7, 0x56, 0xEA, 0x90, 0x78, 0x94, 0x3C}};
const IID kIidActivationManager = {
    0x2E941141, 0x7F97, 0x4756, {0xBA, 0x1D, 0x9D, 0xEC, 0xDE, 0x89, 0x4A, 0x3D}};
constexpr wchar_t kAppId[] = L"Microsoft.ZuneMusic_8wekyb3d8bbwe!Microsoft.ZuneMusic";
constexpr wchar_t kModWindow[] = L"MediaPlayerDsp.Commands";
constexpr UINT kMsgOpenPlayQueue = WM_APP + 1;

DWORD StartMediaPlayer() {
    DWORD pid = 0;
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
        return 0;
    }
    IApplicationActivationManager* manager = nullptr;
    if (SUCCEEDED(CoCreateInstance(kClsidActivationManager, nullptr, CLSCTX_LOCAL_SERVER,
                                   kIidActivationManager, (void**)&manager))) {
        if (FAILED(manager->ActivateApplication(kAppId, nullptr, AO_NONE, &pid))) {
            pid = 0;
        }
        manager->Release();
    }
    CoUninitialize();
    return pid;
}

}  // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    DWORD pid = StartMediaPlayer();
    // A cold start takes a moment before the mod's window exists.
    for (int i = 0; i < 200; i++) {
        for (HWND w = nullptr; (w = FindWindowExW(HWND_MESSAGE, w, kModWindow, nullptr));) {
            DWORD owner = 0;
            GetWindowThreadProcessId(w, &owner);
            if (!pid || owner == pid) {
                PostMessageW(w, kMsgOpenPlayQueue, 0, 0);
                return 0;
            }
        }
        Sleep(100);
    }
    return 1;
}
