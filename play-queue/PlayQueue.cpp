// PlayQueue.exe: opens the new Media Player on its Play queue page.
//
// Media Player has no link to that page, so this starts Media Player (or
// brings it up if it's open) and asks the Media Player DSP mod, which runs
// inside it, to open the page: a WM_APP + 1 posted to the mod's message-only
// window (class "MediaPlayerDsp.Commands"). Without the mod it just opens
// Media Player.
//
// It also keeps its taskbar pin and the player on one button. Windows groups
// taskbar buttons by app ID, and a fresh pin has this program's ID while the
// window has Media Player's, so they'd show as two. Each run gives any taskbar
// pin of this program Media Player's ID. Only taskbar pins: Start drops the
// tile of a shortcut that uses a packaged app's ID.
//
// Build: bash build.sh (Windhawk's clang).

#include <windows.h>
#include <propsys.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <strsafe.h>

namespace {

const CLSID kClsidActivationManager = {
    0x45BA127D, 0x10A8, 0x46EA, {0x8A, 0xB7, 0x56, 0xEA, 0x90, 0x78, 0x94, 0x3C}};
const IID kIidActivationManager = {
    0x2E941141, 0x7F97, 0x4756, {0xBA, 0x1D, 0x9D, 0xEC, 0xDE, 0x89, 0x4A, 0x3D}};
const PROPERTYKEY kAppIdKey = {  // System.AppUserModel.ID
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
constexpr wchar_t kAppId[] = L"Microsoft.ZuneMusic_8wekyb3d8bbwe!Microsoft.ZuneMusic";
constexpr wchar_t kModWindow[] = L"MediaPlayerDsp.Commands";
constexpr UINT kMsgOpenPlayQueue = WM_APP + 1;

// Gives the shortcut Media Player's app ID if it starts this program and
// doesn't have it yet.
void FixPin(const wchar_t* path, const wchar_t* self) {
    IShellLinkW* link = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link)))) {
        return;
    }
    IPersistFile* file = nullptr;
    IPropertyStore* props = nullptr;
    wchar_t target[MAX_PATH] = L"";
    if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&file))) &&
        SUCCEEDED(file->Load(path, STGM_READWRITE)) &&
        link->GetPath(target, ARRAYSIZE(target), nullptr, 0) == S_OK &&
        lstrcmpiW(target, self) == 0 &&
        SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&props)))) {
        PROPVARIANT now;
        PropVariantInit(&now);
        bool done = SUCCEEDED(props->GetValue(kAppIdKey, &now)) && now.vt == VT_LPWSTR &&
                    lstrcmpW(now.pwszVal, kAppId) == 0;
        PropVariantClear(&now);
        if (!done) {
            PROPVARIANT id;
            PropVariantInit(&id);
            id.vt = VT_LPWSTR;
            id.pwszVal = const_cast<wchar_t*>(kAppId);  // SetValue copies it
            if (SUCCEEDED(props->SetValue(kAppIdKey, id)) && SUCCEEDED(props->Commit()) &&
                SUCCEEDED(file->Save(path, TRUE))) {
                // The taskbar takes the new ID at once.
                SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSH, path, nullptr);
            }
        }
    }
    if (props) props->Release();
    if (file) file->Release();
    link->Release();
}

void FixTaskbarPins() {
    wchar_t self[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, self, ARRAYSIZE(self));
    PWSTR appData = nullptr;
    if (len && len < ARRAYSIZE(self) &&
        SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &appData))) {
        constexpr wchar_t kPins[] =
            L"%s\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar\\%s";
        wchar_t path[1024];
        WIN32_FIND_DATAW found;
        HANDLE find = INVALID_HANDLE_VALUE;
        if (SUCCEEDED(StringCchPrintfW(path, ARRAYSIZE(path), kPins, appData, L"*.lnk"))) {
            find = FindFirstFileW(path, &found);
        }
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (SUCCEEDED(StringCchPrintfW(path, ARRAYSIZE(path), kPins, appData,
                                               found.cFileName))) {
                    FixPin(path, self);
                }
            } while (FindNextFileW(find, &found));
            FindClose(find);
        }
    }
    CoTaskMemFree(appData);
}

DWORD StartMediaPlayer() {
    DWORD pid = 0;
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) {
        return 0;
    }
    FixTaskbarPins();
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
