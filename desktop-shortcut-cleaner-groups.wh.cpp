// ==WindhawkMod==
// @id              desktop-shortcut-cleaner
// @name            Desktop Shortcut Cleaner
// @description     Hide desktop shortcut labels, arrows and admin shields, use a clean icon-shaped hover glow, and organize icons into persistent translucent desktop groups without changing File Explorer.
// @version         1.8.3
// @author          ELSEGuy
// @github          https://github.com/ELSEGuy
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lcomctl32 -lcomdlg32 -lshell32 -ladvapi32 -luser32 -lgdi32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Shortcut Cleaner

Clean up the Windows 11 desktop without touching File Explorer: hide shortcut
labels, arrows and administrator shields, and replace the white hover box
with a soft glow that follows each icon's shape.

![Hovering, selecting, dragging and cutting desktop icons: a soft white glow follows each icon's shape, dragged icons move as a solid icon, and cut items fade](https://raw.githubusercontent.com/ELSEGuy/desktop-shortcut-cleaner-Windhawk/8930893b85c41b10534e1665d5c74d3bdfd2a131/Screnshot/glow_demo.gif)

## Features

- **Hide shortcut labels only.** Shortcut names are hidden while folders and
  regular files keep theirs. An optional toggle hides every desktop label.
- **Hide shortcut arrows** on the desktop only.
- **Hide administrator shields** on shortcuts whose target uses the
  *Run this program as an administrator* compatibility setting. The raw icon
  is drawn instead, and the shield stays hidden after refreshing the desktop.
  The shortcut still runs as administrator.
- **Icon glow instead of the hover box.** The white box behind hovered,
  selected and drop-target icons is removed and replaced with a soft white
  glow built from the icon's own outline: subtle on hover, brighter when
  selected. The glow fades in and out (unless Windows animation effects are
  turned off).
- **Solid icon while dragging.** Icons dragged from the desktop move as a
  solid icon instead of a faded copy, and the original spot stays empty
  until you drop. Hidden labels, arrows and shields stay hidden in the
  dragged image too.
- **File Explorer is unchanged.** Arrows, shields, labels and highlights
  there stay exactly as Windows draws them.

## How it differs from similar mods

- **Hide Desktop Icon Text and Shortcut Arrows** (kivsak): that mod hides
  every label except folder names, and removes arrows by editing Explorer's
  shared icon list, which also affects File Explorer until Explorer restarts.
  This mod hides only shortcut labels (or all labels), and removes arrows on
  the desktop only, at draw time, so everything reverts when it's disabled.
- **Desktop Icon Selection Style**: that mod restyles the hover/selection
  plate. This mod removes the plate and draws a glow shaped like the icon
  instead. Both hook the same drawing, so don't enable the icon glow
  together with that mod.

## Known limitations

- Shield hiding covers the *Run this program as an administrator*
  compatibility setting only. Shortcuts to programs whose manifest requests
  elevation (many installers) keep their shield, as do shortcuts whose
  target is on a network path.

## Before and after

![Desktop before enabling the mod, with shortcut names and arrows](https://raw.githubusercontent.com/ELSEGuy/desktop-shortcut-cleaner-Windhawk/39fa539f259d9b3dff3c2b2d10da7e7cd3cc95be/Screnshot/before.png)

![Desktop with the mod enabled, shortcut names and arrows hidden](https://raw.githubusercontent.com/ELSEGuy/desktop-shortcut-cleaner-Windhawk/39fa539f259d9b3dff3c2b2d10da7e7cd3cc95be/Screnshot/Shortcut_text_and_arrow.png)

## Credits

Desktop detection and label hiding are adapted from kivsak's "Hide Desktop
Icon Text and Shortcut Arrows" mod (MIT license).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hide_text: true
  $name: Hide desktop shortcut text
  $description: Hide text only for shortcuts on the desktop. Folder and normal-file names stay visible.

- hide_all_text: false
  $name: Hide all desktop icon text
  $description: Hide the names of every icon on the desktop. This overrides the shortcut-only text option.

- hide_arrows: true
  $name: Hide desktop shortcut arrows
  $description: Hide the standard shortcut arrow only while desktop icons are being painted. File Explorer stays unchanged.

- hide_admin_shields: true
  $name: Hide desktop administrator shields
  $description: On the desktop only, draw the raw icon for shortcuts whose target uses the "Run as administrator" compatibility setting. The shortcut still runs as administrator.

- icon_glow: true
  $name: Replace hover box with icon glow
  $description: On the desktop only, remove the white box shown behind hovered and selected icons and draw a soft white glow around the icon's shape instead. Selected icons glow brighter, and the glow fades in and out.

- solid_drag: true
  $name: Solid icon while dragging
  $description: When dragging icons that started on the desktop, show the dragged icon fully opaque instead of a faded copy, and hide the original until the drag ends, so it feels like moving the real icon.

- enable_groups: true
  $name: Enable desktop icon groups
  $description: Show translucent rounded containers on the desktop that you can name, drag real desktop icons into and out of, resize, customize, and move together with their icons. Turn off Explorer's "Auto arrange icons" view option so icons stay pinned inside groups.

- free_icon_placement: true
  $name: Free icon placement (ignore desktop grid)
  $description: Turn off Windows desktop grid snapping while groups are enabled so icons can be placed at any exact pixel and move smoothly with their group. Restores your original grid setting when disabled or unloaded.

- show_plus_button: true
  $name: 'Show "+" button to create groups'
  $description: 'Display a small translucent "+" button on the desktop to create new icon groups.'

- show_clock: true
  $name: Show macOS-style clock widget
  $description: Display a draggable, customizable frosted-glass clock widget on the desktop (Digital Glass, Analog Dial, or Floating Minimal). Right-click the clock to customize it.

- plus_button_corner: top_right
  $name: '"+" button corner'
  $description: 'Corner of the primary monitor work area where the "+" button appears.'
  $options:
  - top_right: Top right
  - top_left: Top left
  - bottom_right: Bottom right
  - bottom_left: Bottom left

- group_bg_color: "1E222A"
  $name: Default group background color (hex)
  $description: Default RRGGBB hex color for newly created groups (each group can also be customized independently from its menu).

- group_opacity: 145
  $name: Default group opacity (0-255)
  $description: Default background opacity for newly created groups (0 = transparent, 255 = solid). Each group can also be adjusted from its menu.

- group_corner_radius: 14
  $name: Default group corner radius (px)
  $description: Default rounded corner radius at 96 DPI for newly created groups (4-28). Each group can also be adjusted from its menu.

- desktop_taskbar_mode: clear_mac_dock
  $name: Desktop-only taskbar mode
  $description: Style shown on the pure desktop. Whenever any normal app window is open, the native Windows 11 taskbar is always used.
  $options:
  - clear_mac_dock: OS26 Liquid Glass (Clear MacDock)
  - from_menu: Use "+" right-click menu setting
  - normal: Normal Windows 11 taskbar

*/
// ==/WindhawkModSettings==

// Portions adapted from "Hide Desktop Icon Text and Shortcut Arrows" by
// kivsak (https://github.com/kivsak), MIT license, as published in
// ramensoftware/windhawk-mods.

#include <cmath>
#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <commoncontrols.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <knownfolders.h>
#include <oleidl.h>
#include <shlguid.h>
#include <tlhelp32.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <vsstyle.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Settings / state
// ---------------------------------------------------------------------------

struct {
    bool hide_text;
    bool hide_all_text;
    bool hide_arrows;
    bool hide_shields;
    bool icon_glow;
    bool solid_drag;
    bool enable_groups;
    bool free_icon_placement;
    bool show_plus_button;
    bool show_clock;
    int plus_button_corner;  // 0=TL, 1=TR, 2=BL, 3=BR
    COLORREF group_bg_color;
    int group_opacity;
    int group_corner_radius;
    int desktop_taskbar_mode = 1;  // 0=from_menu, 1=clear_mac_dock, 2=normal
} g_settings;

thread_local bool g_isDrawingDesktop = false;

// Desktop item whose label is temporarily revealed while the pointer hovers it.
int g_hoveredDesktopItem = -1;
bool g_trackingDesktopMouseLeave = false;

// The desktop ListView this mod subclassed. Kept so the subclass can always be
// removed on unload, even if the window can no longer be found by lookup (for
// example after the desktop view moved under a WorkerW window).
std::atomic<HWND> g_desktopListView{nullptr};

// Sent to the desktop ListView on unload so its timer and caches are cleaned
// up on the desktop thread itself.
UINT g_uninitMessage = 0;

// The desktop's SHELLDLL_DefView (the ListView's parent), also subclassed so
// the drag image it asks for is drawn with the same hiding as the desktop.
std::atomic<HWND> g_desktopDefView{nullptr};

// The shell's "render a drag image" message (DI_GETDRAGIMAGE).
UINT g_dragImageMessage = 0;

// Solid-drag state. A drag that starts on the desktop first renders its drag
// image (marking the drag as pending), then runs DoDragDrop on the desktop
// thread (marking it active until the drop or cancel).
std::atomic<bool> g_desktopDragActive{false};
std::atomic<DWORD> g_desktopDragPendingTick{0};

// Whether the dragged originals are currently hidden. Hiding starts when the
// drag image window actually becomes visible (so there's never a moment with
// two copies or none), and ends when the drag finishes.
std::atomic<bool> g_hideDraggedOriginals{false};

// Posted to the desktop ListView to start hiding on its own thread, when the
// drag image window shows up on another thread.
UINT g_hideDraggedMessage = 0;

// The areas of the dragged items when hiding started (desktop thread only),
// repainted when the drag ends.
std::vector<RECT> g_draggedItemRects;

// The labels of the dragged items (desktop thread only). The label's drop
// shadow is drawn into an offscreen bitmap first, at coordinates that don't
// match the item, so it's recognized by its text instead.
std::vector<std::wstring> g_draggedItemLabels;
constexpr DWORD kDragPendingWindowMs = 2000;

std::unordered_set<std::wstring> g_shortcutNames;
DWORD g_lastShortcutCacheTick = 0;

// Cheap fingerprint of the desktop's item labels. Re-enumerating the desktop
// namespace is comparatively slow, so it's only done when this changes (an
// item was added, removed or renamed), or every kShortcutCacheMaxAgeMs as a
// safety net.
unsigned long long g_shortcutCacheFingerprint = 0;
DWORD g_lastShortcutFingerprintTick = 0;
constexpr DWORD kShortcutFingerprintIntervalMs = 250;
constexpr DWORD kShortcutCacheMaxAgeMs = 10000;

UINT g_linkOverlayMask = 0;
int g_linkOverlaySlot = 0;

HIMAGELIST g_cleanShieldImageList = nullptr;
std::unordered_map<int, int> g_cleanIconBySystemImage;
DWORD g_lastShieldCacheTick = 0;
HIMAGELIST g_cachedDesktopSystemImageList = nullptr;
int g_cachedDesktopIconWidth = 0;
int g_cachedDesktopIconHeight = 0;
int g_cachedDesktopItemCount = -1;
// System-image index of every desktop item when the map was last built.
// Explorer assigns real icon indexes asynchronously after a refresh, so the
// map must be rebuilt whenever any of these change, not only the item count.
std::vector<int> g_cachedDesktopImageSignature;

// Timer used to retry a shield-map rebuild that was throttled, so the map is
// corrected even if nothing repaints the desktop afterwards.
constexpr UINT_PTR kShieldRefreshTimerId = 0x57484B53;
constexpr UINT kShieldRefreshThrottleMs = 250;
constexpr UINT kShieldRefreshRetryMs = 300;

SRWLOCK g_cleanShieldCacheLock = SRWLOCK_INIT;
volatile LONG g_shieldCacheUpdateInProgress = 0;
volatile LONG g_shieldCacheGeneration = 0;
volatile LONG g_isUnloading = 0;

thread_local bool g_isDrawingCleanShieldIcon = false;

// Desktop ListView currently being painted on this thread (if any).
thread_local HWND g_drawingDesktopHwnd = nullptr;

// Set while the desktop renders the image shown under the cursor when
// dragging icons. Labels, arrows and shields are hidden there too, but no
// glow is drawn into it.
thread_local bool g_isRenderingDragImage = false;

// Set while rendering an icon into an offscreen bitmap to build its glow,
// so the IImageList::Draw hook passes that draw straight through.
thread_local bool g_isGeneratingGlow = false;

// The item the desktop ListView is drawing right now, from its custom-draw
// item notification (-1 if unknown). Identifies which item an icon or label
// belongs to even when icons overlap, where a position check would be
// ambiguous.
thread_local int g_paintingItem = -1;

// ---------------------------------------------------------------------------
// Desktop window helpers
// ---------------------------------------------------------------------------

static HWND FindChild(HWND parent, LPCWSTR cls, LPCWSTR win) {
    if (!parent) {
        return nullptr;
    }

    return FindWindowExW(parent, nullptr, cls, win);
}

static bool IsDesktopFolderView(HWND hWnd) {
    WCHAR buf[64];

    if (!GetClassNameW(hWnd, buf, ARRAYSIZE(buf)) ||
        _wcsicmp(buf, L"SysListView32")) {
        return false;
    }

    if (!GetWindowTextW(hWnd, buf, ARRAYSIZE(buf)) ||
        _wcsicmp(buf, L"FolderView")) {
        return false;
    }

    HWND defView = GetAncestor(hWnd, GA_PARENT);
    if (!defView) {
        return false;
    }

    if (!GetClassNameW(defView, buf, ARRAYSIZE(buf)) ||
        _wcsicmp(buf, L"SHELLDLL_DefView")) {
        return false;
    }

    HWND top = GetAncestor(defView, GA_PARENT);
    if (!top) {
        return false;
    }

    if ((!GetClassNameW(top, buf, ARRAYSIZE(buf)) ||
         _wcsicmp(buf, L"Progman")) &&
        top != GetShellWindow()) {
        return false;
    }

    return true;
}

static HWND FindFolderViewInTopLevel(HWND topLevel) {
    HWND defView = FindChild(topLevel, L"SHELLDLL_DefView", nullptr);
    if (!defView) {
        return nullptr;
    }

    HWND listView = FindChild(defView, L"SysListView32", L"FolderView");
    if (!listView) {
        return nullptr;
    }

    DWORD pid = 0;
    if (!GetWindowThreadProcessId(listView, &pid) ||
        pid != GetCurrentProcessId()) {
        return nullptr;
    }

    return listView;
}

static HWND GetDesktopFolderView() {
    // Usually the desktop view lives under Progman (the shell window).
    if (HWND shell = GetShellWindow()) {
        if (HWND listView = FindFolderViewInTopLevel(shell)) {
            return listView;
        }
    }

    // Wallpaper slideshows and wallpaper tools can move it under a WorkerW
    // window (Windows 10 and Windows 11 before 24H2).
    HWND workerW = nullptr;
    while ((workerW = FindWindowExW(nullptr, workerW, L"WorkerW", nullptr))) {
        if (HWND listView = FindFolderViewInTopLevel(workerW)) {
            return listView;
        }
    }

    return nullptr;
}

// ---------------------------------------------------------------------------
// Shortcut-name cache for text hiding
// ---------------------------------------------------------------------------

static unsigned long long GetDesktopLabelFingerprint(HWND listView) {
    // FNV-1a over the item count and every label.
    unsigned long long hash = 1469598103934665603ULL;
    auto mix = [&hash](unsigned long long value) {
        hash ^= value;
        hash *= 1099511628211ULL;
    };

    int itemCount = ListView_GetItemCount(listView);
    mix(static_cast<unsigned long long>(itemCount));

    for (int item = 0; item < itemCount; item++) {
        WCHAR label[MAX_PATH] = {};
        LVITEMW lvItem = {};
        lvItem.pszText = label;
        lvItem.cchTextMax = ARRAYSIZE(label);
        SendMessageW(listView, LVM_GETITEMTEXTW, item,
                     reinterpret_cast<LPARAM>(&lvItem));

        for (const WCHAR* c = label; *c; c++) {
            mix(static_cast<unsigned long long>(*c));
        }
        mix(0xFFFF);
    }

    return hash;
}

static void UpdateShortcutCache(HWND listView) {
    DWORD now = GetTickCount();

    if (g_lastShortcutCacheTick != 0 &&
        now - g_lastShortcutFingerprintTick < kShortcutFingerprintIntervalMs) {
        return;
    }

    g_lastShortcutFingerprintTick = now;

    unsigned long long fingerprint = GetDesktopLabelFingerprint(listView);
    if (g_lastShortcutCacheTick != 0 &&
        fingerprint == g_shortcutCacheFingerprint &&
        now - g_lastShortcutCacheTick < kShortcutCacheMaxAgeMs) {
        return;
    }

    g_shortcutCacheFingerprint = fingerprint;
    g_lastShortcutCacheTick = now;

    std::unordered_set<std::wstring> fresh;

    IShellFolder* desktop = nullptr;
    if (FAILED(SHGetDesktopFolder(&desktop)) || !desktop) {
        return;
    }

    IEnumIDList* enumerator = nullptr;
    if (SUCCEEDED(desktop->EnumObjects(
            nullptr,
            SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
            &enumerator)) &&
        enumerator) {

        LPITEMIDLIST pidl = nullptr;

        while (enumerator->Next(1, &pidl, nullptr) == S_OK) {
            SFGAOF attributes = SFGAO_LINK;
            LPCITEMIDLIST pidlConst = pidl;

            if (SUCCEEDED(desktop->GetAttributesOf(
                    1,
                    &pidlConst,
                    &attributes)) &&
                (attributes & SFGAO_LINK)) {

                STRRET str = {};
                if (SUCCEEDED(desktop->GetDisplayNameOf(
                        pidl,
                        SHGDN_NORMAL,
                        &str))) {

                    WCHAR name[MAX_PATH];
                    if (SUCCEEDED(StrRetToBufW(
                            &str,
                            pidl,
                            name,
                            ARRAYSIZE(name)))) {
                        fresh.insert(name);
                    }
                }
            }

            CoTaskMemFree(pidl);
            pidl = nullptr;
        }

        enumerator->Release();
    }

    desktop->Release();
    g_shortcutNames = std::move(fresh);
}

static bool GetHoveredDesktopLabel(LPCWSTR text, int cch, std::wstring& fullName) {
    if (!text || !g_isDrawingDesktop || !g_drawingDesktopHwnd ||
        g_hoveredDesktopItem < 0) return false;
    WCHAR name[512] = {};
    LVITEMW item = {};
    item.iSubItem = 0; item.pszText = name; item.cchTextMax = ARRAYSIZE(name);
    if (SendMessageW(g_drawingDesktopHwnd, LVM_GETITEMTEXTW,
                     static_cast<WPARAM>(g_hoveredDesktopItem),
                     reinterpret_cast<LPARAM>(&item)) <= 0) return false;
    size_t n = cch < 0 ? wcslen(text) : static_cast<size_t>(cch);
    std::wstring drawn(text, n);
    if (drawn.size() > 3 && drawn.compare(drawn.size()-3, 3, L"...") == 0)
        drawn.resize(drawn.size()-3);
    else if (!drawn.empty() && drawn.back() == L'\u2026') drawn.pop_back();
    if (drawn.empty() || wcsncmp(name, drawn.c_str(), drawn.size()) != 0) return false;
    fullName = name;
    return true;
}

static bool ShouldHideLabel(LPCWSTR text, int cch) {
    if (!text) return false;
    std::wstring hoveredName;
    return !GetHoveredDesktopLabel(text, cch, hoveredName);
}

// ---------------------------------------------------------------------------
// Standard Windows shortcut-overlay identification
// ---------------------------------------------------------------------------

#ifndef IDO_SHGIOI_LINK
#define IDO_SHGIOI_LINK 0x0FFFFFFE
#endif

static bool ResolveLinkOverlayMask() {
    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (!shell32) {
        Wh_Log(L"shell32.dll is not loaded");
        return false;
    }

    using SHGetIconOverlayIndexW_t = int(WINAPI*)(LPCWSTR, int);

    auto getOverlayIndex =
        reinterpret_cast<SHGetIconOverlayIndexW_t>(
            GetProcAddress(shell32, "SHGetIconOverlayIndexW"));

    if (!getOverlayIndex) {
        Wh_Log(L"SHGetIconOverlayIndexW wasn't found");
        return false;
    }

    int overlayIndex = getOverlayIndex(nullptr, IDO_SHGIOI_LINK);
    if (overlayIndex <= 0) {
        Wh_Log(L"Couldn't resolve the standard link overlay index: %d",
               overlayIndex);
        return false;
    }

    g_linkOverlayMask = INDEXTOOVERLAYMASK(overlayIndex);
    g_linkOverlaySlot = overlayIndex;
    Wh_Log(L"Standard link overlay index=%d mask=0x%X",
           overlayIndex,
           g_linkOverlayMask);

    return true;
}

// ---------------------------------------------------------------------------
// Raw-icon cache for RUNASADMIN desktop shortcuts
//
// Explorer's UAC shield is already present in the cached system-image-list
// bitmap for this compatibility case. Instead of modifying that shared cache,
// the mod extracts the shortcut's raw icon and substitutes it only while the
// desktop ListView is painting.
// ---------------------------------------------------------------------------

static const GUID kCLSID_ShellLink = {
    0x00021401,
    0x0000,
    0x0000,
    {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};

static const GUID kIID_IShellLinkW = {
    0x000214f9,
    0x0000,
    0x0000,
    {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};

static const GUID kIID_IPersistFile = {
    0x0000010b,
    0x0000,
    0x0000,
    {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};

static std::wstring ExpandPath(const WCHAR* path) {
    if (!path || !path[0]) {
        return {};
    }

    DWORD needed = ExpandEnvironmentStringsW(path, nullptr, 0);
    if (needed == 0) {
        return path;
    }

    std::wstring expanded(needed, L'\0');
    DWORD length = ExpandEnvironmentStringsW(path, expanded.data(), needed);
    if (length == 0 || length > needed) {
        return path;
    }

    expanded.resize(length - 1);  // Drop the terminating null.
    return expanded;
}

static bool RegistryLayerContainsRunAsAdmin(
    HKEY root,
    REGSAM view,
    const std::wstring& targetPath) {

    static constexpr WCHAR kLayersKey[] =
        L"Software\\Microsoft\\Windows NT\\CurrentVersion\\"
        L"AppCompatFlags\\Layers";

    HKEY key = nullptr;
    if (RegOpenKeyExW(
            root,
            kLayersKey,
            0,
            KEY_QUERY_VALUE | view,
            &key) != ERROR_SUCCESS) {
        return false;
    }

    WCHAR data[2048] = {};
    DWORD type = 0;
    DWORD bytes = sizeof(data);

    LSTATUS status = RegQueryValueExW(
        key,
        targetPath.c_str(),
        nullptr,
        &type,
        reinterpret_cast<BYTE*>(data),
        &bytes);

    RegCloseKey(key);

    if (status != ERROR_SUCCESS ||
        (type != REG_SZ && type != REG_EXPAND_SZ)) {
        return false;
    }

    data[ARRAYSIZE(data) - 1] = L'\0';
    return StrStrIW(data, L"RUNASADMIN") != nullptr;
}

static bool TargetUsesRunAsAdminLayer(const std::wstring& targetPath) {
    if (targetPath.empty()) {
        return false;
    }

    if (RegistryLayerContainsRunAsAdmin(
            HKEY_CURRENT_USER,
            0,
            targetPath) ||
        RegistryLayerContainsRunAsAdmin(
            HKEY_LOCAL_MACHINE,
            0,
            targetPath)) {
        return true;
    }

#ifdef _WIN64
    if (RegistryLayerContainsRunAsAdmin(
            HKEY_CURRENT_USER,
            KEY_WOW64_32KEY,
            targetPath) ||
        RegistryLayerContainsRunAsAdmin(
            HKEY_LOCAL_MACHINE,
            KEY_WOW64_32KEY,
            targetPath)) {
        return true;
    }
#endif

    return false;
}

static bool ReadShortcutIconInfo(
    const std::wstring& shortcutPath,
    std::wstring* targetPath,
    std::wstring* iconPath,
    int* iconIndex) {

    IShellLinkW* shellLink = nullptr;
    HRESULT result = CoCreateInstance(
        kCLSID_ShellLink,
        nullptr,
        CLSCTX_INPROC_SERVER,
        kIID_IShellLinkW,
        reinterpret_cast<void**>(&shellLink));

    if (FAILED(result) || !shellLink) {
        return false;
    }

    IPersistFile* persistFile = nullptr;
    result = shellLink->QueryInterface(
        kIID_IPersistFile,
        reinterpret_cast<void**>(&persistFile));

    if (FAILED(result) || !persistFile) {
        shellLink->Release();
        return false;
    }

    result = persistFile->Load(shortcutPath.c_str(), STGM_READ);
    persistFile->Release();

    if (FAILED(result)) {
        shellLink->Release();
        return false;
    }

    WCHAR target[MAX_PATH] = {};
    result = shellLink->GetPath(
        target,
        ARRAYSIZE(target),
        nullptr,
        SLGP_RAWPATH);

    if (FAILED(result) || !target[0]) {
        shellLink->Release();
        return false;
    }

    WCHAR icon[MAX_PATH] = {};
    int index = 0;
    if (FAILED(shellLink->GetIconLocation(
            icon,
            ARRAYSIZE(icon),
            &index))) {
        icon[0] = L'\0';
        index = 0;
    }

    shellLink->Release();

    *targetPath = ExpandPath(target);
    *iconPath = icon[0] ? ExpandPath(icon) : *targetPath;
    *iconIndex = icon[0] ? index : 0;

    if (PathIsRelativeW(iconPath->c_str())) {
        WCHAR shortcutDirectory[MAX_PATH];
        wcsncpy_s(
            shortcutDirectory,
            ARRAYSIZE(shortcutDirectory),
            shortcutPath.c_str(),
            _TRUNCATE);
        PathRemoveFileSpecW(shortcutDirectory);

        WCHAR combined[MAX_PATH];
        if (PathCombineW(
                combined,
                shortcutDirectory,
                iconPath->c_str())) {
            *iconPath = combined;
        }
    }

    return true;
}

static bool ShellDisplayNameToString(
    IShellFolder* folder,
    LPCITEMIDLIST pidl,
    SHGDNF flags,
    std::wstring* value) {

    STRRET str = {};
    if (FAILED(folder->GetDisplayNameOf(pidl, flags, &str))) {
        return false;
    }

    PWSTR buffer = nullptr;
    if (FAILED(StrRetToStrW(&str, pidl, &buffer)) || !buffer) {
        return false;
    }

    *value = buffer;
    CoTaskMemFree(buffer);
    return true;
}

static HICON ExtractIconFromFile(const std::wstring& path,
                                 int index,
                                 int size) {
    // Network paths can block the desktop thread until an SMB timeout if the
    // share is offline, so they're skipped.
    if (path.empty() || PathIsNetworkPathW(path.c_str())) {
        return nullptr;
    }

    HICON icon = nullptr;
    if (SHDefExtractIconW(path.c_str(), index, 0, &icon, nullptr,
                          MAKELONG(size, 0)) == S_OK &&
        icon) {
        return icon;
    }

    return nullptr;
}

static HICON ExtractRawShortcutIcon(
    const std::wstring& iconPath,
    int iconIndex,
    const std::wstring& targetPath,
    int width,
    int height) {

    int size = width > height ? width : height;

    if (HICON icon = ExtractIconFromFile(iconPath, iconIndex, size)) {
        return icon;
    }

    if (_wcsicmp(iconPath.c_str(), targetPath.c_str()) != 0) {
        if (HICON icon = ExtractIconFromFile(targetPath, 0, size)) {
            return icon;
        }
    }

    return nullptr;
}

class ScopedShieldCacheUpdate {
public:
    ScopedShieldCacheUpdate()
        : m_acquired(InterlockedCompareExchange(
              &g_shieldCacheUpdateInProgress,
              1,
              0) == 0) {
    }

    ~ScopedShieldCacheUpdate() {
        if (m_acquired) {
            InterlockedExchange(&g_shieldCacheUpdateInProgress, 0);
        }
    }

    bool IsAcquired() const {
        return m_acquired;
    }

private:
    bool m_acquired;
};

// Per-shortcut cache for the shield rebuild, so a rebuild only re-reads
// shortcuts that are new or changed, and only extracts icons it hasn't seen.
// Used on the desktop thread only.
struct ShortcutInfoCacheEntry {
    FILETIME lastWriteTime = {};
    ULONGLONG fileSize = 0;
    bool ok = false;
    std::wstring targetPath;
    std::wstring iconPath;
    int iconIndex = 0;
};

std::unordered_map<std::wstring, ShortcutInfoCacheEntry> g_shortcutInfoCache;
std::unordered_map<std::wstring, HICON> g_rawIconCache;
constexpr size_t kShortcutCachesMaxEntries = 512;

static void ClearShortcutFileCaches() {
    g_shortcutInfoCache.clear();
    for (auto& entry : g_rawIconCache) {
        if (entry.second) {
            DestroyIcon(entry.second);
        }
    }
    g_rawIconCache.clear();
}

static bool ReadShortcutIconInfoCached(const std::wstring& shortcutPath,
                                       std::wstring* targetPath,
                                       std::wstring* iconPath,
                                       int* iconIndex) {
    WIN32_FILE_ATTRIBUTE_DATA data = {};
    if (!GetFileAttributesExW(shortcutPath.c_str(), GetFileExInfoStandard,
                              &data)) {
        g_shortcutInfoCache.erase(shortcutPath);
        return false;
    }

    ULONGLONG fileSize =
        (static_cast<ULONGLONG>(data.nFileSizeHigh) << 32) | data.nFileSizeLow;

    auto it = g_shortcutInfoCache.find(shortcutPath);
    if (it == g_shortcutInfoCache.end() ||
        CompareFileTime(&it->second.lastWriteTime, &data.ftLastWriteTime) !=
            0 ||
        it->second.fileSize != fileSize) {
        if (g_shortcutInfoCache.size() >= kShortcutCachesMaxEntries) {
            g_shortcutInfoCache.clear();
        }

        ShortcutInfoCacheEntry entry;
        entry.lastWriteTime = data.ftLastWriteTime;
        entry.fileSize = fileSize;
        entry.ok = ReadShortcutIconInfo(shortcutPath, &entry.targetPath,
                                        &entry.iconPath, &entry.iconIndex);
        it = g_shortcutInfoCache.insert_or_assign(shortcutPath,
                                                  std::move(entry))
                 .first;
    }

    if (!it->second.ok) {
        return false;
    }

    *targetPath = it->second.targetPath;
    *iconPath = it->second.iconPath;
    *iconIndex = it->second.iconIndex;
    return true;
}

// Returns a cached icon owned by the cache (don't destroy it).
static HICON ExtractRawShortcutIconCached(const std::wstring& iconPath,
                                          int iconIndex,
                                          const std::wstring& targetPath,
                                          int width,
                                          int height) {
    // Include the icon file's last-write time, so an updated program (with a
    // new icon in its .exe) doesn't keep showing the old cached icon.
    ULONGLONG iconFileTime = 0;
    WIN32_FILE_ATTRIBUTE_DATA data = {};
    if (!PathIsNetworkPathW(iconPath.c_str()) &&
        GetFileAttributesExW(iconPath.c_str(), GetFileExInfoStandard,
                             &data)) {
        iconFileTime =
            (static_cast<ULONGLONG>(data.ftLastWriteTime.dwHighDateTime)
             << 32) |
            data.ftLastWriteTime.dwLowDateTime;
    }

    std::wstring key = iconPath + L"|" + std::to_wstring(iconIndex) + L"|" +
                       targetPath + L"|" + std::to_wstring(width) + L"x" +
                       std::to_wstring(height) + L"|" +
                       std::to_wstring(iconFileTime);

    auto it = g_rawIconCache.find(key);
    if (it != g_rawIconCache.end()) {
        return it->second;
    }

    HICON icon =
        ExtractRawShortcutIcon(iconPath, iconIndex, targetPath, width, height);
    if (!icon) {
        // Not cached, so a temporarily unavailable file is retried later.
        return nullptr;
    }

    if (g_rawIconCache.size() >= kShortcutCachesMaxEntries) {
        for (auto& entry : g_rawIconCache) {
            DestroyIcon(entry.second);
        }
        g_rawIconCache.clear();
    }

    g_rawIconCache.emplace(std::move(key), icon);
    return icon;
}

static void ClearGlowCache();

static void ClearShieldedShortcutIconCache() {
    ClearGlowCache();

    InterlockedIncrement(&g_shieldCacheGeneration);

    AcquireSRWLockExclusive(&g_cleanShieldCacheLock);

    HIMAGELIST oldImageList = g_cleanShieldImageList;
    g_cleanShieldImageList = nullptr;
    g_cleanIconBySystemImage.clear();
    g_lastShieldCacheTick = 0;
    g_cachedDesktopSystemImageList = nullptr;
    g_cachedDesktopIconWidth = 0;
    g_cachedDesktopIconHeight = 0;
    g_cachedDesktopItemCount = -1;
    g_cachedDesktopImageSignature.clear();

    ReleaseSRWLockExclusive(&g_cleanShieldCacheLock);

    if (oldImageList) {
        ImageList_Destroy(oldImageList);
    }
}

static std::vector<int> GetDesktopImageSignature(HWND desktopView) {
    int itemCount = ListView_GetItemCount(desktopView);

    std::vector<int> signature;
    signature.reserve(itemCount > 0 ? itemCount : 0);

    for (int itemIndex = 0; itemIndex < itemCount; itemIndex++) {
        LVITEMW item = {};
        item.mask = LVIF_IMAGE;
        item.iItem = itemIndex;

        if (!SendMessageW(desktopView,
                          LVM_GETITEMW,
                          0,
                          reinterpret_cast<LPARAM>(&item))) {
            item.iImage = -1;
        }

        signature.push_back(item.iImage);
    }

    return signature;
}

static bool ShieldIconCacheNeedsRefresh(HWND desktopView) {
    HIMAGELIST currentImageList =
        ListView_GetImageList(desktopView, LVSIL_NORMAL);
    int currentWidth = 0;
    int currentHeight = 0;

    if (!currentImageList ||
        !ImageList_GetIconSize(
            currentImageList,
            &currentWidth,
            &currentHeight)) {
        return true;
    }

    int currentItemCount = ListView_GetItemCount(desktopView);

    AcquireSRWLockShared(&g_cleanShieldCacheLock);
    bool needsRefresh =
        !g_cleanShieldImageList ||
        currentImageList != g_cachedDesktopSystemImageList ||
        currentWidth != g_cachedDesktopIconWidth ||
        currentHeight != g_cachedDesktopIconHeight ||
        currentItemCount != g_cachedDesktopItemCount;
    ReleaseSRWLockShared(&g_cleanShieldCacheLock);

    if (needsRefresh) {
        return true;
    }

    std::vector<int> signature = GetDesktopImageSignature(desktopView);

    AcquireSRWLockShared(&g_cleanShieldCacheLock);
    needsRefresh = signature != g_cachedDesktopImageSignature;
    ReleaseSRWLockShared(&g_cleanShieldCacheLock);

    return needsRefresh;
}

enum class ShieldRebuildResult {
    Rebuilt,  // The map was rebuilt.
    Skipped,  // Throttled or already running; worth retrying shortly.
    Failed,   // Couldn't rebuild; retrying right away won't help.
};

static ShieldRebuildResult UpdateShieldedShortcutIconCache(HWND desktopView,
                                                          bool force = false) {
    if (InterlockedCompareExchange(&g_isUnloading, 0, 0) != 0 ||
        !desktopView) {
        return ShieldRebuildResult::Failed;
    }

    ScopedShieldCacheUpdate updateGuard;
    if (!updateGuard.IsAcquired()) {
        return ShieldRebuildResult::Skipped;
    }

    DWORD now = GetTickCount();

    AcquireSRWLockShared(&g_cleanShieldCacheLock);
    DWORD lastUpdate = g_lastShieldCacheTick;
    ReleaseSRWLockShared(&g_cleanShieldCacheLock);

    if (!force &&
        lastUpdate != 0 &&
        now - lastUpdate < kShieldRefreshThrottleMs) {
        return ShieldRebuildResult::Skipped;
    }

    LONG cacheGeneration =
        InterlockedCompareExchange(&g_shieldCacheGeneration, 0, 0);

    AcquireSRWLockExclusive(&g_cleanShieldCacheLock);
    g_lastShieldCacheTick = now;
    ReleaseSRWLockExclusive(&g_cleanShieldCacheLock);

    HIMAGELIST systemImageList =
        ListView_GetImageList(desktopView, LVSIL_NORMAL);

    int iconWidth = 0;
    int iconHeight = 0;
    if (!systemImageList ||
        !ImageList_GetIconSize(
            systemImageList,
            &iconWidth,
            &iconHeight) ||
        iconWidth <= 0 ||
        iconHeight <= 0) {
        Wh_Log(L"Couldn't determine the desktop icon size");
        return ShieldRebuildResult::Failed;
    }

    HIMAGELIST freshImageList = ImageList_Create(
        iconWidth,
        iconHeight,
        ILC_COLOR32 | ILC_MASK,
        1,
        4);

    if (!freshImageList) {
        Wh_Log(L"Couldn't create the raw desktop icon list");
        return ShieldRebuildResult::Failed;
    }

    // Preserve any normal overlay requested by the desktop draw call. The
    // shortcut arrow is deliberately omitted when that setting is enabled.
    auto systemImageListInterface =
        reinterpret_cast<IImageList*>(systemImageList);

    for (int overlaySlot = 1; overlaySlot <= 15; overlaySlot++) {
        if (g_settings.hide_arrows &&
            overlaySlot == g_linkOverlaySlot) {
            continue;
        }

        int overlayImageIndex = -1;
        if (FAILED(systemImageListInterface->GetOverlayImage(
                overlaySlot,
                &overlayImageIndex)) ||
            overlayImageIndex < 0) {
            continue;
        }

        HICON overlayIcon = ImageList_GetIcon(
            systemImageList,
            overlayImageIndex,
            ILD_TRANSPARENT);

        if (!overlayIcon) {
            continue;
        }

        int privateOverlayIndex = ImageList_AddIcon(
            freshImageList,
            overlayIcon);
        DestroyIcon(overlayIcon);

        if (privateOverlayIndex >= 0) {
            ImageList_SetOverlayImage(
                freshImageList,
                privateOverlayIndex,
                overlaySlot);
        }
    }

    std::unordered_map<std::wstring, int> cleanIndexByName;

    IShellFolder* desktopFolder = nullptr;
    if (SUCCEEDED(SHGetDesktopFolder(&desktopFolder)) &&
        desktopFolder) {

        IEnumIDList* enumerator = nullptr;
        if (SUCCEEDED(desktopFolder->EnumObjects(
                nullptr,
                SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
                &enumerator)) &&
            enumerator) {

            LPITEMIDLIST pidl = nullptr;
            while (enumerator->Next(1, &pidl, nullptr) == S_OK) {
                SFGAOF attributes = SFGAO_LINK;
                LPCITEMIDLIST pidlConst = pidl;

                bool isLink =
                    SUCCEEDED(desktopFolder->GetAttributesOf(
                        1,
                        &pidlConst,
                        &attributes)) &&
                    (attributes & SFGAO_LINK);

                if (isLink) {
                    std::wstring displayName;
                    std::wstring shortcutPath;

                    if (ShellDisplayNameToString(
                            desktopFolder,
                            pidl,
                            SHGDN_NORMAL,
                            &displayName) &&
                        ShellDisplayNameToString(
                            desktopFolder,
                            pidl,
                            SHGDN_FORPARSING,
                            &shortcutPath)) {

                        std::wstring targetPath;
                        std::wstring iconPath;
                        int iconIndex = 0;

                        if (ReadShortcutIconInfoCached(
                                shortcutPath,
                                &targetPath,
                                &iconPath,
                                &iconIndex) &&
                            TargetUsesRunAsAdminLayer(targetPath)) {

                            // Owned by the raw icon cache.
                            HICON rawIcon = ExtractRawShortcutIconCached(
                                iconPath,
                                iconIndex,
                                targetPath,
                                iconWidth,
                                iconHeight);

                            if (rawIcon) {
                                int cleanIndex =
                                    ImageList_AddIcon(
                                        freshImageList,
                                        rawIcon);

                                if (cleanIndex >= 0) {
                                    cleanIndexByName[displayName] =
                                        cleanIndex;
                                }
                            } else {
                                Wh_Log(
                                    L"Couldn't extract the raw icon for "
                                    L"item=\"%ls\"",
                                    displayName.c_str());
                            }
                        }
                    }
                }

                CoTaskMemFree(pidl);
                pidl = nullptr;
            }

            enumerator->Release();
        }

        desktopFolder->Release();
    }

    std::unordered_map<int, int> freshBySystemImage;
    std::vector<int> freshSignature;
    int itemCount = ListView_GetItemCount(desktopView);
    freshSignature.reserve(itemCount > 0 ? itemCount : 0);

    for (int itemIndex = 0; itemIndex < itemCount; itemIndex++) {
        WCHAR itemName[MAX_PATH] = {};
        LVITEMW textItem = {};
        textItem.iSubItem = 0;
        textItem.pszText = itemName;
        textItem.cchTextMax = ARRAYSIZE(itemName);

        SendMessageW(
            desktopView,
            LVM_GETITEMTEXTW,
            itemIndex,
            reinterpret_cast<LPARAM>(&textItem));

        LVITEMW item = {};
        item.mask = LVIF_IMAGE;
        item.iItem = itemIndex;
        item.iSubItem = 0;

        if (!SendMessageW(
                desktopView,
                LVM_GETITEMW,
                0,
                reinterpret_cast<LPARAM>(&item))) {
            item.iImage = -1;
        }

        freshSignature.push_back(item.iImage);

        auto cleanIt = cleanIndexByName.find(itemName);
        if (cleanIt == cleanIndexByName.end()) {
            continue;
        }

        if (item.iImage >= 0) {
            freshBySystemImage[item.iImage] = cleanIt->second;

            Wh_Log(
                L"Mapped desktop system image=%d to raw image=%d "
                L"for item=\"%ls\"",
                item.iImage,
                cleanIt->second,
                itemName);
        }
    }

    AcquireSRWLockExclusive(&g_cleanShieldCacheLock);

    if (InterlockedCompareExchange(&g_isUnloading, 0, 0) != 0 ||
        cacheGeneration != InterlockedCompareExchange(
            &g_shieldCacheGeneration,
            0,
            0)) {
        ReleaseSRWLockExclusive(&g_cleanShieldCacheLock);
        ImageList_Destroy(freshImageList);
        return ShieldRebuildResult::Skipped;
    }

    // Glows built from the old private image list must not be reused if a
    // new list happens to get the same handle.
    ClearGlowCache();

    HIMAGELIST oldImageList = g_cleanShieldImageList;
    g_cleanShieldImageList = freshImageList;
    g_cleanIconBySystemImage = std::move(freshBySystemImage);
    g_cachedDesktopSystemImageList = systemImageList;
    g_cachedDesktopIconWidth = iconWidth;
    g_cachedDesktopIconHeight = iconHeight;
    g_cachedDesktopItemCount = itemCount;
    g_cachedDesktopImageSignature = std::move(freshSignature);
    UINT replacementCount =
        static_cast<UINT>(g_cleanIconBySystemImage.size());

    ReleaseSRWLockExclusive(&g_cleanShieldCacheLock);

    if (oldImageList) {
        ImageList_Destroy(oldImageList);
    }

    Wh_Log(
        L"Raw shield-icon cache ready: replacements=%u size=%dx%d",
        replacementCount,
        iconWidth,
        iconHeight);

    return ShieldRebuildResult::Rebuilt;
}

using IImageList_Draw_t =
    HRESULT(STDMETHODCALLTYPE*)(IImageList*, IMAGELISTDRAWPARAMS*);

// IImageList::Draw is hooked through the desktop image list's vtable. When
// Explorer starts, the mod loads before the desktop exists, so the hook is
// set on the desktop's first paint instead. A second slot covers the
// unlikely case of the desktop switching to an image list with a different
// implementation.
IImageList_Draw_t IImageList_Draw_Original = nullptr;
IImageList_Draw_t IImageList_Draw_Original2 = nullptr;
IImageList_Draw_t g_hookedDrawTargets[2] = {};

// Set in Wh_ModBeforeUninit, after which hooks can't be added.
std::atomic<bool> g_lateHooksClosed{false};

// ---------------------------------------------------------------------------
// Icon-shape glow (replaces the hover/selection box)
//
// The glow is built from the icon's own alpha channel: dilated by a pixel,
// blurred, and filled with white. It's drawn underneath the icon, so only the
// part outside the icon's shape shows. Each glow is built once per distinct
// icon image (by its pixels) and size, and cached.
// ---------------------------------------------------------------------------

// Subtle look. Hovered icons use kGlowHoverAlpha, selected ones the brighter
// kGlowSelectedAlpha.
constexpr BYTE kGlowHoverAlpha = 112;
constexpr BYTE kGlowSelectedAlpha = 225;
constexpr float kGlowGain = 1.6f;
constexpr size_t kGlowCacheMaxEntries = 512;

// Glows are cached by the icon's actual pixels, not by its image-list index:
// Explorer reuses system-image-list slots for different icons (e.g. while
// dragging), so an index-based cache could draw another icon's glow.
struct GlowKey {
    unsigned long long pixelHash;
    int width;
    int height;

    bool operator==(const GlowKey& other) const {
        return pixelHash == other.pixelHash && width == other.width &&
               height == other.height;
    }
};

struct GlowKeyHash {
    size_t operator()(const GlowKey& key) const {
        return static_cast<size_t>(key.pixelHash ^
                                   (static_cast<unsigned long long>(
                                        key.width) << 32) ^
                                   static_cast<unsigned long long>(key.height));
    }
};

struct GlowBitmap {
    HBITMAP bitmap = nullptr;  // 32bpp premultiplied, (w + 2*pad) square-ish
    int width = 0;
    int height = 0;
    int pad = 0;
};

SRWLOCK g_glowCacheLock = SRWLOCK_INIT;
std::unordered_map<GlowKey, GlowBitmap, GlowKeyHash> g_glowCache;

static void ClearGlowCache() {
    AcquireSRWLockExclusive(&g_glowCacheLock);
    for (auto& entry : g_glowCache) {
        if (entry.second.bitmap) {
            DeleteObject(entry.second.bitmap);
        }
    }
    g_glowCache.clear();
    ReleaseSRWLockExclusive(&g_glowCacheLock);
}

static int GlowPadForIcon(int iconSize) {
    int pad = iconSize / 10;
    return pad < 3 ? 3 : (pad > 12 ? 12 : pad);
}

static void BoxBlurPass(std::vector<float>& data,
                        std::vector<float>& scratch,
                        int width,
                        int height,
                        int radius,
                        bool horizontal) {
    int length = horizontal ? width : height;
    int lines = horizontal ? height : width;
    float scale = 1.0f / static_cast<float>(radius * 2 + 1);

    for (int line = 0; line < lines; line++) {
        auto at = [&](int i) -> float& {
            return horizontal ? data[line * width + i]
                              : data[i * width + line];
        };

        float sum = 0.0f;
        for (int i = -radius; i <= radius; i++) {
            if (i >= 0 && i < length) {
                sum += at(i);
            }
        }

        for (int i = 0; i < length; i++) {
            scratch[i] = sum * scale;

            int outIndex = i - radius;
            int inIndex = i + radius + 1;
            if (outIndex >= 0) {
                sum -= at(outIndex);
            }
            if (inIndex < length) {
                sum += at(inIndex);
            }
        }

        for (int i = 0; i < length; i++) {
            at(i) = scratch[i];
        }
    }
}

// Render an image-list icon (with its alpha) into a BGRA pixel buffer.
static bool RenderIconPixels(HIMAGELIST himl,
                             int index,
                             int iconWidth,
                             int iconHeight,
                             std::vector<BYTE>* pixels) {
    if (iconWidth <= 0 || iconHeight <= 0) {
        return false;
    }

    BITMAPINFO iconInfo = {};
    iconInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    iconInfo.bmiHeader.biWidth = iconWidth;
    iconInfo.bmiHeader.biHeight = -iconHeight;
    iconInfo.bmiHeader.biPlanes = 1;
    iconInfo.bmiHeader.biBitCount = 32;
    iconInfo.bmiHeader.biCompression = BI_RGB;

    HDC memDC = CreateCompatibleDC(nullptr);
    if (!memDC) {
        return false;
    }

    void* iconBits = nullptr;
    HBITMAP iconDib = CreateDIBSection(
        memDC, &iconInfo, DIB_RGB_COLORS, &iconBits, nullptr, 0);
    if (!iconDib || !iconBits) {
        if (iconDib) {
            DeleteObject(iconDib);
        }
        DeleteDC(memDC);
        return false;
    }

    size_t byteCount = static_cast<size_t>(iconWidth) * iconHeight * 4;

    HGDIOBJ oldBitmap = SelectObject(memDC, iconDib);
    ZeroMemory(iconBits, byteCount);

    IMAGELISTDRAWPARAMS params = {};
    params.cbSize = sizeof(params);
    params.himl = himl;
    params.i = index;
    params.hdcDst = memDC;
    params.rgbBk = CLR_NONE;
    params.rgbFg = CLR_NONE;
    params.fStyle = ILD_NORMAL | ILD_PRESERVEALPHA;

    g_isGeneratingGlow = true;
    BOOL drawn = ImageList_DrawIndirect(&params);
    g_isGeneratingGlow = false;

    GdiFlush();
    SelectObject(memDC, oldBitmap);

    if (drawn) {
        const BYTE* src = static_cast<const BYTE*>(iconBits);
        pixels->assign(src, src + byteCount);
    }

    DeleteObject(iconDib);
    DeleteDC(memDC);

    return drawn != FALSE;
}

static unsigned long long HashPixels(const std::vector<BYTE>& pixels) {
    // FNV-1a, 64-bit.
    unsigned long long hash = 1469598103934665603ULL;
    for (BYTE b : pixels) {
        hash ^= b;
        hash *= 1099511628211ULL;
    }
    return hash;
}

static GlowBitmap CreateGlowBitmap(const std::vector<BYTE>& iconPixels,
                                   int iconWidth,
                                   int iconHeight) {
    GlowBitmap result;

    if (iconWidth <= 0 || iconHeight <= 0 ||
        iconPixels.size() <
            static_cast<size_t>(iconWidth) * iconHeight * 4) {
        return result;
    }

    const BYTE* src = iconPixels.data();
    // 2. Copy the alpha channel into a padded float buffer.
    int pad = GlowPadForIcon(iconWidth > iconHeight ? iconWidth : iconHeight);
    int width = iconWidth + pad * 2;
    int height = iconHeight + pad * 2;

    std::vector<float> alpha(static_cast<size_t>(width) * height, 0.0f);
    bool anyAlpha = false;

    for (int y = 0; y < iconHeight; y++) {
        for (int x = 0; x < iconWidth; x++) {
            BYTE a = src[(y * iconWidth + x) * 4 + 3];
            if (a) {
                anyAlpha = true;
            }
            alpha[(y + pad) * width + (x + pad)] = a / 255.0f;
        }
    }

    // Icons without an alpha channel: fall back to "any non-black pixel".
    if (!anyAlpha) {
        for (int y = 0; y < iconHeight; y++) {
            for (int x = 0; x < iconWidth; x++) {
                const BYTE* px = &src[(y * iconWidth + x) * 4];
                alpha[(y + pad) * width + (x + pad)] =
                    (px[0] | px[1] | px[2]) ? 1.0f : 0.0f;
            }
        }
    }

    // 3. Dilate by one pixel so the glow hugs the outline, then blur.
    std::vector<float> dilated(alpha.size(), 0.0f);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float m = 0.0f;
            for (int dy = -1; dy <= 1; dy++) {
                int yy = y + dy;
                if (yy < 0 || yy >= height) {
                    continue;
                }
                for (int dx = -1; dx <= 1; dx++) {
                    int xx = x + dx;
                    if (xx < 0 || xx >= width) {
                        continue;
                    }
                    float v = alpha[yy * width + xx];
                    if (v > m) {
                        m = v;
                    }
                }
            }
            dilated[y * width + x] = m;
        }
    }

    std::vector<float> scratch(width > height ? width : height);
    int radius = pad / 2 > 0 ? pad / 2 : 1;
    for (int pass = 0; pass < 3; pass++) {
        BoxBlurPass(dilated, scratch, width, height, radius, true);
        BoxBlurPass(dilated, scratch, width, height, radius, false);
    }

    // 4. Write premultiplied white.
    BITMAPINFO glowInfo = {};
    glowInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    glowInfo.bmiHeader.biWidth = width;
    glowInfo.bmiHeader.biHeight = -height;
    glowInfo.bmiHeader.biPlanes = 1;
    glowInfo.bmiHeader.biBitCount = 32;
    glowInfo.bmiHeader.biCompression = BI_RGB;

    void* glowBits = nullptr;
    HBITMAP glowDib = CreateDIBSection(
        nullptr, &glowInfo, DIB_RGB_COLORS, &glowBits, nullptr, 0);

    if (!glowDib || !glowBits) {
        if (glowDib) {
            DeleteObject(glowDib);
        }
        return result;
    }

    BYTE* dst = static_cast<BYTE*>(glowBits);
    for (size_t i = 0; i < dilated.size(); i++) {
        float v = dilated[i] * kGlowGain;
        if (v > 1.0f) {
            v = 1.0f;
        }
        BYTE a = static_cast<BYTE>(v * 255.0f + 0.5f);
        dst[i * 4 + 0] = a;
        dst[i * 4 + 1] = a;
        dst[i * 4 + 2] = a;
        dst[i * 4 + 3] = a;
    }

    result.bitmap = glowDib;
    result.width = width;
    result.height = height;
    result.pad = pad;
    return result;
}

static bool GetGlowBitmap(HIMAGELIST himl,
                          int index,
                          int iconWidth,
                          int iconHeight,
                          GlowBitmap* out) {
    // Rendering a single icon is cheap, and only hovered/selected icons get
    // here, so render it every time and look the glow up by its pixels.
    std::vector<BYTE> pixels;
    if (!RenderIconPixels(himl, index, iconWidth, iconHeight, &pixels)) {
        return false;
    }

    GlowKey key = {HashPixels(pixels), iconWidth, iconHeight};

    AcquireSRWLockShared(&g_glowCacheLock);
    auto it = g_glowCache.find(key);
    if (it != g_glowCache.end()) {
        *out = it->second;
        ReleaseSRWLockShared(&g_glowCacheLock);
        return out->bitmap != nullptr;
    }
    ReleaseSRWLockShared(&g_glowCacheLock);

    GlowBitmap glow = CreateGlowBitmap(pixels, iconWidth, iconHeight);

    AcquireSRWLockExclusive(&g_glowCacheLock);
    if (g_glowCache.size() >= kGlowCacheMaxEntries) {
        for (auto& entry : g_glowCache) {
            if (entry.second.bitmap) {
                DeleteObject(entry.second.bitmap);
            }
        }
        g_glowCache.clear();
    }
    auto inserted = g_glowCache.emplace(key, glow);
    if (!inserted.second && glow.bitmap) {
        DeleteObject(glow.bitmap);
    }
    *out = inserted.first->second;
    ReleaseSRWLockExclusive(&g_glowCacheLock);

    return out->bitmap != nullptr;
}

enum class DesktopItemDrawState { None, Hot, Selected };

struct DesktopItemDrawInfo {
    int item = -1;
    DesktopItemDrawState state = DesktopItemDrawState::None;
    bool isSelected = false;
    bool isCut = false;  // Marked by Ctrl+X; Windows draws it faded.
};

// Work out which desktop item an icon draw at (x, y, cx, cy) belongs to,
// whether that item is selected or hovered, and whether it's cut.
// The item being drawn at (x, y): the one announced by custom draw if known,
// otherwise the item under that point.
static int GetDesktopItemBeingDrawn(HWND listView, int x, int y) {
    if (g_paintingItem >= 0 && !g_isRenderingDragImage &&
        g_paintingItem < ListView_GetItemCount(listView)) {
        return g_paintingItem;
    }

    LVHITTESTINFO hit = {};
    hit.pt.x = x;
    hit.pt.y = y;

    int item = static_cast<int>(SendMessageW(
        listView, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)));

    return item >= 0 && (hit.flags & LVHT_ONITEM) ? item : -1;
}

static DesktopItemDrawInfo GetDesktopItemDrawInfo(HWND listView,
                                                  int x,
                                                  int y,
                                                  int cx,
                                                  int cy) {
    DesktopItemDrawInfo info;

    int item = GetDesktopItemBeingDrawn(listView, x + cx / 2, y + cy / 2);
    if (item < 0) {
        return info;
    }

    UINT itemState = ListView_GetItemState(
        listView, item, LVIS_SELECTED | LVIS_DROPHILITED | LVIS_CUT);

    info.item = item;
    info.isSelected = (itemState & LVIS_SELECTED) != 0;
    info.isCut = (itemState & LVIS_CUT) != 0;

    // Drop targets (while dragging icons onto another icon) are shown like
    // selected items, since their box is removed too.
    if (itemState & (LVIS_SELECTED | LVIS_DROPHILITED)) {
        info.state = DesktopItemDrawState::Selected;
    } else if (ListView_GetHotItem(listView) == item) {
        info.state = DesktopItemDrawState::Hot;
    }

    return info;
}

// True while icons dragged from the desktop should be hidden at their
// original spots.
static bool ShouldHideDraggedOriginals() {
    return g_settings.solid_drag && g_hideDraggedOriginals &&
           g_drawingDesktopHwnd && !g_isRenderingDragImage;
}

// Whether the desktop item under the given point is selected (that is, one of
// the items being dragged).
static bool IsSelectedDesktopItemAt(HWND listView, int x, int y) {
    int item = GetDesktopItemBeingDrawn(listView, x, y);

    return item >= 0 &&
           (ListView_GetItemState(listView, item, LVIS_SELECTED) &
            LVIS_SELECTED);
}

// ---------------------------------------------------------------------------
// Glow fade
//
// The glow eases in and out instead of popping, like macOS-style short
// feedback animations. Strength is interpolated by elapsed time, so a busy
// system drops frames rather than slowing the fade down. Honors the Windows
// "Animation effects" setting. Desktop thread only.
// ---------------------------------------------------------------------------

constexpr UINT_PTR kGlowFadeTimerId = 0x57484B47;
constexpr UINT kGlowFadeFrameMs = 15;
constexpr DWORD kGlowFadeMs = 120;
// Stop waiting for a final frame that never gets painted (for example, an
// icon hidden while it's being dragged).
constexpr DWORD kGlowFadeGiveUpMs = 2000;

struct GlowFade {
    float from = 0.0f;
    float to = 0.0f;
    DWORD startTick = 0;
    // A fade is done once its end value has been painted over the whole glow
    // area. Timer ticks can arrive late (WM_TIMER waits while mouse input
    // keeps coming, as in a fast selection-rectangle drag), so the end time
    // passing isn't enough: the timer queues one full repaint after the end
    // (finalQueued), and the next paint of the item confirms it (finalDrawn).
    bool finalQueued = false;
    bool finalDrawn = false;
};

std::unordered_map<int, GlowFade> g_glowFades;  // Keyed by item index.
int g_glowFadeItemCount = -1;
bool g_glowFadeTimerRunning = false;

static bool AnimationsEnabled() {
    static DWORD lastCheck = 0;
    static bool enabled = true;

    DWORD now = GetTickCount();
    if (lastCheck == 0 || now - lastCheck > 1000) {
        BOOL value = TRUE;
        if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &value, 0)) {
            enabled = value != FALSE;
        }
        lastCheck = now ? now : 1;
    }

    return enabled;
}

static float GlowFadeValue(const GlowFade& fade, DWORD now) {
    DWORD elapsed = now - fade.startTick;
    if (elapsed >= kGlowFadeMs) {
        return fade.to;
    }

    float t = static_cast<float>(elapsed) / kGlowFadeMs;
    t = t * t * (3.0f - 2.0f * t);  // Smoothstep.
    return fade.from + (fade.to - fade.from) * t;
}

static void EnsureGlowFadeTimer(HWND listView) {
    if (!g_glowFadeTimerRunning) {
        SetTimer(listView, kGlowFadeTimerId, kGlowFadeFrameMs, nullptr);
        g_glowFadeTimerRunning = true;
    }
}

static void StopGlowFades(HWND listView) {
    if (g_glowFadeTimerRunning) {
        KillTimer(listView, kGlowFadeTimerId);
        g_glowFadeTimerRunning = false;
    }
    g_glowFades.clear();
}

// Returns the glow strength to draw for an item now, given the strength it
// should end up at.
static BYTE GetFadedGlowAlpha(HWND listView, int item, BYTE target) {
    if (!AnimationsEnabled()) {
        g_glowFades.erase(item);
        return target;
    }

    // Item indexes shift when items are added or removed.
    int itemCount = ListView_GetItemCount(listView);
    if (itemCount != g_glowFadeItemCount) {
        g_glowFades.clear();
        g_glowFadeItemCount = itemCount;
    }

    DWORD now = GetTickCount();
    auto it = g_glowFades.find(item);

    if (it == g_glowFades.end()) {
        if (target == 0) {
            return 0;
        }

        GlowFade fade;
        fade.to = target;
        fade.startTick = now;
        it = g_glowFades.emplace(item, fade).first;
        EnsureGlowFadeTimer(listView);
    } else if (it->second.to != target) {
        GlowFade& fade = it->second;
        fade.from = GlowFadeValue(fade, now);
        fade.to = target;
        fade.startTick = now;
        fade.finalQueued = false;
        fade.finalDrawn = false;
        EnsureGlowFadeTimer(listView);
    }

    if (it->second.finalQueued) {
        it->second.finalDrawn = true;
    }

    float value = GlowFadeValue(it->second, now);
    return static_cast<BYTE>(value + 0.5f);
}

// Timer tick: repaint the glow area of every item still fading.
static void OnGlowFadeTimer(HWND listView) {
    DWORD now = GetTickCount();
    bool anyActive = false;

    for (auto it = g_glowFades.begin(); it != g_glowFades.end();) {
        GlowFade& fade = it->second;
        DWORD elapsed = now - fade.startTick;

        bool fading = elapsed < kGlowFadeMs;
        bool done = !fading && fade.finalQueued && fade.finalDrawn;
        bool givenUp = elapsed >= kGlowFadeMs + kGlowFadeGiveUpMs;

        RECT rect = {};
        bool hasRect = !done && !givenUp &&
                       ListView_GetItemRect(listView, it->first, &rect,
                                            LVIR_ICON);

        if (hasRect) {
            InflateRect(&rect, 14, 14);
            InvalidateRect(listView, &rect, FALSE);
            if (!fading) {
                fade.finalQueued = true;
            }
            anyActive = true;
            ++it;
        } else if (done && fade.to != 0) {
            ++it;  // Settled at a visible glow; kept for the next fade.
        } else {
            it = g_glowFades.erase(it);  // Faded out, gone or given up.
        }
    }

    if (!anyActive) {
        KillTimer(listView, kGlowFadeTimerId);
        g_glowFadeTimerRunning = false;
    }
}

static void DrawIconGlow(HDC hdc,
                         HIMAGELIST himl,
                         int index,
                         int x,
                         int y,
                         int drawWidth,
                         int drawHeight,
                         BYTE strength) {
    int iconWidth = 0;
    int iconHeight = 0;
    if (!ImageList_GetIconSize(himl, &iconWidth, &iconHeight) ||
        iconWidth <= 0 || iconHeight <= 0) {
        return;
    }

    GlowBitmap glow;
    if (!GetGlowBitmap(himl, index, iconWidth, iconHeight, &glow)) {
        return;
    }

    // Scale the glow if the icon is being drawn at a different size.
    if (drawWidth <= 0) {
        drawWidth = iconWidth;
    }
    if (drawHeight <= 0) {
        drawHeight = iconHeight;
    }

    int padX = MulDiv(glow.pad, drawWidth, iconWidth);
    int padY = MulDiv(glow.pad, drawHeight, iconHeight);

    HDC memDC = CreateCompatibleDC(hdc);
    if (!memDC) {
        return;
    }

    HGDIOBJ oldBitmap = SelectObject(memDC, glow.bitmap);

    BLENDFUNCTION blend = {AC_SRC_OVER, 0, strength, AC_SRC_ALPHA};
    GdiAlphaBlend(hdc,
                  x - padX,
                  y - padY,
                  drawWidth + padX * 2,
                  drawHeight + padY * 2,
                  memDC,
                  0,
                  0,
                  glow.width,
                  glow.height,
                  blend);

    SelectObject(memDC, oldBitmap);
    DeleteDC(memDC);
}

// ---------------------------------------------------------------------------
// IImageList::Draw hook (arrows, admin shields, icon glow)
// ---------------------------------------------------------------------------

static HRESULT DrawDesktopImage(IImageList* self,
                                IMAGELISTDRAWPARAMS* drawParams,
                                IImageList_Draw_t original) {

    if (!g_isDrawingDesktop || !drawParams || g_isGeneratingGlow ||
        g_isDrawingCleanShieldIcon) {
        return original(self, drawParams);
    }

    // Work on a local copy so the caller's parameters are never modified.
    // Callers may pass an older, smaller IMAGELISTDRAWPARAMS, so copy only
    // what they provided.
    if (drawParams->cbSize < IMAGELISTDRAWPARAMS_V3_SIZE) {
        return original(self, drawParams);
    }

    IMAGELISTDRAWPARAMS local = {};
    memcpy(&local,
           drawParams,
           drawParams->cbSize < sizeof(local) ? drawParams->cbSize
                                              : sizeof(local));

    HIMAGELIST drawImageList =
        local.himl ? local.himl : reinterpret_cast<HIMAGELIST>(self);

    HIMAGELIST desktopImageList =
        g_drawingDesktopHwnd
            ? ListView_GetImageList(g_drawingDesktopHwnd, LVSIL_NORMAL)
            : nullptr;

    bool isDesktopIcon =
        desktopImageList && drawImageList == desktopImageList;

    DesktopItemDrawInfo itemInfo;
    bool glowApplies = g_settings.icon_glow && isDesktopIcon &&
                       g_drawingDesktopHwnd && !g_isRenderingDragImage;
    bool hideDraggedOriginals = isDesktopIcon && ShouldHideDraggedOriginals();

    if (glowApplies || hideDraggedOriginals) {
        int iconWidth = 0;
        int iconHeight = 0;
        ImageList_GetIconSize(drawImageList, &iconWidth, &iconHeight);

        itemInfo = GetDesktopItemDrawInfo(
            g_drawingDesktopHwnd,
            local.x,
            local.y,
            local.cx > 0 ? local.cx : iconWidth,
            local.cy > 0 ? local.cy : iconHeight);

        // The selected items are the ones being dragged: leave their
        // original spots empty until the drag ends.
        if (hideDraggedOriginals && itemInfo.isSelected) {
            return S_OK;
        }
    }

    if (glowApplies) {
        // Selected icons are drawn with a blue blend tint, part of the
        // selection box look, so drop it. Cut items use the same blend flags
        // to look faded, so leave theirs alone.
        if (!itemInfo.isCut) {
            local.fStyle &= ~(ILD_BLEND25 | ILD_BLEND50);
        }
    }

    // Admin-shield replacement: the image list/index actually drawn.
    HIMAGELIST glowImageList = drawImageList;
    int glowIndex = local.i;
    bool useCleanIcon = false;

    if (g_settings.hide_shields) {
        AcquireSRWLockShared(&g_cleanShieldCacheLock);

        auto cleanIt = g_cleanIconBySystemImage.find(local.i);

        bool isDesktopSystemImageList =
            self == reinterpret_cast<IImageList*>(
                        g_cachedDesktopSystemImageList) ||
            local.himl == g_cachedDesktopSystemImageList;

        if (g_cleanShieldImageList &&
            isDesktopSystemImageList &&
            cleanIt != g_cleanIconBySystemImage.end()) {
            useCleanIcon = true;
            glowImageList = g_cleanShieldImageList;
            glowIndex = cleanIt->second;
        }

        // Keep the lock until the clean icon has been drawn below.
        if (!useCleanIcon) {
            ReleaseSRWLockShared(&g_cleanShieldCacheLock);
        }
    }

    if (glowApplies && itemInfo.item >= 0) {
        BYTE target = itemInfo.state == DesktopItemDrawState::Selected
                          ? kGlowSelectedAlpha
                      : itemInfo.state == DesktopItemDrawState::Hot
                          ? kGlowHoverAlpha
                          : 0;

        BYTE alpha =
            GetFadedGlowAlpha(g_drawingDesktopHwnd, itemInfo.item, target);

        if (alpha) {
            DrawIconGlow(local.hdcDst,
                         glowImageList,
                         glowIndex,
                         local.x,
                         local.y,
                         local.cx,
                         local.cy,
                         alpha);
        }
    }

    if (g_settings.hide_arrows &&
        g_linkOverlayMask != 0 &&
        (local.fStyle & ILD_OVERLAYMASK) == g_linkOverlayMask) {
        local.fStyle &= ~ILD_OVERLAYMASK;
    }

    if (useCleanIcon) {
        IMAGELISTDRAWPARAMS copy = local;
        copy.himl = g_cleanShieldImageList;
        copy.i = glowIndex;

        // ImageList_DrawIndirect dispatches to the implementation that owns
        // the private image list. Calling the system-image-list trampoline
        // with this private object would be invalid.
        g_isDrawingCleanShieldIcon = true;
        BOOL drawn = ImageList_DrawIndirect(&copy);
        g_isDrawingCleanShieldIcon = false;

        ReleaseSRWLockShared(&g_cleanShieldCacheLock);
        return drawn ? S_OK : E_FAIL;
    }

    return original(self, &local);
}

HRESULT STDMETHODCALLTYPE IImageList_Draw_Hook(
    IImageList* self,
    IMAGELISTDRAWPARAMS* drawParams) {
    return DrawDesktopImage(self, drawParams, IImageList_Draw_Original);
}

HRESULT STDMETHODCALLTYPE IImageList_Draw_Hook2(
    IImageList* self,
    IMAGELISTDRAWPARAMS* drawParams) {
    return DrawDesktopImage(self, drawParams, IImageList_Draw_Original2);
}

static bool NeedsImageListDrawHook() {
    return g_settings.hide_arrows || g_settings.hide_shields ||
           g_settings.icon_glow || g_settings.solid_drag;
}

// The IImageList::Draw implementation used by the desktop's icons.
static IImageList_Draw_t GetImageListDrawFunction(HIMAGELIST imageListHandle) {
    if (!imageListHandle) {
        return nullptr;
    }

    void** vtable = *reinterpret_cast<void***>(imageListHandle);
    return vtable ? reinterpret_cast<IImageList_Draw_t>(vtable[8]) : nullptr;
}

// Registers the IImageList::Draw hook for a target in a free slot. Returns
// false if there's no free slot or the hook couldn't be registered.
static bool RegisterImageListDrawHook(IImageList_Draw_t target) {
    int slot = !g_hookedDrawTargets[0] ? 0 : !g_hookedDrawTargets[1] ? 1 : -1;
    if (slot < 0) {
        return false;
    }

    // Remember the target even if this fails: hook setup is slow, so a
    // failing target shouldn't be retried on every paint.
    g_hookedDrawTargets[slot] = target;

    BOOL set = slot == 0
                   ? WindhawkUtils::SetFunctionHook(target,
                                                    IImageList_Draw_Hook,
                                                    &IImageList_Draw_Original)
                   : WindhawkUtils::SetFunctionHook(target,
                                                    IImageList_Draw_Hook2,
                                                    &IImageList_Draw_Original2);
    if (!set) {
        Wh_Log(L"Couldn't hook IImageList::Draw (slot %d)", slot);
    }

    return set;
}

DWORD g_lastOverlayResolveTick = 0;
IImageList_Draw_t g_unhookableDrawTarget = nullptr;

// Desktop thread only. Finishes the setup that needs the desktop to exist:
// the shortcut-arrow overlay and the IImageList::Draw hook. When Explorer
// starts, Wh_ModInit runs before the desktop is created, so this happens on
// the desktop's first paint. Afterwards it's a couple of pointer checks.
static void EnsureDesktopDrawHooks(HWND listView) {
    if ((g_settings.hide_arrows || g_settings.hide_shields) &&
        g_linkOverlayMask == 0) {
        DWORD now = GetTickCount();
        if (g_lastOverlayResolveTick == 0 ||
            now - g_lastOverlayResolveTick >= 1000) {
            g_lastOverlayResolveTick = now ? now : 1;

            // A shield map built without the overlay would keep the arrow.
            if (ResolveLinkOverlayMask() && g_settings.hide_shields) {
                ClearShieldedShortcutIconCache();
            }
        }
    }

    if (!NeedsImageListDrawHook()) {
        return;
    }

    IImageList_Draw_t target = GetImageListDrawFunction(
        ListView_GetImageList(listView, LVSIL_NORMAL));

    if (!target || target == g_hookedDrawTargets[0] ||
        target == g_hookedDrawTargets[1] || target == g_unhookableDrawTarget) {
        return;
    }

    if (!g_lateHooksClosed &&
        InterlockedCompareExchange(&g_isUnloading, 0, 0) == 0) {
        if (RegisterImageListDrawHook(target)) {
            BOOL applied = Wh_ApplyHookOperations();
            Wh_Log(L"Hooked the desktop's IImageList::Draw after startup: %d",
                   applied);
        } else if (g_hookedDrawTargets[0] != target &&
                   g_hookedDrawTargets[1] != target) {
            // Both slots are taken: don't try again on every paint.
            g_unhookableDrawTarget = target;
            Wh_Log(L"No free IImageList::Draw hook slot");
        }
    }
}

// ---------------------------------------------------------------------------
// Desktop Icon Groups
//
// Modular components:
//   - DesktopGroupMember / DesktopGroup   (data model & DPI-aware hit-testing)
//   - GroupPersistence                    (atomic UTF-8 JSON load/save)
//   - DesktopItemResolver                 (IFolderView + NTFS FileId identity)
//   - DesktopGroupManager                 (z-order, lifecycle, reconcile, clamp)
//   - GroupRenderer                       (cached SDF anti-aliased DIB surfaces)
//   - GroupDragHandler                    (group move/resize + OLE drop tracking)
//   - GroupCreationUI                     (inline rename EDIT + popup menus)
//
// All group UI state, rendering, timers, dragging, menus, and persistence run
// strictly on the desktop UI thread. Real Explorer desktop ListView items are
// never replaced by fake icons; normal shell operations remain native.
// ---------------------------------------------------------------------------

// Forward wrapper so group drawing always bypasses DrawTextW_Hook.
static int CallRawDrawTextW(HDC hdc,
                            LPCWSTR text,
                            int cchText,
                            LPRECT rect,
                            UINT format);

namespace DesktopGroups {

// Timers (desktop ListView only).
constexpr UINT_PTR kReconcileTimerId = 0x57484B61;
constexpr UINT_PTR kDropSettleTimerId = 0x57484B62;
constexpr UINT_PTR kDragHighlightTimerId = 0x57484B63;
constexpr UINT_PTR kLayoutEnforceTimerId = 0x57484B64;
constexpr UINT_PTR kAnimTimerId = 0x57484B65;
constexpr UINT_PTR kClockTimerId = 0x57484B66;
constexpr UINT_PTR kStatsTimerId = 0x57484B67;
constexpr UINT_PTR kFocusTimerId = 0x57484B68;
constexpr UINT_PTR kPomodoroOverlayTimerId = 0x57484B6A;
constexpr UINT_PTR kTaskbarTimerId = 0x57484B6B;
constexpr UINT kTaskbarPollMs = 120;
constexpr UINT kStatsPollMs = 2000;
constexpr UINT kFocusTickMs = 250;
constexpr UINT kPomodoroFrameMs = 16;
constexpr DWORD kFlipDurationMs = 460;

constexpr UINT kReconcileStartupMs = 450;
constexpr UINT kReconcileIdleMs = 1500;
constexpr UINT kDropSettleFastMs = 60;
constexpr UINT kDropSettleSlowMs = 220;
constexpr UINT kDropSettleExternalMs = 350;
constexpr UINT kLayoutEnforceDelayMs = 140;
constexpr UINT kAnimFrameMs = 10;
constexpr DWORD kAnimMoveMs = 210;
constexpr DWORD kAnimReflowMs = 200;
constexpr DWORD kAnimSpawnMs = 220;
constexpr DWORD kAnimDeleteMs = 150;
constexpr DWORD kAnimHoverMs = 135;
constexpr DWORD kGuideFadeMs = 175;
constexpr int kSnapThreshold96 = 10;
constexpr int kSnapGap96 = 18;
constexpr int kScreenMargin96 = 20;
constexpr int kDropSettleMaxInternalAttempts = 4;
constexpr int kDropSettleMaxExternalAttempts = 5;
constexpr UINT kDragHighlightPollMs = 45;

// Logical pixel metrics at 96 DPI.
constexpr int kHeaderHeight96 = 34;
constexpr int kMinWidth96 = 150;
constexpr int kMinHeight96 = 120;
constexpr int kDefaultWidth96 = 320;
constexpr int kDefaultHeight96 = 260;
constexpr int kResizeEdge96 = 6;
constexpr int kResizeCorner96 = 16;
constexpr int kMenuBtnSize96 = 24;
constexpr int kMenuBtnMargin96 = 8;
constexpr int kHeaderPadLeft96 = 16;
constexpr int kPlusBtnSize96 = 36;
constexpr int kPlusBtnMargin96 = 20;
constexpr int kMaxGroups = 64;
constexpr int kMinCornerRadius = 4;
constexpr int kMaxCornerRadius = 28;
constexpr size_t kMaxPersistFileBytes = 4 * 1024 * 1024;
constexpr LONGLONG kMissingPruneSeconds = 7LL * 24LL * 60LL * 60LL;

// Small RAII COM helper (avoids depending on WRL headers in MinGW).
template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    T* Get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }
    explicit operator bool() const { return m_ptr != nullptr; }

    T** ReleaseAndGetAddressOf() {
        Reset();
        return &m_ptr;
    }

    void Reset(T* ptr = nullptr) {
        if (m_ptr) {
            m_ptr->Release();
        }
        m_ptr = ptr;
    }

private:
    T* m_ptr = nullptr;
};

struct CoTaskMemDeleter {
    void operator()(void* ptr) const {
        if (ptr) {
            CoTaskMemFree(ptr);
        }
    }
};

using UniquePidl = std::unique_ptr<ITEMIDLIST, CoTaskMemDeleter>;

static int ScaleDpi(int value96, int dpi) {
    return MulDiv(value96, dpi > 0 ? dpi : 96, 96);
}

static int GetWindowDpiSafe(HWND hWnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static GetDpiForWindow_t getDpiForWindow = []() -> GetDpiForWindow_t {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetDpiForWindow_t>(
                            GetProcAddress(user32, "GetDpiForWindow"))
                      : nullptr;
    }();
    if (getDpiForWindow && hWnd) {
        UINT dpi = getDpiForWindow(hWnd);
        if (dpi >= 48 && dpi <= 960) {
            return static_cast<int>(dpi);
        }
    }
    HDC hdc = GetDC(hWnd);
    int dpi = hdc ? GetDeviceCaps(hdc, LOGPIXELSY) : 96;
    if (hdc) {
        ReleaseDC(hWnd, hdc);
    }
    return dpi > 0 ? dpi : 96;
}

static LONGLONG CurrentUnixSeconds() {
    auto now = std::chrono::system_clock::now();
    return std::chrono::duration_cast<std::chrono::seconds>(
               now.time_since_epoch())
        .count();
}

static std::wstring TrimWhitespace(const std::wstring& input) {
    size_t start = 0;
    while (start < input.size() && iswspace(input[start])) {
        start++;
    }
    size_t end = input.size();
    while (end > start && iswspace(input[end - 1])) {
        end--;
    }
    return input.substr(start, end - start);
}

static bool EqualsIgnoreCase(const std::wstring& a, const std::wstring& b) {
    return a.size() == b.size() && _wcsicmp(a.c_str(), b.c_str()) == 0;
}

static std::wstring ToLowerCopy(const std::wstring& s) {
    std::wstring out = s;
    for (WCHAR& ch : out) {
        ch = static_cast<WCHAR>(towlower(ch));
    }
    return out;
}

static std::wstring GenerateGroupId() {
    GUID guid = {};
    if (SUCCEEDED(CoCreateGuid(&guid))) {
        WCHAR buf[64] = {};
        if (StringFromGUID2(guid, buf, ARRAYSIZE(buf)) > 0) {
            return buf;
        }
    }
    static unsigned long long fallbackSeq = 1;
    WCHAR buf[64] = {};
    swprintf_s(buf, L"{DSC-%08lX-%016llX}", GetTickCount(), fallbackSeq++);
    return buf;
}

static bool ParseHexColorString(PCWSTR str, COLORREF* outColor) {
    if (!str || !outColor) {
        return false;
    }
    while (iswspace(*str)) {
        str++;
    }
    if (*str == L'#') {
        str++;
    }
    if (wcslen(str) < 6) {
        return false;
    }
    unsigned int r = 0, g = 0, b = 0;
    if (swscanf_s(str, L"%02x%02x%02x", &r, &g, &b) != 3) {
        return false;
    }
    *outColor = RGB(r & 0xFF, g & 0xFF, b & 0xFF);
    return true;
}

static std::wstring FormatHexColor(COLORREF color) {
    WCHAR buf[16] = {};
    swprintf_s(buf, L"#%02X%02X%02X", GetRValue(color), GetGValue(color),
               GetBValue(color));
    return buf;
}

static bool IsLightColor(COLORREF color) {
    double lum = 0.2126 * GetRValue(color) + 0.7152 * GetGValue(color) +
                 0.0722 * GetBValue(color);
    return lum > 152.0;
}

static bool IsListViewDoubleBuffered(HWND listView) {
    if (!listView) {
        return true;
    }
    DWORD exStyle = ListView_GetExtendedListViewStyle(listView);
    return (exStyle & LVS_EX_DOUBLEBUFFER) != 0;
}

static bool IsListViewAutoArrange(HWND listView) {
    if (!listView) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(listView, GWL_STYLE);
    return (style & LVS_AUTOARRANGE) != 0;
}

static void InvalidateDesktopRect(HWND listView, const RECT* rect) {
    if (!listView || !IsWindow(listView)) {
        return;
    }
    BOOL erase = IsListViewDoubleBuffered(listView) ? FALSE : TRUE;
    InvalidateRect(listView, rect, erase);
}

static POINT GetListViewOriginSafe(HWND listView) {
    POINT origin = {};
    if (listView) {
        ListView_GetOrigin(listView, &origin);
    }
    return origin;
}

// ---------------------------------------------------------------------------
// Data Model: DesktopGroupMember & DesktopGroup
// ---------------------------------------------------------------------------

enum class GroupHitPart {
    None,
    Header,
    LockButton,
    MenuButton,
    BodyEmpty,
    BodyItem,
    ResizeRight,
    ResizeBottom,
    ResizeCorner,
};

struct DesktopGroupMember {
    std::wstring parsingName;     // Full path or ::{CLSID}
    std::wstring displayName;     // Current display label fallback
    ULONGLONG volumeSerial = 0;   // Volume serial for NTFS/ReFS identity
    std::wstring fileId;          // 128-bit or 64-bit FileId hex string
    int relX = 0;                 // Item anchor X relative to group left
    int relY = 0;                 // Item anchor Y relative to group top
    LONGLONG missingSinceUnix = 0;

    // Runtime-only state (rebuilt during reconcile; never persisted).
    int cachedLvIndex = -1;
    POINT lastKnownViewPos = {};
    bool resolved = false;
};

struct DesktopGroup {
    std::wstring id;
    std::wstring name;

    // Saved canonical coordinates (ListView client / virtual desktop space).
    int x = 120;
    int y = 120;
    int width = kDefaultWidth96;
    int height = kDefaultHeight96;

    // Runtime clamped rect for display/interaction (protects saved layout
    // against temporary display resolution drops).
    RECT effectiveRect = {120, 120, 120 + kDefaultWidth96, 120 + kDefaultHeight96};

    // Independent appearance.
    COLORREF bgColor = RGB(30, 34, 42);
    BYTE opacity = 145;
    COLORREF borderColor = RGB(255, 255, 255);
    BYTE borderOpacity = 46;
    int cornerRadius = 14;  // Logical px at 96 DPI.
    bool locked = false;    // Connected as one rigid unit (no icon drag/resize).
    bool autoLayout = true; // Keep member icons in a centered uniform grid.
    std::wstring fontFamily;  // Empty = default UI font.

    std::vector<DesktopGroupMember> members;

    RECT HeaderRect(int dpi) const {
        int h = ScaleDpi(kHeaderHeight96, dpi);
        int bottom = effectiveRect.top + h;
        if (bottom > effectiveRect.bottom) {
            bottom = effectiveRect.bottom;
        }
        return {effectiveRect.left, effectiveRect.top, effectiveRect.right,
                bottom};
    }

    RECT BodyRect(int dpi) const {
        int h = ScaleDpi(kHeaderHeight96, dpi);
        int top = effectiveRect.top + h;
        if (top > effectiveRect.bottom) {
            top = effectiveRect.bottom;
        }
        return {effectiveRect.left, top, effectiveRect.right,
                effectiveRect.bottom};
    }

    RECT LockButtonRect(int dpi) const {
        if (!locked) {
            return {0, 0, 0, 0};
        }
        int size = ScaleDpi(kMenuBtnSize96, dpi);
        int margin = ScaleDpi(kMenuBtnMargin96, dpi);
        int headerH = ScaleDpi(kHeaderHeight96, dpi);
        int right = effectiveRect.right - margin;
        int top = effectiveRect.top + (headerH - size) / 2;
        return {right - size, top, right, top + size};
    }

    RECT TitleRect(int dpi) const {
        RECT header = HeaderRect(dpi);
        int padL = ScaleDpi(kHeaderPadLeft96, dpi);
        int right = locked ? (LockButtonRect(dpi).left - ScaleDpi(6, dpi))
                           : (effectiveRect.right - padL);
        if (right < header.left + padL) {
            right = header.left + padL;
        }
        return {header.left + padL, header.top, right, header.bottom};
    }

    RECT ResizeCornerRect(int dpi) const {
        int sz = ScaleDpi(kResizeCorner96, dpi);
        return {effectiveRect.right - sz, effectiveRect.bottom - sz,
                effectiveRect.right, effectiveRect.bottom};
    }

    int ResolvedMemberCount() const {
        int count = 0;
        for (const auto& m : members) {
            if (m.resolved && m.cachedLvIndex >= 0) {
                count++;
            }
        }
        return count;
    }

    GroupHitPart HitTest(POINT pt, int dpi, HWND listView) const {
        if (!PtInRect(&effectiveRect, pt)) {
            return GroupHitPart::None;
        }

        // Resize corner & edges (disabled when the group is locked as one unit).
        if (!locked) {
            RECT corner = ResizeCornerRect(dpi);
            if (PtInRect(&corner, pt)) {
                return GroupHitPart::ResizeCorner;
            }

            int edge = ScaleDpi(kResizeEdge96, dpi);
            if (pt.x >= effectiveRect.right - edge &&
                pt.y >= effectiveRect.top + ScaleDpi(kHeaderHeight96, dpi)) {
                return GroupHitPart::ResizeRight;
            }
            if (pt.y >= effectiveRect.bottom - edge &&
                pt.x >= effectiveRect.left + edge) {
                return GroupHitPart::ResizeBottom;
            }
        }

        // Quick-unlock padlock button when locked (menu opens via right-click).
        if (locked) {
            RECT lockRect = LockButtonRect(dpi);
            if (PtInRect(&lockRect, pt)) {
                return GroupHitPart::LockButton;
            }
        }

        // Header bar.
        RECT header = HeaderRect(dpi);
        if (PtInRect(&header, pt)) {
            return GroupHitPart::Header;
        }

        // Body: let real desktop icons keep native interaction!
        if (listView) {
            LVHITTESTINFO hit = {};
            hit.pt = pt;
            int item = static_cast<int>(SendMessageW(
                listView, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)));
            if (item >= 0 && (hit.flags & (LVHT_ONITEMICON | LVHT_ONITEMLABEL |
                                           LVHT_ONITEMSTATEICON))) {
                return GroupHitPart::BodyItem;
            }
        }

        return GroupHitPart::BodyEmpty;
    }
};

enum class ClockStyle : int {
    DigitalGlass = 0,
    AnalogGlass = 1,
    MinimalFloating = 2,
};

enum class ClockHitPart {
    None,
    Body,
    ResizeLeft,
    ResizeRight,
    ResizeTop,
    ResizeBottom,
    ResizeCornerTL,
    ResizeCornerTR,
    ResizeCornerBL,
    ResizeCornerBR,
};

inline bool IsClockResizePart(ClockHitPart part) {
    return part != ClockHitPart::None && part != ClockHitPart::Body;
}

inline ClockHitPart HitTestClock(const RECT& r,
                                 POINT pt,
                                 int dpi,
                                 bool locked) {
    if (!PtInRect(&r, pt)) {
        return ClockHitPart::None;
    }
    if (locked) {
        return ClockHitPart::Body;
    }
    int w = r.right - r.left;
    int h = r.bottom - r.top;
    int maxEdge = std::max(4, std::min(w, h) / 4);
    int maxCorner = std::max(8, std::min(w, h) / 3);
    int edge = std::min(ScaleDpi(8, dpi), maxEdge);
    int corner = std::min(ScaleDpi(18, dpi), maxCorner);

    bool nearL = (pt.x - r.left) < edge;
    bool nearR = (r.right - pt.x) <= edge;
    bool nearT = (pt.y - r.top) < edge;
    bool nearB = (r.bottom - pt.y) <= edge;

    bool cornerL = (pt.x - r.left) < corner;
    bool cornerR = (r.right - pt.x) <= corner;
    bool cornerT = (pt.y - r.top) < corner;
    bool cornerB = (r.bottom - pt.y) <= corner;

    if (cornerT && cornerL) return ClockHitPart::ResizeCornerTL;
    if (cornerT && cornerR) return ClockHitPart::ResizeCornerTR;
    if (cornerB && cornerL) return ClockHitPart::ResizeCornerBL;
    if (cornerB && cornerR) return ClockHitPart::ResizeCornerBR;
    if (nearL) return ClockHitPart::ResizeLeft;
    if (nearR) return ClockHitPart::ResizeRight;
    if (nearT) return ClockHitPart::ResizeTop;
    if (nearB) return ClockHitPart::ResizeBottom;
    return ClockHitPart::Body;
}

struct DesktopClockState {
    bool enabled = true;
    bool hasSavedPos = false;
    ClockStyle style = ClockStyle::DigitalGlass;
    int sizePreset = 1;       // Legacy preset (kept synced with fontScalePct).
    int fontScalePct = 100;   // Free scale: 50% .. 260%.
    int x = 0;
    int y = 0;
    bool showBackground = true;  // False = completely transparent, no card!
    bool showTextShadow = true;  // Soft shadow for readability over wallpaper.
    COLORREF bgColor = RGB(24, 27, 34);
    BYTE opacity = 150;
    int cornerRadius = 22;    // Logical px at 96 DPI (0 .. 40).
    bool useCustomTextColor = false;
    COLORREF textColor = RGB(246, 248, 252);
    COLORREF accentColor = RGB(255, 118, 86);  // AM/PM, analog second hand.
    bool useCustomDateColor = false;
    COLORREF dateColor = RGB(186, 194, 208);
    std::wstring fontFamily = L"Segoe UI Variable Display";
    int fontWeight = FW_SEMIBOLD;  // 200..900.
    bool is24Hour = false;
    bool showSeconds = false;
    bool showDate = true;
    bool locked = false;

    float SizeScale() const {
        return std::clamp(fontScalePct, 50, 260) / 100.0f;
    }

    SIZE GetBaseSizePx(int dpi) const {
        if (style == ClockStyle::AnalogGlass) {
            int d = ScaleDpi(158, dpi);
            return {d, d};
        }
        bool isFloat = (style == ClockStyle::MinimalFloating) || !showBackground;
        SYSTEMTIME st = {};
        GetLocalTime(&st);
        struct CacheEntry {
            bool valid = false;
            int dpi = 0;
            int style = 0;
            bool isFloat = false;
            bool showSeconds = false;
            bool showDate = false;
            bool is24Hour = false;
            int fontWeight = 0;
            std::wstring fontFamily;
            WORD dayKey = 0;
            SIZE sz = {};
        };
        static CacheEntry s_cache;
        WORD dayKey = static_cast<WORD>(st.wMonth * 32 + st.wDay);
        if (s_cache.valid && s_cache.dpi == dpi &&
            s_cache.style == static_cast<int>(style) &&
            s_cache.isFloat == isFloat &&
            s_cache.showSeconds == showSeconds &&
            s_cache.showDate == showDate &&
            s_cache.is24Hour == is24Hour &&
            s_cache.fontWeight == fontWeight &&
            s_cache.fontFamily == fontFamily &&
            s_cache.dayKey == dayKey) {
            return s_cache.sz;
        }
        int padX = isFloat ? 12 : 20;
        int padY = isFloat ? 8 : 13;

        // Measure actual time + AM/PM + date width using the active clock font
        // so the bounding box tightly hugs any font family with zero dead air.
        int timePt = showSeconds ? 36 : 46;
        int timeH = -MulDiv(timePt, dpi, 72);
        int effW = std::clamp(fontWeight, 100, 900);
        int estTimeW = ScaleDpi(showSeconds ? 200 : 146, dpi);
        int estTimeH = ScaleDpi(showSeconds ? 44 : 56, dpi);
        int estApW = is24Hour ? 0 : ScaleDpi(32, dpi);
        int estDateW = showDate ? ScaleDpi(156, dpi) : 0;
        int estDateH = showDate ? ScaleDpi(14, dpi) : 0;

        HDC hdc = CreateCompatibleDC(nullptr);
        if (hdc) {
            const wchar_t* sampleTime =
                showSeconds ? (is24Hour ? L"00:00:00" : L"12:48:00")
                            : (is24Hour ? L"00:00" : L"12:48");
            HFONT tf = CreateFontW(timeH, 0, 0, 0, effW, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                   CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                   DEFAULT_PITCH | FF_DONTCARE,
                                   fontFamily.empty()
                                       ? L"Segoe UI Variable Display"
                                       : fontFamily.c_str());
            if (tf) {
                HGDIOBJ of = SelectObject(hdc, tf);
                SIZE ext = {};
                if (GetTextExtentPoint32W(hdc, sampleTime,
                                          static_cast<int>(wcslen(sampleTime)),
                                          &ext)) {
                    estTimeW = ext.cx;
                    TEXTMETRICW tm = {};
                    if (GetTextMetricsW(hdc, &tm)) {
                        estTimeH = std::max(ScaleDpi(24, dpi),
                                            static_cast<int>(tm.tmAscent));
                    } else {
                        estTimeH = ext.cy;
                    }
                }
                SelectObject(hdc, of);
                DeleteObject(tf);
            }
            if (!is24Hour) {
                HFONT af = CreateFontW(
                    -MulDiv(12, dpi, 72), 0, 0, 0, std::max(FW_MEDIUM, effW),
                    FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                    CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                    DEFAULT_PITCH | FF_DONTCARE,
                    fontFamily.empty() ? L"Segoe UI Variable Display"
                                       : fontFamily.c_str());
                if (af) {
                    HGDIOBJ of = SelectObject(hdc, af);
                    SIZE ext = {};
                    if (GetTextExtentPoint32W(hdc, L"PM", 2, &ext)) {
                        estApW = ext.cx + ScaleDpi(6, dpi);
                    }
                    SelectObject(hdc, of);
                    DeleteObject(af);
                }
            }
            if (showDate) {
                HFONT df = CreateFontW(
                    -MulDiv(10, dpi, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE,
                    FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                    CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                    DEFAULT_PITCH | FF_DONTCARE,
                    fontFamily.empty() ? L"Segoe UI Variable Display"
                                       : fontFamily.c_str());
                if (df) {
                    SYSTEMTIME st = {};
                    GetLocalTime(&st);
                    WCHAR dateBuf[64] = {};
                    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st,
                                    L"dddd, MMMM d", dateBuf,
                                    ARRAYSIZE(dateBuf), nullptr);
                    CharUpperW(dateBuf);
                    HGDIOBJ of = SelectObject(hdc, df);
                    SIZE ext = {};
                    int dlen = static_cast<int>(wcslen(dateBuf));
                    if (dlen > 0 &&
                        GetTextExtentPoint32W(hdc, dateBuf, dlen, &ext)) {
                        estDateW = ext.cx;
                        estDateH = std::max(ScaleDpi(10, dpi),
                                            MulDiv(10, dpi, 72));
                    }
                    SelectObject(hdc, of);
                    DeleteObject(df);
                }
            }
            DeleteDC(hdc);
        }

        // Balance right-side AM/PM cleanly around optically centered digits:
        // half of digits + AM/PM vs half of date, doubled for symmetry.
        int halfMain = (estTimeW + 1) / 2 + estApW;
        int halfDate = (estDateW + 1) / 2;
        int halfContent = std::max(halfMain, halfDate);
        // Slightly compact optical glyph-ink ratio (cap overhang/sidebearings).
        int w = halfContent * 2 + ScaleDpi(padX * 2, dpi);
        int rowGap = showDate ? ScaleDpi(9, dpi) : 0;
        // Time cap height + date cap height + minimal symmetric vertical padding.
        int h = static_cast<int>(estTimeH * 0.84f) + rowGap + estDateH +
                ScaleDpi(padY * 2, dpi);
        SIZE res = {std::max(ScaleDpi(120, dpi), w),
                    std::max(ScaleDpi(52, dpi), h)};
        s_cache = {true, dpi, static_cast<int>(style), isFloat, showSeconds,
                   showDate, is24Hour, fontWeight, fontFamily, dayKey, res};
        return res;
    }

    SIZE GetSizePx(int dpi) const {
        float s = SizeScale();
        SIZE base = GetBaseSizePx(dpi);
        return {static_cast<LONG>(base.cx * s + 0.5f),
                static_cast<LONG>(base.cy * s + 0.5f)};
    }

    RECT GetRect(const RECT& workAreaClient,
                 const RECT& clientBounds,
                 int dpi) const {
        SIZE sz = GetSizePx(dpi);
        int cx = (workAreaClient.left + workAreaClient.right) / 2;
        int rx = hasSavedPos ? x : (cx - sz.cx / 2);
        int ry = hasSavedPos ? y : (workAreaClient.top + ScaleDpi(34, dpi));
        if (clientBounds.right > clientBounds.left) {
            rx = std::clamp(rx, static_cast<int>(clientBounds.left),
                            std::max(static_cast<int>(clientBounds.left),
                                     static_cast<int>(clientBounds.right) -
                                         static_cast<int>(sz.cx)));
        }
        if (clientBounds.bottom > clientBounds.top) {
            ry = std::clamp(ry, static_cast<int>(clientBounds.top),
                            std::max(static_cast<int>(clientBounds.top),
                                     static_cast<int>(clientBounds.bottom) -
                                         static_cast<int>(sz.cy)));
        }
        return {rx, ry, rx + sz.cx, ry + sz.cy};
    }
};

enum class WidgetKind {
    None,
    Clock,
    Stats,
    Todo,
    Focus,
};

// ---- System Stats Widget (CPU / RAM / Disk) ----

struct SystemStatsWidgetState {
    bool enabled = true;
    bool hasSavedPos = false;
    int x = 0;
    int y = 0;
    int style = 0;       // 0 = Rings (circular SDF), 1 = Bars.
    int scalePct = 100;  // 60 .. 220%.
    bool showBackground = true;
    COLORREF bgColor = RGB(24, 27, 34);
    BYTE opacity = 152;
    int cornerRadius = 20;
    COLORREF cpuColor = RGB(96, 178, 255);
    COLORREF ramColor = RGB(122, 224, 168);
    COLORREF diskColor = RGB(255, 176, 94);
    std::wstring fontFamily;  // Empty = default (Bahnschrift + Segoe UI Variable).
    bool showDisk = true;
    bool locked = false;

    float SizeScale() const {
        return std::clamp(scalePct, 60, 220) / 100.0f;
    }

    SIZE GetBaseSizePx(int dpi) const {
        int baseW = (style == 0 && !showDisk) ? 228 : 326;
        int baseH = (style == 0) ? 128 : (showDisk ? 142 : 100);
        return {ScaleDpi(baseW, dpi), ScaleDpi(baseH, dpi)};
    }

    SIZE GetSizePx(int dpi) const {
        float s = SizeScale();
        SIZE base = GetBaseSizePx(dpi);
        return {static_cast<LONG>(base.cx * s + 0.5f),
                static_cast<LONG>(base.cy * s + 0.5f)};
    }

    RECT GetRect(int defaultCx,
                 int defaultTop,
                 const RECT& clientBounds,
                 int dpi) const {
        SIZE sz = GetSizePx(dpi);
        int rx = hasSavedPos ? x : (defaultCx - sz.cx / 2);
        int ry = hasSavedPos ? y : defaultTop;
        if (clientBounds.right > clientBounds.left) {
            rx = std::clamp(rx, static_cast<int>(clientBounds.left),
                            std::max(static_cast<int>(clientBounds.left),
                                     static_cast<int>(clientBounds.right) -
                                         static_cast<int>(sz.cx)));
        }
        if (clientBounds.bottom > clientBounds.top) {
            ry = std::clamp(ry, static_cast<int>(clientBounds.top),
                            std::max(static_cast<int>(clientBounds.top),
                                     static_cast<int>(clientBounds.bottom) -
                                         static_cast<int>(sz.cy)));
        }
        return {rx, ry, rx + sz.cx, ry + sz.cy};
    }
};

struct SystemStatsData {
    int cpuPct = 0;
    int ramPct = 0;
    int diskUsedPct = 0;
    double ramUsedGb = 0.0;
    double ramTotalGb = 0.0;
    double diskFreeGb = 0.0;
    double diskTotalGb = 0.0;
    WCHAR driveLabel[4] = L"C:";
    bool sampled = false;
};

class SystemStatsSampler {
public:
    void Sample(SystemStatsData& out) {
        FILETIME idleFt = {}, kernelFt = {}, userFt = {};
        if (GetSystemTimes(&idleFt, &kernelFt, &userFt)) {
            ULONGLONG idle = FileTimeToU64(idleFt);
            ULONGLONG kernel = FileTimeToU64(kernelFt);
            ULONGLONG user = FileTimeToU64(userFt);
            if (m_hasCpuBaseline) {
                ULONGLONG dIdle = idle - m_prevIdle;
                ULONGLONG dKernel = kernel - m_prevKernel;
                ULONGLONG dUser = user - m_prevUser;
                ULONGLONG total = dKernel + dUser;
                if (total > 0) {
                    ULONGLONG busy = total > dIdle ? (total - dIdle) : 0;
                    out.cpuPct = std::clamp(
                        static_cast<int>((busy * 100ULL + total / 2) / total),
                        0, 100);
                }
            }
            m_prevIdle = idle;
            m_prevKernel = kernel;
            m_prevUser = user;
            m_hasCpuBaseline = true;
        }

        MEMORYSTATUSEX mem = {};
        mem.dwLength = sizeof(mem);
        if (GlobalMemoryStatusEx(&mem) && mem.ullTotalPhys > 0) {
            out.ramPct = std::clamp(static_cast<int>(mem.dwMemoryLoad), 0, 100);
            const double gb = 1024.0 * 1024.0 * 1024.0;
            out.ramTotalGb = static_cast<double>(mem.ullTotalPhys) / gb;
            out.ramUsedGb =
                static_cast<double>(mem.ullTotalPhys - mem.ullAvailPhys) / gb;
        }

        WCHAR winDir[MAX_PATH] = {};
        WCHAR root[4] = L"C:\\";
        if (GetSystemWindowsDirectoryW(winDir, ARRAYSIZE(winDir)) >= 3 &&
            winDir[1] == L':') {
            root[0] = winDir[0];
        }
        out.driveLabel[0] = root[0];
        out.driveLabel[1] = L':';
        out.driveLabel[2] = L'\0';

        ULARGE_INTEGER freeAvail = {}, totalBytes = {}, totalFree = {};
        if (GetDiskFreeSpaceExW(root, &freeAvail, &totalBytes, &totalFree) &&
            totalBytes.QuadPart > 0) {
            const double gb = 1024.0 * 1024.0 * 1024.0;
            out.diskTotalGb = static_cast<double>(totalBytes.QuadPart) / gb;
            out.diskFreeGb = static_cast<double>(freeAvail.QuadPart) / gb;
            ULONGLONG used = totalBytes.QuadPart > freeAvail.QuadPart
                                 ? (totalBytes.QuadPart - freeAvail.QuadPart)
                                 : 0;
            out.diskUsedPct = std::clamp(
                static_cast<int>((used * 100ULL + totalBytes.QuadPart / 2) /
                                 totalBytes.QuadPart),
                0, 100);
        }
        out.sampled = true;
    }

private:
    static ULONGLONG FileTimeToU64(const FILETIME& ft) {
        return (static_cast<ULONGLONG>(ft.dwHighDateTime) << 32) |
               static_cast<ULONGLONG>(ft.dwLowDateTime);
    }

    bool m_hasCpuBaseline = false;
    ULONGLONG m_prevIdle = 0;
    ULONGLONG m_prevKernel = 0;
    ULONGLONG m_prevUser = 0;
};

// ---- Daily To-Do Widget ----

struct TodoItem {
    std::wstring id;
    std::wstring text;
    bool done = false;
};

struct TodoWidgetState {
    bool enabled = true;
    bool hasSavedPos = false;
    int x = 0;
    int y = 0;
    int width = 320;
    int height = 244;
    std::wstring title = L"Today";
    bool showBackground = true;
    COLORREF bgColor = RGB(24, 27, 34);
    BYTE opacity = 152;
    int cornerRadius = 20;
    COLORREF accentColor = RGB(120, 198, 255);
    std::wstring fontFamily;  // Empty = default UI font.
    bool locked = false;
    std::vector<TodoItem> items;

    static constexpr int kMinW96 = 220;
    static constexpr int kMinH96 = 114;
    static constexpr int kHeaderH96 = 44;
    static constexpr int kRowH96 = 44;
    static constexpr int kMaxItems = 40;

    RECT GetRect(int defaultCx,
                 int defaultTop,
                 const RECT& clientBounds,
                 int dpi) const {
        int w = ScaleDpi(std::clamp(width, kMinW96, 900), dpi);
        int h = ScaleDpi(std::clamp(height, kMinH96, 900), dpi);
        int rx = hasSavedPos ? x : (defaultCx - w / 2);
        int ry = hasSavedPos ? y : defaultTop;
        if (clientBounds.right > clientBounds.left) {
            rx = std::clamp(rx, static_cast<int>(clientBounds.left),
                            std::max(static_cast<int>(clientBounds.left),
                                     static_cast<int>(clientBounds.right) - w));
        }
        if (clientBounds.bottom > clientBounds.top) {
            ry = std::clamp(ry, static_cast<int>(clientBounds.top),
                            std::max(static_cast<int>(clientBounds.top),
                                     static_cast<int>(clientBounds.bottom) - h));
        }
        return {rx, ry, rx + w, ry + h};
    }

    static RECT AddButtonRect(const RECT& r, int dpi) {
        int sz = ScaleDpi(26, dpi);
        int margin = ScaleDpi(13, dpi);
        int hh = ScaleDpi(kHeaderH96, dpi);
        int right = r.right - margin;
        int top = r.top + (hh - sz) / 2;
        return {right - sz, top, right, top + sz};
    }

    int ContentTop(const RECT& r, int dpi) const {
        return title.empty() ? (r.top + ScaleDpi(12, dpi))
                             : (r.top + ScaleDpi(kHeaderH96 + 8, dpi));
    }

    int MaxVisibleRows(const RECT& r, int dpi) const {
        int avail = (r.bottom - ScaleDpi(10, dpi)) - ContentTop(r, dpi);
        int rh = ScaleDpi(kRowH96, dpi);
        return std::max(0, avail / std::max(1, rh));
    }

    RECT RowRect(const RECT& r, int rowIdx, int dpi) const {
        int top = ContentTop(r, dpi) + rowIdx * ScaleDpi(kRowH96, dpi);
        return {r.left + ScaleDpi(10, dpi), top, r.right - ScaleDpi(10, dpi),
                top + ScaleDpi(kRowH96, dpi)};
    }

    static RECT RowCheckRect(const RECT& row, int dpi) {
        int sz = ScaleDpi(20, dpi);
        int left = row.left + ScaleDpi(6, dpi);
        int top = row.top + ((row.bottom - row.top) - sz) / 2;
        return {left, top, left + sz, top + sz};
    }

    static RECT RowDeleteRect(const RECT& row, int dpi) {
        int sz = ScaleDpi(18, dpi);
        int right = row.right - ScaleDpi(2, dpi);
        int top = row.top + ((row.bottom - row.top) - sz) / 2;
        return {right - sz, top, right, top + sz};
    }
};

// ---- Focus / Pomodoro Pill + Full-Screen Flip-Clock State ----

enum class PomodoroPhase {
    Focus = 0,
    ShortBreak = 1,
    LongBreak = 2,
};

struct FocusWidgetState {
    bool enabled = true;
    bool hasSavedPos = false;
    int x = 0;
    int y = 0;
    int scalePct = 100;  // 60 .. 220%.
    bool showBackground = true;
    COLORREF bgColor = RGB(24, 27, 34);
    BYTE opacity = 152;
    int cornerRadius = 22;
    COLORREF accentColor = RGB(126, 152, 255);
    std::wstring fontFamily = L"Segoe UI Variable Display";
    int focusMinutes = 25;
    int shortBreakMinutes = 5;
    int longBreakMinutes = 15;
    bool autoAdvance = false;
    bool playChime = true;
    bool lightMode = false;
    bool locked = false;

    float SizeScale() const {
        return std::clamp(scalePct, 60, 220) / 100.0f;
    }

    int PhaseSeconds(PomodoroPhase p) const {
        switch (p) {
            case PomodoroPhase::ShortBreak:
                return std::clamp(shortBreakMinutes, 1, 60) * 60;
            case PomodoroPhase::LongBreak:
                return std::clamp(longBreakMinutes, 1, 90) * 60;
            case PomodoroPhase::Focus:
            default:
                return std::clamp(focusMinutes, 1, 180) * 60;
        }
    }

    COLORREF PhaseAccent(PomodoroPhase p) const {
        switch (p) {
            case PomodoroPhase::ShortBreak:
                return RGB(82, 214, 174);
            case PomodoroPhase::LongBreak:
                return RGB(178, 146, 255);
            case PomodoroPhase::Focus:
            default:
                return accentColor;
        }
    }

    SIZE GetBaseSizePx(int dpi) const {
        return {ScaleDpi(308, dpi), ScaleDpi(64, dpi)};
    }

    SIZE GetSizePx(int dpi) const {
        float s = SizeScale();
        SIZE base = GetBaseSizePx(dpi);
        return {static_cast<LONG>(base.cx * s + 0.5f),
                static_cast<LONG>(base.cy * s + 0.5f)};
    }

    RECT GetRect(int defaultCx,
                 int defaultTop,
                 const RECT& clientBounds,
                 int dpi) const {
        SIZE sz = GetSizePx(dpi);
        int rx = hasSavedPos ? x : (defaultCx - sz.cx / 2);
        int ry = hasSavedPos ? y : defaultTop;
        if (clientBounds.right > clientBounds.left) {
            rx = std::clamp(rx, static_cast<int>(clientBounds.left),
                            std::max(static_cast<int>(clientBounds.left),
                                     static_cast<int>(clientBounds.right) -
                                         static_cast<int>(sz.cx)));
        }
        if (clientBounds.bottom > clientBounds.top) {
            ry = std::clamp(ry, static_cast<int>(clientBounds.top),
                            std::max(static_cast<int>(clientBounds.top),
                                     static_cast<int>(clientBounds.bottom) -
                                         static_cast<int>(sz.cy)));
        }
        return {rx, ry, rx + sz.cx, ry + sz.cy};
    }

    static RECT PlayButtonRect(const RECT& r, int dpi, float s) {
        int h = r.bottom - r.top;
        int sz = std::clamp(ScaleDpi(static_cast<int>(30 * s + 0.5f), dpi), 20,
                            std::max(20, h - 12));
        int margin = ScaleDpi(static_cast<int>(12 * s + 0.5f), dpi);
        int right = r.right - margin;
        int top = r.top + (h - sz) / 2;
        return {right - sz, top, right, top + sz};
    }
};

struct PomodoroDigitFlip {
    int oldVal = 0;
    int newVal = 0;
    ULONGLONG startMs = 0;
    bool flipping = false;
};

struct PomodoroRuntime {
    PomodoroPhase phase = PomodoroPhase::Focus;
    bool running = false;
    int totalSec = 25 * 60;
    int remainingSec = 25 * 60;
    ULONGLONG lastTickMs = 0;
    ULONGLONG accumMs = 0;
    int completedFocus = 0;  // 0..4 cycle indicator.
    PomodoroDigitFlip digits[4];  // M1, M0, S1, S0.
    bool digitsInitialized = false;

    void SyncDigits(bool animate, ULONGLONG nowMs) {
        int mins = std::clamp(remainingSec / 60, 0, 99);
        int secs = std::clamp(remainingSec % 60, 0, 59);
        int target[4] = {mins / 10, mins % 10, secs / 10, secs % 10};
        if (!digitsInitialized) {
            for (int i = 0; i < 4; i++) {
                digits[i] = {target[i], target[i], 0, false};
            }
            digitsInitialized = true;
            return;
        }
        for (int i = 0; i < 4; i++) {
            if (digits[i].newVal != target[i]) {
                if (animate) {
                    digits[i].oldVal = digits[i].newVal;
                    digits[i].newVal = target[i];
                    digits[i].startMs = nowMs;
                    digits[i].flipping = true;
                } else {
                    digits[i].oldVal = target[i];
                    digits[i].newVal = target[i];
                    digits[i].flipping = false;
                }
            }
        }
    }

    bool IsAnyFlipping(ULONGLONG nowMs) {
        bool any = false;
        for (int i = 0; i < 4; i++) {
            if (digits[i].flipping) {
                if (nowMs >= digits[i].startMs + kFlipDurationMs) {
                    digits[i].flipping = false;
                    digits[i].oldVal = digits[i].newVal;
                } else {
                    any = true;
                }
            }
        }
        return any;
    }

    void SetPhase(PomodoroPhase p,
                  const FocusWidgetState& cfg,
                  bool animateDigits,
                  ULONGLONG nowMs) {
        phase = p;
        running = false;
        accumMs = 0;
        lastTickMs = nowMs;
        totalSec = cfg.PhaseSeconds(p);
        remainingSec = totalSec;
        SyncDigits(animateDigits, nowMs);
    }

    void Reset(const FocusWidgetState& cfg, ULONGLONG nowMs) {
        running = false;
        accumMs = 0;
        lastTickMs = nowMs;
        totalSec = cfg.PhaseSeconds(phase);
        remainingSec = totalSec;
        SyncDigits(true, nowMs);
    }

    void ToggleRun(ULONGLONG nowMs) {
        if (!running && remainingSec <= 0) {
            remainingSec = std::max(60, totalSec);
        }
        running = !running;
        lastTickMs = nowMs;
        accumMs = 0;
    }

    void AdjustMinutes(int deltaMin, ULONGLONG nowMs) {
        int next = std::clamp(remainingSec + deltaMin * 60, 60, 99 * 60);
        remainingSec = next;
        if (next > totalSec || !running) {
            totalSec = next;
        }
        SyncDigits(true, nowMs);
    }

    // Returns true if remainingSec changed; sets *outCompleted when hitting 0.
    bool Tick(ULONGLONG nowMs,
              const FocusWidgetState& cfg,
              bool* outCompleted) {
        if (outCompleted) {
            *outCompleted = false;
        }
        if (!running) {
            lastTickMs = nowMs;
            return false;
        }
        if (lastTickMs == 0 || nowMs <= lastTickMs) {
            lastTickMs = nowMs;
            return false;
        }
        ULONGLONG dt = std::min<ULONGLONG>(nowMs - lastTickMs, 10000);
        lastTickMs = nowMs;
        accumMs += dt;
        bool changed = false;
        while (accumMs >= 1000 && remainingSec > 0) {
            accumMs -= 1000;
            remainingSec--;
            changed = true;
        }
        if (changed) {
            SyncDigits(true, nowMs);
        }
        if (remainingSec <= 0) {
            running = false;
            accumMs = 0;
            if (outCompleted) {
                *outCompleted = true;
            }
            if (cfg.playChime) {
                MessageBeep(MB_ICONASTERISK);
            }
            AdvancePhase(cfg, nowMs, cfg.autoAdvance);
            return true;
        }
        return changed;
    }

    void AdvancePhase(const FocusWidgetState& cfg,
                      ULONGLONG nowMs,
                      bool startNext) {
        if (phase == PomodoroPhase::Focus) {
            completedFocus = (completedFocus + 1) % 4;
            phase = (completedFocus == 0) ? PomodoroPhase::LongBreak
                                          : PomodoroPhase::ShortBreak;
        } else {
            phase = PomodoroPhase::Focus;
        }
        totalSec = cfg.PhaseSeconds(phase);
        remainingSec = totalSec;
        running = startNext;
        accumMs = 0;
        lastTickMs = nowMs;
        SyncDigits(true, nowMs);
    }
};

struct ClearMacDockState {
    int theme = 0;       // 0 = Clear Liquid Glass, 1 = Frosted Light, 2 = Dark Obsidian
    int sizeMode = 1;    // 0 = Compact (28px), 1 = Standard (32px), 2 = Large (40px)
    int liftPx = 12;     // 4..48 logical px above bottom edge
    bool showSearch = true;
    bool showClock = true;
    bool showTrash = true;
    bool magnify = true;
    bool showPinned = true;
    bool showTrayChevron = true;
    bool fullWidthInApps = true;  // Replace native taskbar in apps with full-width OS26 bar.
    std::wstring fontFamily;  // Empty = default UI font.

    int IconPx(int dpi) const {
        int base = (sizeMode == 0) ? 28 : (sizeMode == 2 ? 40 : 32);
        return ScaleDpi(base, dpi);
    }

    int PadXPx(int dpi) const {
        int base = (sizeMode == 0) ? 12 : (sizeMode == 2 ? 16 : 14);
        return ScaleDpi(base, dpi);
    }

    int PadYPx(int dpi) const {
        int base = (sizeMode == 0) ? 9 : (sizeMode == 2 ? 11 : 10);
        return ScaleDpi(base, dpi);
    }

    int GapPx(int dpi) const {
        int base = (sizeMode == 0) ? 10 : (sizeMode == 2 ? 14 : 12);
        return ScaleDpi(base, dpi);
    }

    int PillHeightPx(int dpi) const {
        return IconPx(dpi) + PadYPx(dpi) * 2;
    }

    int LiftPx(int dpi) const {
        return ScaleDpi(std::clamp(liftPx, 4, 48), dpi);
    }
};

struct ResolvedDesktopItem {
    int lvIndex = -1;
    std::wstring parsingName;
    std::wstring displayName;
    ULONGLONG volumeSerial = 0;
    std::wstring fileId;
    POINT viewPos = {};
    RECT iconRect = {};
};

// ---------------------------------------------------------------------------
// GroupPersistence (strict UTF-8 JSON serializer & recursive-descent parser)
// ---------------------------------------------------------------------------

namespace GroupPersistence {

static std::string WideToUtf8(const std::wstring& input) {
    if (input.empty()) {
        return {};
    }
    int needed = WideCharToMultiByte(CP_UTF8, 0, input.data(),
                                     static_cast<int>(input.size()), nullptr, 0,
                                     nullptr, nullptr);
    if (needed <= 0) {
        return {};
    }
    std::string out(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, input.data(),
                        static_cast<int>(input.size()), out.data(), needed,
                        nullptr, nullptr);
    return out;
}

static std::wstring Utf8ToWide(const std::string& input) {
    if (input.empty()) {
        return {};
    }
    int needed = MultiByteToWideChar(CP_UTF8, 0, input.data(),
                                     static_cast<int>(input.size()), nullptr,
                                     0);
    if (needed <= 0) {
        return {};
    }
    std::wstring out(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, input.data(),
                        static_cast<int>(input.size()), out.data(), needed);
    return out;
}

static void AppendJsonString(std::string& out, const std::wstring& value) {
    std::string utf8 = WideToUtf8(value);
    out.push_back('"');
    for (unsigned char ch : utf8) {
        switch (ch) {
            case '"':
                out.append("\\\"");
                break;
            case '\\':
                out.append("\\\\");
                break;
            case '\b':
                out.append("\\b");
                break;
            case '\f':
                out.append("\\f");
                break;
            case '\n':
                out.append("\\n");
                break;
            case '\r':
                out.append("\\r");
                break;
            case '\t':
                out.append("\\t");
                break;
            default:
                if (ch < 0x20) {
                    char esc[8] = {};
                    snprintf(esc, sizeof(esc), "\\u%04X", ch);
                    out.append(esc);
                } else {
                    out.push_back(static_cast<char>(ch));
                }
                break;
        }
    }
    out.push_back('"');
}

static std::string SerializeGroups(const std::vector<DesktopGroup>& groups,
                                   int plusButtonCorner,
                                   const DesktopClockState* clock = nullptr,
                                   const SystemStatsWidgetState* stats = nullptr,
                                   const TodoWidgetState* todo = nullptr,
                                   const FocusWidgetState* focus = nullptr,
                                   const bool* autoHideTaskbar = nullptr,
                                   const int* desktopTaskbarStyle = nullptr,
                                   const int* desktopTaskbarWidthMode = nullptr,
                                   const int* desktopTaskbarLiftPx = nullptr,
                                   const ClearMacDockState* dock = nullptr) {
    std::string out;
    out.reserve(640 + groups.size() * 256);
    out.append("{\n");
    out.append("  \"version\": 1,\n");
    out.append("  \"plusButtonCorner\": ");
    out.append(std::to_string(plusButtonCorner));
    out.append(",\n");
    if (autoHideTaskbar) {
        out.append(std::string("  \"autoHideTaskbarOnDesktop\": ") +
                   (*autoHideTaskbar ? "true" : "false") + ",\n");
    }
    if (desktopTaskbarStyle) {
        out.append("  \"desktopTaskbarStyle\": " +
                   std::to_string(*desktopTaskbarStyle) + ",\n");
    }
    if (desktopTaskbarWidthMode) {
        out.append("  \"desktopTaskbarWidthMode\": " +
                   std::to_string(*desktopTaskbarWidthMode) + ",\n");
    }
    if (desktopTaskbarLiftPx) {
        out.append("  \"desktopTaskbarLiftPx\": " +
                   std::to_string(*desktopTaskbarLiftPx) + ",\n");
    }
    if (dock) {
        out.append("  \"clearMacDock\": {\n");
        out.append("    \"theme\": " + std::to_string(dock->theme) + ",\n");
        out.append("    \"sizeMode\": " + std::to_string(dock->sizeMode) +
                   ",\n");
        out.append("    \"liftPx\": " + std::to_string(dock->liftPx) + ",\n");
        out.append(std::string("    \"showSearch\": ") +
                   (dock->showSearch ? "true" : "false") + ",\n");
        out.append(std::string("    \"showClock\": ") +
                   (dock->showClock ? "true" : "false") + ",\n");
        out.append(std::string("    \"showTrash\": ") +
                   (dock->showTrash ? "true" : "false") + ",\n");
        out.append(std::string("    \"magnify\": ") +
                   (dock->magnify ? "true" : "false") + ",\n");
        out.append(std::string("    \"showPinned\": ") +
                   (dock->showPinned ? "true" : "false") + ",\n");
        out.append(std::string("    \"showTrayChevron\": ") +
                   (dock->showTrayChevron ? "true" : "false") + ",\n");
        out.append(std::string("    \"fullWidthInApps\": ") +
                   (dock->fullWidthInApps ? "true" : "false") + ",\n");
        out.append("    \"fontFamily\": ");
        AppendJsonString(out, dock->fontFamily);
        out.append("\n");
        out.append("  },\n");
    }
    if (clock) {
        out.append("  \"clock\": {\n");
        out.append(std::string("    \"enabled\": ") +
                   (clock->enabled ? "true" : "false") + ",\n");
        out.append(std::string("    \"hasSavedPos\": ") +
                   (clock->hasSavedPos ? "true" : "false") + ",\n");
        out.append("    \"style\": " +
                   std::to_string(static_cast<int>(clock->style)) + ",\n");
        out.append("    \"sizePreset\": " +
                   std::to_string(clock->sizePreset) + ",\n");
        out.append("    \"fontScalePct\": " +
                   std::to_string(clock->fontScalePct) + ",\n");
        out.append("    \"x\": " + std::to_string(clock->x) + ",\n");
        out.append("    \"y\": " + std::to_string(clock->y) + ",\n");
        out.append(std::string("    \"showBackground\": ") +
                   (clock->showBackground ? "true" : "false") + ",\n");
        out.append(std::string("    \"showTextShadow\": ") +
                   (clock->showTextShadow ? "true" : "false") + ",\n");
        out.append("    \"bgColor\": ");
        AppendJsonString(out, FormatHexColor(clock->bgColor));
        out.append(",\n");
        out.append("    \"opacity\": " + std::to_string(clock->opacity) +
                   ",\n");
        out.append("    \"cornerRadius\": " +
                   std::to_string(clock->cornerRadius) + ",\n");
        out.append(std::string("    \"useCustomTextColor\": ") +
                   (clock->useCustomTextColor ? "true" : "false") + ",\n");
        out.append("    \"textColor\": ");
        AppendJsonString(out, FormatHexColor(clock->textColor));
        out.append(",\n");
        out.append("    \"accentColor\": ");
        AppendJsonString(out, FormatHexColor(clock->accentColor));
        out.append(",\n");
        out.append(std::string("    \"useCustomDateColor\": ") +
                   (clock->useCustomDateColor ? "true" : "false") + ",\n");
        out.append("    \"dateColor\": ");
        AppendJsonString(out, FormatHexColor(clock->dateColor));
        out.append(",\n");
        out.append("    \"fontFamily\": ");
        AppendJsonString(out, clock->fontFamily);
        out.append(",\n");
        out.append("    \"fontWeight\": " +
                   std::to_string(clock->fontWeight) + ",\n");
        out.append(std::string("    \"is24Hour\": ") +
                   (clock->is24Hour ? "true" : "false") + ",\n");
        out.append(std::string("    \"showSeconds\": ") +
                   (clock->showSeconds ? "true" : "false") + ",\n");
        out.append(std::string("    \"showDate\": ") +
                   (clock->showDate ? "true" : "false") + ",\n");
        out.append(std::string("    \"locked\": ") +
                   (clock->locked ? "true" : "false") + "\n");
        out.append("  },\n");
    }
    if (stats) {
        out.append("  \"statsWidget\": {\n");
        out.append(std::string("    \"enabled\": ") +
                   (stats->enabled ? "true" : "false") + ",\n");
        out.append(std::string("    \"hasSavedPos\": ") +
                   (stats->hasSavedPos ? "true" : "false") + ",\n");
        out.append("    \"x\": " + std::to_string(stats->x) + ",\n");
        out.append("    \"y\": " + std::to_string(stats->y) + ",\n");
        out.append("    \"style\": " + std::to_string(stats->style) + ",\n");
        out.append("    \"scalePct\": " + std::to_string(stats->scalePct) +
                   ",\n");
        out.append(std::string("    \"showBackground\": ") +
                   (stats->showBackground ? "true" : "false") + ",\n");
        out.append("    \"bgColor\": ");
        AppendJsonString(out, FormatHexColor(stats->bgColor));
        out.append(",\n");
        out.append("    \"opacity\": " + std::to_string(stats->opacity) +
                   ",\n");
        out.append("    \"cornerRadius\": " +
                   std::to_string(stats->cornerRadius) + ",\n");
        out.append("    \"cpuColor\": ");
        AppendJsonString(out, FormatHexColor(stats->cpuColor));
        out.append(",\n");
        out.append("    \"ramColor\": ");
        AppendJsonString(out, FormatHexColor(stats->ramColor));
        out.append(",\n");
        out.append("    \"diskColor\": ");
        AppendJsonString(out, FormatHexColor(stats->diskColor));
        out.append(",\n");
        out.append("    \"fontFamily\": ");
        AppendJsonString(out, stats->fontFamily);
        out.append(",\n");
        out.append(std::string("    \"showDisk\": ") +
                   (stats->showDisk ? "true" : "false") + ",\n");
        out.append(std::string("    \"locked\": ") +
                   (stats->locked ? "true" : "false") + "\n");
        out.append("  },\n");
    }
    if (todo) {
        out.append("  \"todoWidget\": {\n");
        out.append(std::string("    \"enabled\": ") +
                   (todo->enabled ? "true" : "false") + ",\n");
        out.append(std::string("    \"hasSavedPos\": ") +
                   (todo->hasSavedPos ? "true" : "false") + ",\n");
        out.append("    \"x\": " + std::to_string(todo->x) + ",\n");
        out.append("    \"y\": " + std::to_string(todo->y) + ",\n");
        out.append("    \"width\": " + std::to_string(todo->width) + ",\n");
        out.append("    \"height\": " + std::to_string(todo->height) + ",\n");
        out.append("    \"title\": ");
        AppendJsonString(out, todo->title);
        out.append(",\n");
        out.append(std::string("    \"showBackground\": ") +
                   (todo->showBackground ? "true" : "false") + ",\n");
        out.append("    \"bgColor\": ");
        AppendJsonString(out, FormatHexColor(todo->bgColor));
        out.append(",\n");
        out.append("    \"opacity\": " + std::to_string(todo->opacity) +
                   ",\n");
        out.append("    \"cornerRadius\": " +
                   std::to_string(todo->cornerRadius) + ",\n");
        out.append("    \"accentColor\": ");
        AppendJsonString(out, FormatHexColor(todo->accentColor));
        out.append(",\n");
        out.append("    \"fontFamily\": ");
        AppendJsonString(out, todo->fontFamily);
        out.append(",\n");
        out.append(std::string("    \"locked\": ") +
                   (todo->locked ? "true" : "false") + ",\n");
        out.append("    \"items\": [\n");
        for (size_t i = 0; i < todo->items.size(); i++) {
            const TodoItem& it = todo->items[i];
            out.append("      { \"id\": ");
            AppendJsonString(out, it.id);
            out.append(", \"text\": ");
            AppendJsonString(out, it.text);
            out.append(std::string(", \"done\": ") +
                       (it.done ? "true" : "false") + " }");
            out.append(i + 1 < todo->items.size() ? ",\n" : "\n");
        }
        out.append("    ]\n");
        out.append("  },\n");
    }
    if (focus) {
        out.append("  \"focusWidget\": {\n");
        out.append(std::string("    \"enabled\": ") +
                   (focus->enabled ? "true" : "false") + ",\n");
        out.append(std::string("    \"hasSavedPos\": ") +
                   (focus->hasSavedPos ? "true" : "false") + ",\n");
        out.append("    \"x\": " + std::to_string(focus->x) + ",\n");
        out.append("    \"y\": " + std::to_string(focus->y) + ",\n");
        out.append("    \"scalePct\": " + std::to_string(focus->scalePct) +
                   ",\n");
        out.append(std::string("    \"showBackground\": ") +
                   (focus->showBackground ? "true" : "false") + ",\n");
        out.append("    \"bgColor\": ");
        AppendJsonString(out, FormatHexColor(focus->bgColor));
        out.append(",\n");
        out.append("    \"opacity\": " + std::to_string(focus->opacity) +
                   ",\n");
        out.append("    \"cornerRadius\": " +
                   std::to_string(focus->cornerRadius) + ",\n");
        out.append("    \"accentColor\": ");
        AppendJsonString(out, FormatHexColor(focus->accentColor));
        out.append(",\n");
        out.append("    \"fontFamily\": ");
        AppendJsonString(out, focus->fontFamily);
        out.append(",\n");
        out.append("    \"focusMinutes\": " +
                   std::to_string(focus->focusMinutes) + ",\n");
        out.append("    \"shortBreakMinutes\": " +
                   std::to_string(focus->shortBreakMinutes) + ",\n");
        out.append("    \"longBreakMinutes\": " +
                   std::to_string(focus->longBreakMinutes) + ",\n");
        out.append(std::string("    \"autoAdvance\": ") +
                   (focus->autoAdvance ? "true" : "false") + ",\n");
        out.append(std::string("    \"playChime\": ") +
                   (focus->playChime ? "true" : "false") + ",\n");
        out.append(std::string("    \"lightMode\": ") +
                   (focus->lightMode ? "true" : "false") + ",\n");
        out.append(std::string("    \"locked\": ") +
                   (focus->locked ? "true" : "false") + "\n");
        out.append("  },\n");
    }
    out.append("  \"groups\": [\n");

    for (size_t i = 0; i < groups.size(); i++) {
        const DesktopGroup& g = groups[i];
        out.append("    {\n");
        out.append("      \"id\": ");
        AppendJsonString(out, g.id);
        out.append(",\n");
        out.append("      \"name\": ");
        AppendJsonString(out, g.name);
        out.append(",\n");
        out.append("      \"x\": " + std::to_string(g.x) + ",\n");
        out.append("      \"y\": " + std::to_string(g.y) + ",\n");
        out.append("      \"width\": " + std::to_string(g.width) + ",\n");
        out.append("      \"height\": " + std::to_string(g.height) + ",\n");
        out.append("      \"bgColor\": ");
        AppendJsonString(out, FormatHexColor(g.bgColor));
        out.append(",\n");
        out.append("      \"opacity\": " + std::to_string(g.opacity) + ",\n");
        out.append("      \"borderColor\": ");
        AppendJsonString(out, FormatHexColor(g.borderColor));
        out.append(",\n");
        out.append("      \"borderOpacity\": " +
                   std::to_string(g.borderOpacity) + ",\n");
        out.append("      \"cornerRadius\": " + std::to_string(g.cornerRadius) +
                   ",\n");
        out.append(std::string("      \"locked\": ") +
                   (g.locked ? "true" : "false") + ",\n");
        out.append(std::string("      \"autoLayout\": ") +
                   (g.autoLayout ? "true" : "false") + ",\n");
        out.append("      \"fontFamily\": ");
        AppendJsonString(out, g.fontFamily);
        out.append(",\n");
        out.append("      \"members\": [\n");

        for (size_t j = 0; j < g.members.size(); j++) {
            const DesktopGroupMember& m = g.members[j];
            out.append("        {\n");
            out.append("          \"parsingName\": ");
            AppendJsonString(out, m.parsingName);
            out.append(",\n");
            out.append("          \"displayName\": ");
            AppendJsonString(out, m.displayName);
            out.append(",\n");
            out.append("          \"volumeSerial\": ");
            {
                WCHAR serialHex[20] = {};
                swprintf_s(serialHex, L"0x%016llX", m.volumeSerial);
                AppendJsonString(out, serialHex);
            }
            out.append(",\n");
            out.append("          \"fileId\": ");
            AppendJsonString(out, m.fileId);
            out.append(",\n");
            out.append("          \"relX\": " + std::to_string(m.relX) + ",\n");
            out.append("          \"relY\": " + std::to_string(m.relY) + ",\n");
            out.append("          \"missingSinceUnix\": " +
                       std::to_string(m.missingSinceUnix) + "\n");
            out.append(j + 1 < g.members.size() ? "        },\n"
                                                : "        }\n");
        }

        out.append("      ]\n");
        out.append(i + 1 < groups.size() ? "    },\n" : "    }\n");
    }

    out.append("  ]\n");
    out.append("}\n");
    return out;
}

struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool boolVal = false;
    double numVal = 0.0;
    std::wstring strVal;
    std::vector<JsonValue> arrVal;
    std::unordered_map<std::wstring, JsonValue> objVal;

    const JsonValue* Find(const std::wstring& key) const {
        if (type != Type::Object) {
            return nullptr;
        }
        auto it = objVal.find(key);
        return it == objVal.end() ? nullptr : &it->second;
    }

    std::wstring AsString(const std::wstring& fallback = {}) const {
        return type == Type::String ? strVal : fallback;
    }

    int AsInt(int fallback) const {
        if (type != Type::Number) {
            return fallback;
        }
        return static_cast<int>(llround(numVal));
    }

    LONGLONG AsInt64(LONGLONG fallback) const {
        if (type != Type::Number) {
            return fallback;
        }
        return static_cast<LONGLONG>(llround(numVal));
    }

    ULONGLONG AsUInt64(ULONGLONG fallback) const {
        if (type != Type::Number || numVal < 0.0) {
            return fallback;
        }
        return static_cast<ULONGLONG>(numVal);
    }
};

// Note: volumeSerial is serialized as a decimal string-free JSON integer, which
// fits in double up to 2^53; also accept string hex/dec for full 64-bit safety.
class JsonParser {
public:
    explicit JsonParser(const std::string& src) : m_src(src) {}

    bool Parse(JsonValue* out) {
        SkipWs();
        if (!ParseValue(out, 0)) {
            return false;
        }
        SkipWs();
        return m_pos == m_src.size();
    }

private:
    static constexpr int kMaxDepth = 32;
    const std::string& m_src;
    size_t m_pos = 0;

    void SkipWs() {
        while (m_pos < m_src.size()) {
            char c = m_src[m_pos];
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                m_pos++;
            } else {
                break;
            }
        }
    }

    bool Match(const char* literal) {
        size_t len = strlen(literal);
        if (m_pos + len <= m_src.size() &&
            m_src.compare(m_pos, len, literal) == 0) {
            m_pos += len;
            return true;
        }
        return false;
    }

    bool ParseHex4(unsigned int* out) {
        if (m_pos + 4 > m_src.size()) {
            return false;
        }
        unsigned int val = 0;
        for (int i = 0; i < 4; i++) {
            char c = m_src[m_pos++];
            val <<= 4;
            if (c >= '0' && c <= '9') {
                val |= static_cast<unsigned int>(c - '0');
            } else if (c >= 'a' && c <= 'f') {
                val |= static_cast<unsigned int>(10 + c - 'a');
            } else if (c >= 'A' && c <= 'F') {
                val |= static_cast<unsigned int>(10 + c - 'A');
            } else {
                return false;
            }
        }
        *out = val;
        return true;
    }

    static void AppendCodePointUtf8(std::string& utf8, unsigned int cp) {
        if (cp <= 0x7F) {
            utf8.push_back(static_cast<char>(cp));
        } else if (cp <= 0x7FF) {
            utf8.push_back(static_cast<char>(0xC0 | (cp >> 6)));
            utf8.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else if (cp <= 0xFFFF) {
            utf8.push_back(static_cast<char>(0xE0 | (cp >> 12)));
            utf8.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            utf8.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        } else if (cp <= 0x10FFFF) {
            utf8.push_back(static_cast<char>(0xF0 | (cp >> 18)));
            utf8.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            utf8.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            utf8.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }

    bool ParseString(std::wstring* out) {
        if (m_pos >= m_src.size() || m_src[m_pos] != '"') {
            return false;
        }
        m_pos++;
        std::string utf8;
        while (m_pos < m_src.size()) {
            unsigned char c = static_cast<unsigned char>(m_src[m_pos++]);
            if (c == '"') {
                *out = Utf8ToWide(utf8);
                return true;
            }
            if (c == '\\') {
                if (m_pos >= m_src.size()) {
                    return false;
                }
                char esc = m_src[m_pos++];
                switch (esc) {
                    case '"':
                    case '\\':
                    case '/':
                        utf8.push_back(esc);
                        break;
                    case 'b':
                        utf8.push_back('\b');
                        break;
                    case 'f':
                        utf8.push_back('\f');
                        break;
                    case 'n':
                        utf8.push_back('\n');
                        break;
                    case 'r':
                        utf8.push_back('\r');
                        break;
                    case 't':
                        utf8.push_back('\t');
                        break;
                    case 'u': {
                        unsigned int u1 = 0;
                        if (!ParseHex4(&u1)) {
                            return false;
                        }
                        if (u1 >= 0xD800 && u1 <= 0xDBFF) {
                            if (m_pos + 2 <= m_src.size() &&
                                m_src[m_pos] == '\\' &&
                                m_src[m_pos + 1] == 'u') {
                                m_pos += 2;
                                unsigned int u2 = 0;
                                if (!ParseHex4(&u2) || u2 < 0xDC00 ||
                                    u2 > 0xDFFF) {
                                    return false;
                                }
                                unsigned int cp =
                                    0x10000 + (((u1 - 0xD800) << 10) |
                                               (u2 - 0xDC00));
                                AppendCodePointUtf8(utf8, cp);
                            } else {
                                return false;
                            }
                        } else {
                            AppendCodePointUtf8(utf8, u1);
                        }
                        break;
                    }
                    default:
                        return false;
                }
            } else if (c < 0x20) {
                return false;
            } else {
                utf8.push_back(static_cast<char>(c));
            }
        }
        return false;
    }

    bool ParseNumber(double* out) {
        size_t start = m_pos;
        if (m_pos < m_src.size() && m_src[m_pos] == '-') {
            m_pos++;
        }
        if (m_pos >= m_src.size()) {
            return false;
        }
        if (m_src[m_pos] == '0') {
            m_pos++;
        } else if (m_src[m_pos] >= '1' && m_src[m_pos] <= '9') {
            while (m_pos < m_src.size() && m_src[m_pos] >= '0' &&
                   m_src[m_pos] <= '9') {
                m_pos++;
            }
        } else {
            return false;
        }
        if (m_pos < m_src.size() && m_src[m_pos] == '.') {
            m_pos++;
            if (m_pos >= m_src.size() || m_src[m_pos] < '0' ||
                m_src[m_pos] > '9') {
                return false;
            }
            while (m_pos < m_src.size() && m_src[m_pos] >= '0' &&
                   m_src[m_pos] <= '9') {
                m_pos++;
            }
        }
        if (m_pos < m_src.size() &&
            (m_src[m_pos] == 'e' || m_src[m_pos] == 'E')) {
            m_pos++;
            if (m_pos < m_src.size() &&
                (m_src[m_pos] == '+' || m_src[m_pos] == '-')) {
                m_pos++;
            }
            if (m_pos >= m_src.size() || m_src[m_pos] < '0' ||
                m_src[m_pos] > '9') {
                return false;
            }
            while (m_pos < m_src.size() && m_src[m_pos] >= '0' &&
                   m_src[m_pos] <= '9') {
                m_pos++;
            }
        }
        std::string token = m_src.substr(start, m_pos - start);
        char* endPtr = nullptr;
        double val = strtod(token.c_str(), &endPtr);
        if (endPtr != token.c_str() + token.size()) {
            return false;
        }
        *out = val;
        return true;
    }

    bool ParseValue(JsonValue* out, int depth) {
        if (depth > kMaxDepth) {
            return false;
        }
        SkipWs();
        if (m_pos >= m_src.size()) {
            return false;
        }
        char c = m_src[m_pos];
        if (c == 'n') {
            if (!Match("null")) {
                return false;
            }
            out->type = JsonValue::Type::Null;
            return true;
        }
        if (c == 't') {
            if (!Match("true")) {
                return false;
            }
            out->type = JsonValue::Type::Bool;
            out->boolVal = true;
            return true;
        }
        if (c == 'f') {
            if (!Match("false")) {
                return false;
            }
            out->type = JsonValue::Type::Bool;
            out->boolVal = false;
            return true;
        }
        if (c == '"') {
            out->type = JsonValue::Type::String;
            return ParseString(&out->strVal);
        }
        if (c == '[') {
            m_pos++;
            out->type = JsonValue::Type::Array;
            SkipWs();
            if (m_pos < m_src.size() && m_src[m_pos] == ']') {
                m_pos++;
                return true;
            }
            while (true) {
                JsonValue elem;
                if (!ParseValue(&elem, depth + 1)) {
                    return false;
                }
                out->arrVal.push_back(std::move(elem));
                SkipWs();
                if (m_pos >= m_src.size()) {
                    return false;
                }
                if (m_src[m_pos] == ']') {
                    m_pos++;
                    return true;
                }
                if (m_src[m_pos] != ',') {
                    return false;
                }
                m_pos++;
            }
        }
        if (c == '{') {
            m_pos++;
            out->type = JsonValue::Type::Object;
            SkipWs();
            if (m_pos < m_src.size() && m_src[m_pos] == '}') {
                m_pos++;
                return true;
            }
            while (true) {
                SkipWs();
                std::wstring key;
                if (!ParseString(&key)) {
                    return false;
                }
                SkipWs();
                if (m_pos >= m_src.size() || m_src[m_pos] != ':') {
                    return false;
                }
                m_pos++;
                JsonValue val;
                if (!ParseValue(&val, depth + 1)) {
                    return false;
                }
                out->objVal.insert_or_assign(std::move(key), std::move(val));
                SkipWs();
                if (m_pos >= m_src.size()) {
                    return false;
                }
                if (m_src[m_pos] == '}') {
                    m_pos++;
                    return true;
                }
                if (m_src[m_pos] != ',') {
                    return false;
                }
                m_pos++;
            }
        }
        if (c == '-' || (c >= '0' && c <= '9')) {
            out->type = JsonValue::Type::Number;
            return ParseNumber(&out->numVal);
        }
        return false;
    }
};

static bool DeserializeGroups(const std::string& jsonText,
                              std::vector<DesktopGroup>* outGroups,
                              int* outPlusCorner,
                              DesktopClockState* outClock = nullptr,
                              SystemStatsWidgetState* outStats = nullptr,
                              TodoWidgetState* outTodo = nullptr,
                              FocusWidgetState* outFocus = nullptr,
                              bool* outAutoHideTaskbar = nullptr,
                              int* outDesktopTaskbarStyle = nullptr,
                              int* outDesktopTaskbarWidthMode = nullptr,
                              int* outDesktopTaskbarLiftPx = nullptr,
                              ClearMacDockState* outDock = nullptr) {
    if (!outGroups) {
        return false;
    }
    JsonValue root;
    JsonParser parser(jsonText);
    if (!parser.Parse(&root) || root.type != JsonValue::Type::Object) {
        return false;
    }

    if (outPlusCorner) {
        if (const JsonValue* v = root.Find(L"plusButtonCorner")) {
            int corner = v->AsInt(1);
            *outPlusCorner = std::clamp(corner, 0, 3);
        }
    }
    if (outAutoHideTaskbar) {
        if (const JsonValue* v = root.Find(L"autoHideTaskbarOnDesktop");
            v && v->type == JsonValue::Type::Bool) {
            *outAutoHideTaskbar = v->boolVal;
        }
    }
    if (outDesktopTaskbarStyle) {
        if (const JsonValue* v = root.Find(L"desktopTaskbarStyle")) {
            *outDesktopTaskbarStyle = std::clamp(v->AsInt(4), 0, 4);
        }
    }
    if (outDesktopTaskbarWidthMode) {
        if (const JsonValue* v = root.Find(L"desktopTaskbarWidthMode")) {
            *outDesktopTaskbarWidthMode = std::clamp(v->AsInt(0), 0, 3);
        }
    }
    if (outDesktopTaskbarLiftPx) {
        if (const JsonValue* v = root.Find(L"desktopTaskbarLiftPx")) {
            *outDesktopTaskbarLiftPx = std::clamp(v->AsInt(18), 0, 64);
        }
    }
    if (outDock) {
        if (const JsonValue* dv = root.Find(L"clearMacDock");
            dv && dv->type == JsonValue::Type::Object) {
            if (const JsonValue* v = dv->Find(L"theme"))
                outDock->theme = std::clamp(v->AsInt(0), 0, 2);
            if (const JsonValue* v = dv->Find(L"sizeMode"))
                outDock->sizeMode = std::clamp(v->AsInt(1), 0, 2);
            if (const JsonValue* v = dv->Find(L"liftPx"))
                outDock->liftPx = std::clamp(v->AsInt(14), 4, 48);
            if (const JsonValue* v = dv->Find(L"showSearch");
                v && v->type == JsonValue::Type::Bool)
                outDock->showSearch = v->boolVal;
            if (const JsonValue* v = dv->Find(L"showClock");
                v && v->type == JsonValue::Type::Bool)
                outDock->showClock = v->boolVal;
            if (const JsonValue* v = dv->Find(L"showTrash");
                v && v->type == JsonValue::Type::Bool)
                outDock->showTrash = v->boolVal;
            if (const JsonValue* v = dv->Find(L"magnify");
                v && v->type == JsonValue::Type::Bool)
                outDock->magnify = v->boolVal;
            if (const JsonValue* v = dv->Find(L"showPinned");
                v && v->type == JsonValue::Type::Bool)
                outDock->showPinned = v->boolVal;
            if (const JsonValue* v = dv->Find(L"showTrayChevron");
                v && v->type == JsonValue::Type::Bool)
                outDock->showTrayChevron = v->boolVal;
            if (const JsonValue* v = dv->Find(L"fullWidthInApps");
                v && v->type == JsonValue::Type::Bool)
                outDock->fullWidthInApps = v->boolVal;
            if (const JsonValue* v = dv->Find(L"fontFamily")) {
                std::wstring fam = TrimWhitespace(v->AsString());
                if (fam.size() <= 31) outDock->fontFamily = std::move(fam);
            }
        }
    }

    if (outClock) {
        if (const JsonValue* cv = root.Find(L"clock");
            cv && cv->type == JsonValue::Type::Object) {
            if (const JsonValue* v = cv->Find(L"enabled");
                v && v->type == JsonValue::Type::Bool) {
                outClock->enabled = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"hasSavedPos");
                v && v->type == JsonValue::Type::Bool) {
                outClock->hasSavedPos = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"style")) {
                outClock->style =
                    static_cast<ClockStyle>(std::clamp(v->AsInt(0), 0, 2));
            }
            if (const JsonValue* v = cv->Find(L"sizePreset")) {
                outClock->sizePreset = std::clamp(v->AsInt(1), 0, 2);
                // Legacy migration if fontScalePct is absent.
                outClock->fontScalePct =
                    outClock->sizePreset <= 0 ? 84
                    : outClock->sizePreset >= 2 ? 124
                                                : 100;
            }
            if (const JsonValue* v = cv->Find(L"fontScalePct")) {
                outClock->fontScalePct = std::clamp(v->AsInt(100), 50, 260);
            }
            if (const JsonValue* v = cv->Find(L"x")) {
                outClock->x = v->AsInt(0);
            }
            if (const JsonValue* v = cv->Find(L"y")) {
                outClock->y = v->AsInt(0);
            }
            if (const JsonValue* v = cv->Find(L"showBackground");
                v && v->type == JsonValue::Type::Bool) {
                outClock->showBackground = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"showTextShadow");
                v && v->type == JsonValue::Type::Bool) {
                outClock->showTextShadow = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"bgColor")) {
                COLORREF parsed = outClock->bgColor;
                if (ParseHexColorString(v->AsString().c_str(), &parsed)) {
                    outClock->bgColor = parsed;
                }
            }
            if (const JsonValue* v = cv->Find(L"opacity")) {
                outClock->opacity =
                    static_cast<BYTE>(std::clamp(v->AsInt(150), 0, 255));
            }
            if (const JsonValue* v = cv->Find(L"cornerRadius")) {
                outClock->cornerRadius =
                    std::clamp(v->AsInt(22), 0, 40);
            }
            if (const JsonValue* v = cv->Find(L"useCustomTextColor");
                v && v->type == JsonValue::Type::Bool) {
                outClock->useCustomTextColor = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"textColor")) {
                COLORREF parsed = outClock->textColor;
                if (ParseHexColorString(v->AsString().c_str(), &parsed)) {
                    outClock->textColor = parsed;
                }
            }
            if (const JsonValue* v = cv->Find(L"accentColor")) {
                COLORREF parsed = outClock->accentColor;
                if (ParseHexColorString(v->AsString().c_str(), &parsed)) {
                    outClock->accentColor = parsed;
                }
            }
            if (const JsonValue* v = cv->Find(L"useCustomDateColor");
                v && v->type == JsonValue::Type::Bool) {
                outClock->useCustomDateColor = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"dateColor")) {
                COLORREF parsed = outClock->dateColor;
                if (ParseHexColorString(v->AsString().c_str(), &parsed)) {
                    outClock->dateColor = parsed;
                }
            }
            if (const JsonValue* v = cv->Find(L"fontFamily")) {
                std::wstring fam = TrimWhitespace(v->AsString());
                if (!fam.empty() && fam.size() < LF_FACESIZE) {
                    outClock->fontFamily = std::move(fam);
                }
            }
            if (const JsonValue* v = cv->Find(L"fontWeight")) {
                outClock->fontWeight = std::clamp(v->AsInt(FW_SEMIBOLD), 100, 900);
            }
            if (const JsonValue* v = cv->Find(L"is24Hour");
                v && v->type == JsonValue::Type::Bool) {
                outClock->is24Hour = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"showSeconds");
                v && v->type == JsonValue::Type::Bool) {
                outClock->showSeconds = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"showDate");
                v && v->type == JsonValue::Type::Bool) {
                outClock->showDate = v->boolVal;
            }
            if (const JsonValue* v = cv->Find(L"locked");
                v && v->type == JsonValue::Type::Bool) {
                outClock->locked = v->boolVal;
            }
        }
    }

    if (outStats) {
        if (const JsonValue* sv = root.Find(L"statsWidget");
            sv && sv->type == JsonValue::Type::Object) {
            if (const JsonValue* v = sv->Find(L"enabled");
                v && v->type == JsonValue::Type::Bool)
                outStats->enabled = v->boolVal;
            if (const JsonValue* v = sv->Find(L"hasSavedPos");
                v && v->type == JsonValue::Type::Bool)
                outStats->hasSavedPos = v->boolVal;
            if (const JsonValue* v = sv->Find(L"x")) outStats->x = v->AsInt(0);
            if (const JsonValue* v = sv->Find(L"y")) outStats->y = v->AsInt(0);
            if (const JsonValue* v = sv->Find(L"style"))
                outStats->style = std::clamp(v->AsInt(0), 0, 1);
            if (const JsonValue* v = sv->Find(L"scalePct"))
                outStats->scalePct = std::clamp(v->AsInt(100), 60, 220);
            if (const JsonValue* v = sv->Find(L"showBackground");
                v && v->type == JsonValue::Type::Bool)
                outStats->showBackground = v->boolVal;
            if (const JsonValue* v = sv->Find(L"bgColor")) {
                COLORREF c = outStats->bgColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outStats->bgColor = c;
            }
            if (const JsonValue* v = sv->Find(L"opacity"))
                outStats->opacity =
                    static_cast<BYTE>(std::clamp(v->AsInt(152), 0, 255));
            if (const JsonValue* v = sv->Find(L"cornerRadius"))
                outStats->cornerRadius = std::clamp(v->AsInt(18), 0, 36);
            if (const JsonValue* v = sv->Find(L"cpuColor")) {
                COLORREF c = outStats->cpuColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outStats->cpuColor = c;
            }
            if (const JsonValue* v = sv->Find(L"ramColor")) {
                COLORREF c = outStats->ramColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outStats->ramColor = c;
            }
            if (const JsonValue* v = sv->Find(L"diskColor")) {
                COLORREF c = outStats->diskColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outStats->diskColor = c;
            }
            if (const JsonValue* v = sv->Find(L"fontFamily")) {
                std::wstring fam = TrimWhitespace(v->AsString());
                if (fam.size() <= 31) outStats->fontFamily = std::move(fam);
            }
            if (const JsonValue* v = sv->Find(L"showDisk");
                v && v->type == JsonValue::Type::Bool)
                outStats->showDisk = v->boolVal;
            if (const JsonValue* v = sv->Find(L"locked");
                v && v->type == JsonValue::Type::Bool)
                outStats->locked = v->boolVal;
        }
    }

    if (outTodo) {
        if (const JsonValue* tv = root.Find(L"todoWidget");
            tv && tv->type == JsonValue::Type::Object) {
            if (const JsonValue* v = tv->Find(L"enabled");
                v && v->type == JsonValue::Type::Bool)
                outTodo->enabled = v->boolVal;
            if (const JsonValue* v = tv->Find(L"hasSavedPos");
                v && v->type == JsonValue::Type::Bool)
                outTodo->hasSavedPos = v->boolVal;
            if (const JsonValue* v = tv->Find(L"x")) outTodo->x = v->AsInt(0);
            if (const JsonValue* v = tv->Find(L"y")) outTodo->y = v->AsInt(0);
            if (const JsonValue* v = tv->Find(L"width"))
                outTodo->width = std::clamp(
                    v->AsInt(286), TodoWidgetState::kMinW96, 900);
            if (const JsonValue* v = tv->Find(L"height"))
                outTodo->height = std::clamp(
                    v->AsInt(180), TodoWidgetState::kMinH96, 900);
            if (const JsonValue* v = tv->Find(L"title"))
                outTodo->title = TrimWhitespace(v->AsString(L""));
            if (const JsonValue* v = tv->Find(L"showBackground");
                v && v->type == JsonValue::Type::Bool)
                outTodo->showBackground = v->boolVal;
            if (const JsonValue* v = tv->Find(L"bgColor")) {
                COLORREF c = outTodo->bgColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outTodo->bgColor = c;
            }
            if (const JsonValue* v = tv->Find(L"opacity"))
                outTodo->opacity =
                    static_cast<BYTE>(std::clamp(v->AsInt(152), 0, 255));
            if (const JsonValue* v = tv->Find(L"cornerRadius"))
                outTodo->cornerRadius = std::clamp(v->AsInt(18), 0, 36);
            if (const JsonValue* v = tv->Find(L"accentColor")) {
                COLORREF c = outTodo->accentColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outTodo->accentColor = c;
            }
            if (const JsonValue* v = tv->Find(L"fontFamily")) {
                std::wstring fam = TrimWhitespace(v->AsString());
                if (fam.size() <= 31) outTodo->fontFamily = std::move(fam);
            }
            if (const JsonValue* v = tv->Find(L"locked");
                v && v->type == JsonValue::Type::Bool)
                outTodo->locked = v->boolVal;
            if (const JsonValue* iv = tv->Find(L"items");
                iv && iv->type == JsonValue::Type::Array) {
                outTodo->items.clear();
                for (const JsonValue& e : iv->arrVal) {
                    if (e.type != JsonValue::Type::Object ||
                        outTodo->items.size() >= TodoWidgetState::kMaxItems)
                        continue;
                    TodoItem it;
                    if (const JsonValue* v = e.Find(L"id"))
                        it.id = v->AsString();
                    if (const JsonValue* v = e.Find(L"text"))
                        it.text = TrimWhitespace(v->AsString(L""));
                    if (const JsonValue* v = e.Find(L"done");
                        v && v->type == JsonValue::Type::Bool)
                        it.done = v->boolVal;
                    if (!it.text.empty()) {
                        if (it.id.empty()) {
                            it.id =
                                L"t_" + std::to_wstring(outTodo->items.size());
                        }
                        outTodo->items.push_back(std::move(it));
                    }
                }
            }
        }
    }

    if (outFocus) {
        if (const JsonValue* fv = root.Find(L"focusWidget");
            fv && fv->type == JsonValue::Type::Object) {
            if (const JsonValue* v = fv->Find(L"enabled");
                v && v->type == JsonValue::Type::Bool)
                outFocus->enabled = v->boolVal;
            if (const JsonValue* v = fv->Find(L"hasSavedPos");
                v && v->type == JsonValue::Type::Bool)
                outFocus->hasSavedPos = v->boolVal;
            if (const JsonValue* v = fv->Find(L"x")) outFocus->x = v->AsInt(0);
            if (const JsonValue* v = fv->Find(L"y")) outFocus->y = v->AsInt(0);
            if (const JsonValue* v = fv->Find(L"scalePct"))
                outFocus->scalePct = std::clamp(v->AsInt(100), 60, 220);
            if (const JsonValue* v = fv->Find(L"showBackground");
                v && v->type == JsonValue::Type::Bool)
                outFocus->showBackground = v->boolVal;
            if (const JsonValue* v = fv->Find(L"bgColor")) {
                COLORREF c = outFocus->bgColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outFocus->bgColor = c;
            }
            if (const JsonValue* v = fv->Find(L"opacity"))
                outFocus->opacity =
                    static_cast<BYTE>(std::clamp(v->AsInt(152), 0, 255));
            if (const JsonValue* v = fv->Find(L"cornerRadius"))
                outFocus->cornerRadius = std::clamp(v->AsInt(18), 0, 36);
            if (const JsonValue* v = fv->Find(L"accentColor")) {
                COLORREF c = outFocus->accentColor;
                if (ParseHexColorString(v->AsString().c_str(), &c))
                    outFocus->accentColor = c;
            }
            if (const JsonValue* v = fv->Find(L"fontFamily")) {
                std::wstring fam = TrimWhitespace(v->AsString());
                if (!fam.empty() && fam.size() <= 31)
                    outFocus->fontFamily = std::move(fam);
            }
            if (const JsonValue* v = fv->Find(L"focusMinutes"))
                outFocus->focusMinutes = std::clamp(v->AsInt(25), 1, 180);
            if (const JsonValue* v = fv->Find(L"shortBreakMinutes"))
                outFocus->shortBreakMinutes = std::clamp(v->AsInt(5), 1, 60);
            if (const JsonValue* v = fv->Find(L"longBreakMinutes"))
                outFocus->longBreakMinutes = std::clamp(v->AsInt(15), 1, 90);
            if (const JsonValue* v = fv->Find(L"autoAdvance");
                v && v->type == JsonValue::Type::Bool)
                outFocus->autoAdvance = v->boolVal;
            if (const JsonValue* v = fv->Find(L"playChime");
                v && v->type == JsonValue::Type::Bool)
                outFocus->playChime = v->boolVal;
            if (const JsonValue* v = fv->Find(L"lightMode");
                v && v->type == JsonValue::Type::Bool)
                outFocus->lightMode = v->boolVal;
            if (const JsonValue* v = fv->Find(L"locked");
                v && v->type == JsonValue::Type::Bool)
                outFocus->locked = v->boolVal;
        }
    }

    std::vector<DesktopGroup> loaded;
    std::unordered_set<std::wstring> seenIds;

    const JsonValue* groupsVal = root.Find(L"groups");
    if (!groupsVal || groupsVal->type != JsonValue::Type::Array) {
        *outGroups = std::move(loaded);
        return true;
    }

    for (const JsonValue& gv : groupsVal->arrVal) {
        if (gv.type != JsonValue::Type::Object ||
            loaded.size() >= kMaxGroups) {
            continue;
        }
        DesktopGroup g;
        if (const JsonValue* v = gv.Find(L"id")) {
            g.id = v->AsString();
        }
        if (g.id.empty() || !seenIds.insert(g.id).second) {
            g.id = GenerateGroupId();
            seenIds.insert(g.id);
        }
        if (const JsonValue* v = gv.Find(L"name")) {
            g.name = TrimWhitespace(v->AsString(L""));
        } else {
            g.name.clear();
        }
        if (const JsonValue* v = gv.Find(L"x")) {
            g.x = v->AsInt(120);
        }
        if (const JsonValue* v = gv.Find(L"y")) {
            g.y = v->AsInt(120);
        }
        if (const JsonValue* v = gv.Find(L"width")) {
            g.width = std::clamp(v->AsInt(kDefaultWidth96), kMinWidth96, 4096);
        }
        if (const JsonValue* v = gv.Find(L"height")) {
            g.height =
                std::clamp(v->AsInt(kDefaultHeight96), kMinHeight96, 4096);
        }
        if (const JsonValue* v = gv.Find(L"bgColor")) {
            COLORREF parsed = g.bgColor;
            if (ParseHexColorString(v->AsString().c_str(), &parsed)) {
                g.bgColor = parsed;
            }
        }
        if (const JsonValue* v = gv.Find(L"opacity")) {
            g.opacity = static_cast<BYTE>(std::clamp(v->AsInt(145), 10, 255));
        }
        if (const JsonValue* v = gv.Find(L"borderColor")) {
            COLORREF parsed = g.borderColor;
            if (ParseHexColorString(v->AsString().c_str(), &parsed)) {
                g.borderColor = parsed;
            }
        }
        if (const JsonValue* v = gv.Find(L"borderOpacity")) {
            g.borderOpacity =
                static_cast<BYTE>(std::clamp(v->AsInt(46), 0, 255));
        }
        if (const JsonValue* v = gv.Find(L"cornerRadius")) {
            g.cornerRadius = std::clamp(v->AsInt(14), kMinCornerRadius,
                                        kMaxCornerRadius);
        }
        if (const JsonValue* v = gv.Find(L"locked")) {
            if (v->type == JsonValue::Type::Bool) {
                g.locked = v->boolVal;
            }
        }
        if (const JsonValue* v = gv.Find(L"autoLayout")) {
            if (v->type == JsonValue::Type::Bool) {
                g.autoLayout = v->boolVal;
            }
        }
        if (const JsonValue* v = gv.Find(L"fontFamily")) {
            std::wstring fam = TrimWhitespace(v->AsString());
            if (fam.size() <= 31) {
                g.fontFamily = std::move(fam);
            }
        }

        if (const JsonValue* membersVal = gv.Find(L"members");
            membersVal && membersVal->type == JsonValue::Type::Array) {
            std::unordered_set<std::wstring> seenMembers;
            for (const JsonValue& mv : membersVal->arrVal) {
                if (mv.type != JsonValue::Type::Object) {
                    continue;
                }
                DesktopGroupMember m;
                if (const JsonValue* v = mv.Find(L"parsingName")) {
                    m.parsingName = v->AsString();
                }
                if (const JsonValue* v = mv.Find(L"displayName")) {
                    m.displayName = v->AsString();
                }
                if (m.parsingName.empty() && m.displayName.empty()) {
                    continue;
                }
                std::wstring dedupeKey =
                    !m.parsingName.empty() ? ToLowerCopy(m.parsingName)
                                           : L"disp:" + ToLowerCopy(m.displayName);
                if (!seenMembers.insert(dedupeKey).second) {
                    continue;
                }
                if (const JsonValue* v = mv.Find(L"volumeSerial")) {
                    if (v->type == JsonValue::Type::String) {
                        m.volumeSerial = wcstoull(v->strVal.c_str(), nullptr, 0);
                    } else {
                        m.volumeSerial = v->AsUInt64(0);
                    }
                }
                if (const JsonValue* v = mv.Find(L"fileId")) {
                    m.fileId = v->AsString();
                }
                if (const JsonValue* v = mv.Find(L"relX")) {
                    m.relX = v->AsInt(0);
                }
                if (const JsonValue* v = mv.Find(L"relY")) {
                    m.relY = v->AsInt(0);
                }
                if (const JsonValue* v = mv.Find(L"missingSinceUnix")) {
                    m.missingSinceUnix = v->AsInt64(0);
                }
                g.members.push_back(std::move(m));
            }
        }

        g.effectiveRect = {g.x, g.y, g.x + g.width, g.y + g.height};
        loaded.push_back(std::move(g));
    }

    *outGroups = std::move(loaded);
    return true;
}

static std::wstring ResolveStoragePath() {
    WCHAR buffer[MAX_PATH] = {};
    size_t len = Wh_GetModStoragePath(buffer, ARRAYSIZE(buffer));
    if (len > 0 && len < ARRAYSIZE(buffer)) {
        SHCreateDirectoryExW(nullptr, buffer, nullptr);
        std::wstring path = buffer;
        if (!path.empty() && path.back() != L'\\' && path.back() != L'/') {
            path.push_back(L'\\');
        }
        path.append(L"desktop_groups.json");
        return path;
    }

    // Fallback when storage path is unavailable.
    WCHAR localAppData[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0,
                                   localAppData)) &&
        localAppData[0]) {
        std::wstring dir = std::wstring(localAppData) +
                           L"\\DesktopShortcutCleaner";
        SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
        return dir + L"\\desktop_groups.json";
    }

    return {};
}

static bool SaveToFile(const std::wstring& path,
                       const std::vector<DesktopGroup>& groups,
                       int plusButtonCorner,
                       const DesktopClockState* clock = nullptr,
                       const SystemStatsWidgetState* stats = nullptr,
                       const TodoWidgetState* todo = nullptr,
                       const FocusWidgetState* focus = nullptr,
                       const bool* autoHideTaskbar = nullptr,
                       const int* desktopTaskbarStyle = nullptr,
                       const int* desktopTaskbarWidthMode = nullptr,
                       const int* desktopTaskbarLiftPx = nullptr,
                       const ClearMacDockState* dock = nullptr) {
    if (path.empty()) {
        return false;
    }

    std::string data = SerializeGroups(groups, plusButtonCorner, clock, stats,
                                       todo, focus, autoHideTaskbar,
                                       desktopTaskbarStyle,
                                       desktopTaskbarWidthMode,
                                       desktopTaskbarLiftPx, dock);
    std::wstring tmpPath = path + L".tmp";

    HANDLE hFile = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL | FILE_FLAG_WRITE_THROUGH,
                               nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Groups: failed to open temp file for save (err=%lu)",
               GetLastError());
        return false;
    }

    const char* ptr = data.data();
    size_t remaining = data.size();
    bool ok = true;
    while (remaining > 0) {
        DWORD chunk =
            remaining > 65536 ? 65536 : static_cast<DWORD>(remaining);
        DWORD written = 0;
        if (!WriteFile(hFile, ptr, chunk, &written, nullptr) ||
            written != chunk) {
            ok = false;
            break;
        }
        ptr += written;
        remaining -= written;
    }

    if (ok) {
        FlushFileBuffers(hFile);
    }
    CloseHandle(hFile);

    if (!ok) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }

    if (!MoveFileExW(tmpPath.c_str(), path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        Sleep(10);
        if (!MoveFileExW(tmpPath.c_str(), path.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            Wh_Log(L"Groups: failed to commit saved file (err=%lu)",
                   GetLastError());
            DeleteFileW(tmpPath.c_str());
            return false;
        }
    }

    return true;
}

static bool LoadFromFile(const std::wstring& path,
                         std::vector<DesktopGroup>* outGroups,
                         int* outPlusCorner,
                         DesktopClockState* outClock = nullptr,
                         SystemStatsWidgetState* outStats = nullptr,
                         TodoWidgetState* outTodo = nullptr,
                         FocusWidgetState* outFocus = nullptr,
                         bool* outAutoHideTaskbar = nullptr,
                         int* outDesktopTaskbarStyle = nullptr,
                         int* outDesktopTaskbarWidthMode = nullptr,
                         int* outDesktopTaskbarLiftPx = nullptr,
                         ClearMacDockState* outDock = nullptr) {
    if (path.empty() || !outGroups) {
        return false;
    }

    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                               nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER size = {};
    if (!GetFileSizeEx(hFile, &size) || size.QuadPart < 0 ||
        static_cast<unsigned long long>(size.QuadPart) > kMaxPersistFileBytes) {
        CloseHandle(hFile);
        return false;
    }

    std::string contents(static_cast<size_t>(size.QuadPart), '\0');
    size_t offset = 0;
    while (offset < contents.size()) {
        size_t rem = contents.size() - offset;
        DWORD chunk = rem > 65536 ? 65536 : static_cast<DWORD>(rem);
        DWORD read = 0;
        if (!ReadFile(hFile, contents.data() + offset, chunk, &read, nullptr)) {
            CloseHandle(hFile);
            return false;
        }
        if (read == 0) {
            break;
        }
        offset += read;
    }
    CloseHandle(hFile);
    contents.resize(offset);

    if (!DeserializeGroups(contents, outGroups, outPlusCorner, outClock,
                           outStats, outTodo, outFocus, outAutoHideTaskbar,
                           outDesktopTaskbarStyle, outDesktopTaskbarWidthMode,
                           outDesktopTaskbarLiftPx, outDock)) {
        Wh_Log(L"Groups: corrupt persistence file ignored: \"%ls\"",
               path.c_str());
        return false;
    }
    return true;
}

}  // namespace GroupPersistence

// ---------------------------------------------------------------------------
// DesktopItemResolver (exact IFolderView PIDL + NTFS 128-bit FileId identity)
// ---------------------------------------------------------------------------

namespace DesktopItemResolver {

static bool QueryFileIdentity(const std::wstring& path,
                              ULONGLONG* outVolumeSerial,
                              std::wstring* outFileId) {
    *outVolumeSerial = 0;
    outFileId->clear();

    // Virtual shell items (::{CLSID}) and network shares are skipped to avoid
    // bogus handles or SMB stalls on the desktop thread.
    if (path.empty() || path.rfind(L"::", 0) == 0 ||
        PathIsNetworkPathW(path.c_str())) {
        return false;
    }

    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return false;
    }

    HANDLE hFile = CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    struct LocalFileIdInfo {
        ULONGLONG VolumeSerialNumber;
        BYTE Identifier[16];
    };
    static_assert(sizeof(LocalFileIdInfo) == 24, "Unexpected FILE_ID_INFO size");

    bool ok = false;
    LocalFileIdInfo idInfo = {};
    // FILE_INFO_BY_HANDLE_CLASS::FileIdInfo == 18 (Windows 8+).
    if (GetFileInformationByHandleEx(
            hFile, static_cast<FILE_INFO_BY_HANDLE_CLASS>(18), &idInfo,
            sizeof(idInfo))) {
        *outVolumeSerial = idInfo.VolumeSerialNumber;
        WCHAR hex[33] = {};
        for (int i = 0; i < 16; i++) {
            swprintf_s(hex + i * 2, 3, L"%02X",
                       idInfo.Identifier[i]);
        }
        *outFileId = hex;
        ok = true;
    } else {
        BY_HANDLE_FILE_INFORMATION basic = {};
        if (GetFileInformationByHandle(hFile, &basic)) {
            *outVolumeSerial = basic.dwVolumeSerialNumber;
            WCHAR hex[17] = {};
            swprintf_s(hex, L"%08lX%08lX", basic.nFileIndexHigh,
                       basic.nFileIndexLow);
            *outFileId = hex;
            ok = true;
        }
    }

    CloseHandle(hFile);
    return ok;
}

static std::wstring GetListViewItemTextSafe(HWND listView, int index) {
    WCHAR buf[512] = {};
    LVITEMW item = {};
    item.iSubItem = 0;
    item.pszText = buf;
    item.cchTextMax = ARRAYSIZE(buf);
    SendMessageW(listView, LVM_GETITEMTEXTW, static_cast<WPARAM>(index),
                 reinterpret_cast<LPARAM>(&item));
    return buf;
}

static bool AcquireDesktopFolderView2(HWND listView,
                                      ComPtr<IFolderView2>* outFv2) {
    if (!outFv2) {
        return false;
    }
    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr,
                                CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER,
                                IID_IShellWindows,
                                reinterpret_cast<void**>(
                                    shellWindows.ReleaseAndGetAddressOf()))) ||
        !shellWindows) {
        return false;
    }

    VARIANT vtLoc = {};
    vtLoc.vt = VT_I4;
    vtLoc.lVal = CSIDL_DESKTOP;
    VARIANT vtEmpty = {};
    vtEmpty.vt = VT_EMPTY;
    long hwndDesktop = 0;
    ComPtr<IDispatch> disp;
    HRESULT hr = shellWindows->FindWindowSW(
        &vtLoc, &vtEmpty, SWC_DESKTOP, &hwndDesktop, SWFO_NEEDDISPATCH,
        disp.ReleaseAndGetAddressOf());
    if (FAILED(hr) || !disp) {
        return false;
    }

    HWND topHwnd = reinterpret_cast<HWND>(static_cast<LONG_PTR>(hwndDesktop));
    if (topHwnd && listView && topHwnd != listView &&
        !IsChild(topHwnd, listView)) {
        return false;
    }

    ComPtr<IServiceProvider> sp;
    if (FAILED(disp->QueryInterface(
            IID_IServiceProvider,
            reinterpret_cast<void**>(sp.ReleaseAndGetAddressOf()))) ||
        !sp) {
        return false;
    }

    ComPtr<IShellBrowser> browser;
    if (FAILED(sp->QueryService(
            SID_STopLevelBrowser, IID_IShellBrowser,
            reinterpret_cast<void**>(browser.ReleaseAndGetAddressOf()))) ||
        !browser) {
        return false;
    }

    ComPtr<IShellView> shellView;
    if (FAILED(browser->QueryActiveShellView(
            shellView.ReleaseAndGetAddressOf())) ||
        !shellView) {
        return false;
    }

    if (FAILED(shellView->QueryInterface(
            IID_IFolderView2,
            reinterpret_cast<void**>(outFv2->ReleaseAndGetAddressOf()))) ||
        !*outFv2) {
        return false;
    }

    return true;
}

static bool EnumerateViaFolderView(HWND listView,
                                   std::vector<ResolvedDesktopItem>* outItems) {
    ComPtr<IFolderView2> folderView;
    if (!AcquireDesktopFolderView2(listView, &folderView) || !folderView) {
        return false;
    }

    ComPtr<IShellFolder> desktopFolder;
    if (FAILED(SHGetDesktopFolder(desktopFolder.ReleaseAndGetAddressOf())) ||
        !desktopFolder) {
        return false;
    }

    int lvCount = ListView_GetItemCount(listView);
    std::vector<std::wstring> lvTexts(lvCount > 0 ? lvCount : 0);
    std::vector<POINT> lvPositions(lvCount > 0 ? lvCount : 0);
    std::vector<bool> lvUsed(lvCount > 0 ? lvCount : 0, false);

    for (int i = 0; i < lvCount; i++) {
        lvTexts[i] = GetListViewItemTextSafe(listView, i);
        ListView_GetItemPosition(listView, i, &lvPositions[i]);
    }

    int fvCount = 0;
    if (FAILED(folderView->ItemCount(SVGIO_ALLVIEW, &fvCount)) || fvCount < 0) {
        return false;
    }

    outItems->clear();
    outItems->reserve(fvCount);

    for (int i = 0; i < fvCount; i++) {
        LPITEMIDLIST rawPidl = nullptr;
        if (FAILED(folderView->Item(i, &rawPidl)) || !rawPidl) {
            continue;
        }
        UniquePidl pidl(rawPidl);

        std::wstring parsingName;
        std::wstring displayName;
        ShellDisplayNameToString(desktopFolder.Get(), pidl.get(),
                                 SHGDN_FORPARSING, &parsingName);
        ShellDisplayNameToString(desktopFolder.Get(), pidl.get(), SHGDN_NORMAL,
                                 &displayName);
        if (parsingName.empty() && displayName.empty()) {
            continue;
        }

        POINT fvPos = {};
        bool hasFvPos = SUCCEEDED(folderView->GetItemPosition(pidl.get(), &fvPos));

        // Map PIDL to exact ListView item index.
        int matchedLv = -1;
        if (i < lvCount && !lvUsed[i] &&
            EqualsIgnoreCase(lvTexts[i], displayName) &&
            (!hasFvPos || (lvPositions[i].x == fvPos.x &&
                           lvPositions[i].y == fvPos.y))) {
            matchedLv = i;
        }
        if (matchedLv < 0 && hasFvPos) {
            for (int j = 0; j < lvCount; j++) {
                if (!lvUsed[j] && EqualsIgnoreCase(lvTexts[j], displayName) &&
                    lvPositions[j].x == fvPos.x &&
                    lvPositions[j].y == fvPos.y) {
                    matchedLv = j;
                    break;
                }
            }
        }
        if (matchedLv < 0) {
            for (int j = 0; j < lvCount; j++) {
                if (!lvUsed[j] && EqualsIgnoreCase(lvTexts[j], displayName)) {
                    matchedLv = j;
                    break;
                }
            }
        }
        if (matchedLv < 0 && hasFvPos) {
            for (int j = 0; j < lvCount; j++) {
                if (!lvUsed[j] && lvPositions[j].x == fvPos.x &&
                    lvPositions[j].y == fvPos.y) {
                    matchedLv = j;
                    break;
                }
            }
        }

        if (matchedLv >= 0) {
            lvUsed[matchedLv] = true;
        }

        ResolvedDesktopItem info;
        info.lvIndex = matchedLv;
        info.parsingName = std::move(parsingName);
        info.displayName = std::move(displayName);
        QueryFileIdentity(info.parsingName, &info.volumeSerial, &info.fileId);

        if (matchedLv >= 0) {
            info.viewPos = lvPositions[matchedLv];
            if (!ListView_GetItemRect(listView, matchedLv, &info.iconRect,
                                      LVIR_ICON)) {
                info.iconRect = {info.viewPos.x, info.viewPos.y,
                                 info.viewPos.x + 48, info.viewPos.y + 48};
            }
        } else if (hasFvPos) {
            info.viewPos = fvPos;
        }

        outItems->push_back(std::move(info));
    }

    return true;
}

static bool EnumerateFallback(HWND listView,
                              std::vector<ResolvedDesktopItem>* outItems) {
    ComPtr<IShellFolder> desktopFolder;
    if (FAILED(SHGetDesktopFolder(desktopFolder.ReleaseAndGetAddressOf())) ||
        !desktopFolder) {
        return false;
    }

    ComPtr<IEnumIDList> enumerator;
    if (FAILED(desktopFolder->EnumObjects(
            nullptr, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
            enumerator.ReleaseAndGetAddressOf())) ||
        !enumerator) {
        return false;
    }

    int lvCount = ListView_GetItemCount(listView);
    std::unordered_map<std::wstring, std::vector<int>> lvByName;
    for (int i = 0; i < lvCount; i++) {
        lvByName[ToLowerCopy(GetListViewItemTextSafe(listView, i))].push_back(i);
    }

    outItems->clear();
    LPITEMIDLIST rawPidl = nullptr;
    while (enumerator->Next(1, &rawPidl, nullptr) == S_OK) {
        UniquePidl pidl(rawPidl);
        rawPidl = nullptr;

        std::wstring parsingName;
        std::wstring displayName;
        ShellDisplayNameToString(desktopFolder.Get(), pidl.get(),
                                 SHGDN_FORPARSING, &parsingName);
        ShellDisplayNameToString(desktopFolder.Get(), pidl.get(), SHGDN_NORMAL,
                                 &displayName);
        if (parsingName.empty() && displayName.empty()) {
            continue;
        }

        int matchedLv = -1;
        auto it = lvByName.find(ToLowerCopy(displayName));
        if (it != lvByName.end() && it->second.size() == 1) {
            matchedLv = it->second[0];
        }

        ResolvedDesktopItem info;
        info.lvIndex = matchedLv;
        info.parsingName = std::move(parsingName);
        info.displayName = std::move(displayName);
        QueryFileIdentity(info.parsingName, &info.volumeSerial, &info.fileId);
        if (matchedLv >= 0) {
            ListView_GetItemPosition(listView, matchedLv, &info.viewPos);
            ListView_GetItemRect(listView, matchedLv, &info.iconRect,
                                 LVIR_ICON);
        }
        outItems->push_back(std::move(info));
    }

    return true;
}

static bool EnumerateDesktopItems(HWND listView,
                                  std::vector<ResolvedDesktopItem>* outItems,
                                  bool* outUsedExactFolderView) {
    if (!listView || !outItems) {
        return false;
    }
    if (EnumerateViaFolderView(listView, outItems)) {
        if (outUsedExactFolderView) {
            *outUsedExactFolderView = true;
        }
        return true;
    }
    if (outUsedExactFolderView) {
        *outUsedExactFolderView = false;
    }
    return EnumerateFallback(listView, outItems);
}

}  // namespace DesktopItemResolver

// Uniform grid metrics shared by all auto-layout groups.
struct GroupGridMetrics {
    int cellW = 80;
    int cellH = 80;
    int padX = 16;
    int padTop = 48;
    int padBottom = 16;
    int cols = 1;
    int rows = 1;
    int gridStartX = 16;   // Centered X offset inside group width.
    int anchorOffX = 0;    // Offset from viewPos.x to icon center X.
    int anchorOffY = 0;    // Offset from viewPos.y to icon top Y.
};

struct SnapGuide {
    bool vertical = true;
    int pos = 0;
    int start = 0;
    int end = 0;
    bool isScreenCenter = false;
};

struct GroupRectAnim {
    std::wstring groupId;
    RECT from = {};
    RECT to = {};
    DWORD startTick = 0;
    DWORD durationMs = kAnimMoveMs;
    bool isSpawnPop = false;
};

struct IconPosAnim {
    int lvIndex = -1;
    POINT from = {};
    POINT to = {};
    DWORD startTick = 0;
    DWORD durationMs = kAnimReflowMs;
    std::wstring groupId;
};

struct DyingGroupVisual {
    DesktopGroup snapshot;
    DWORD startTick = 0;
    DWORD durationMs = kAnimDeleteMs;
};

struct HoverAnimState {
    float value = 0.0f;
    float from = 0.0f;
    float to = 0.0f;
    DWORD startTick = 0;
};

enum class GroupAlignMode {
    CenterH,
    CenterV,
    CenterBoth,
    AlignLeft,
    AlignRight,
    AlignTop,
    AlignBottom,
    DistributeH,
    DistributeV,
    MatchSize,
};

struct DyingGuide {
    SnapGuide guide;
    DWORD startTick = 0;
    DWORD durationMs = kGuideFadeMs;
};

static float EaseOutCubic(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    float inv = 1.0f - t;
    return 1.0f - inv * inv * inv;
}

static float EaseOutQuint(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    float inv = 1.0f - t;
    return 1.0f - inv * inv * inv * inv * inv;
}

// Gentle macOS-style spring settle (minimal ~2% overshoot).
static float EaseOutBackSubtle(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    constexpr float s = 0.85f;
    float p = t - 1.0f;
    return 1.0f + (s + 1.0f) * p * p * p + s * p * p;
}

static bool SystemUses24HourClock() {
    WCHAR buf[8] = {};
    if (GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_ITIME, buf, ARRAYSIZE(buf)) >
        0) {
        return buf[0] == L'1';
    }
    return false;
}

static HFONT CreateUiFont(int heightPx, int weight, bool preferVariable) {
    if (preferVariable) {
        HFONT f = CreateFontW(
            heightPx, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI Variable Display");
        if (f) {
            return f;
        }
    }
    return CreateFontW(heightPx, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

static HFONT CreateClockFont(int heightPx,
                              int weight,
                              const std::wstring& family) {
    if (!family.empty()) {
        HFONT f = CreateFontW(
            heightPx, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, family.c_str());
        if (f) {
            return f;
        }
    }
    return CreateUiFont(heightPx, weight, true);
}

static HFONT CreateUiTextFont(int heightPx, int weight, bool strikeout) {
    // Crisp modern Windows 11 display typography (with clean Arabic fallback).
    static constexpr PCWSTR kFamilies[] = {
        L"Segoe UI Variable Display",
        L"Segoe UI Variable Text",
        L"Segoe UI",
    };
    for (PCWSTR fam : kFamilies) {
        HFONT f = CreateFontW(
            heightPx, 0, 0, 0, weight, FALSE, FALSE, strikeout ? TRUE : FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, fam);
        if (f) return f;
    }
    return nullptr;
}

static HFONT CreateBoldNumericFont(int heightPx, int weight = FW_BOLD) {
    // Geometric DIN-inspired tabular display font built into Windows 11.
    static constexpr PCWSTR kFamilies[] = {
        L"Bahnschrift",
        L"Segoe UI Variable Display",
        L"Segoe UI",
    };
    for (PCWSTR fam : kFamilies) {
        HFONT f = CreateFontW(
            heightPx, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS, fam);
        if (f) return f;
    }
    return nullptr;
}

static constexpr PCWSTR kInstalledFontPresets[] = {
    L"Segoe UI Variable Display",
    L"Segoe UI",
    L"Bahnschrift",
    L"Georgia",
    L"Cascadia Mono",
    L"Consolas",
    L"Trebuchet MS",
    L"Impact",
};

static HFONT CreateCustomFont(int heightPx,
                              int weight,
                              const std::wstring& family,
                              bool strikeout = false,
                              bool numericFallback = false) {
    if (!family.empty()) {
        HFONT f = CreateFontW(
            heightPx, 0, 0, 0, weight, FALSE, FALSE,
            strikeout ? TRUE : FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, family.c_str());
        if (f) return f;
    }
    if (numericFallback && !strikeout) {
        return CreateBoldNumericFont(heightPx, weight);
    }
    return CreateUiTextFont(heightPx, weight, strikeout);
}

static void BuildFontSubmenu(HMENU fontMenu,
                             const std::wstring& currentFamily,
                             UINT presetBaseCmd,
                             UINT customCmd,
                             bool includeDefaultItem,
                             UINT defaultCmd) {
    if (!fontMenu) return;
    bool matchedPreset = false;
    if (includeDefaultItem) {
        AppendMenuW(fontMenu,
                    MF_STRING | (currentFamily.empty() ? MF_CHECKED : 0),
                    defaultCmd, L"Default (Auto)");
        AppendMenuW(fontMenu, MF_SEPARATOR, 0, nullptr);
    }
    for (UINT i = 0; i < ARRAYSIZE(kInstalledFontPresets); i++) {
        bool match =
            !currentFamily.empty() &&
            _wcsicmp(currentFamily.c_str(), kInstalledFontPresets[i]) == 0;
        if (match) matchedPreset = true;
        AppendMenuW(fontMenu, MF_STRING | (match ? MF_CHECKED : 0),
                    presetBaseCmd + i, kInstalledFontPresets[i]);
    }
    if (!currentFamily.empty() && !matchedPreset) {
        AppendMenuW(fontMenu, MF_SEPARATOR, 0, nullptr);
        std::wstring curLbl = L"Current: " + currentFamily;
        AppendMenuW(fontMenu, MF_STRING | MF_CHECKED | MF_GRAYED, 0,
                    curLbl.c_str());
    }
    AppendMenuW(fontMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fontMenu, MF_STRING, customCmd,
                L"Choose any installed font...");
}

static bool PromptInstalledFont(HWND owner,
                                const std::wstring& currentFamily,
                                int currentWeight,
                                std::wstring* outFamily,
                                int* outWeight = nullptr) {
    if (!outFamily) return false;
    LOGFONTW lf = {};
    lf.lfHeight = -MulDiv(24, 96, 72);
    lf.lfWeight = std::clamp(currentWeight, 100, 900);
    const std::wstring initFam =
        currentFamily.empty() ? L"Segoe UI Variable Display" : currentFamily;
    wcsncpy_s(lf.lfFaceName, ARRAYSIZE(lf.lfFaceName), initFam.c_str(),
              _TRUNCATE);
    CHOOSEFONTW cf = {};
    cf.lStructSize = sizeof(cf);
    cf.hwndOwner = owner;
    cf.lpLogFont = &lf;
    cf.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_NOVERTFONTS;
    if (!ChooseFontW(&cf) || !lf.lfFaceName[0]) {
        return false;
    }
    *outFamily = lf.lfFaceName;
    if (outWeight) {
        *outWeight = std::clamp(static_cast<int>(lf.lfWeight), 100, 900);
    }
    return true;
}

static void DrawTrackedTextW(HDC hdc,
                             LPCWSTR text,
                             int len,
                             const RECT& rc,
                             int trackingPx,
                             UINT hAlign) {
    if (!text) return;
    if (len < 0) len = static_cast<int>(wcslen(text));
    if (len <= 0) return;
    if (trackingPx <= 0 || len == 1) {
        RECT tmp = rc;
        CallRawDrawTextW(hdc, text, len, &tmp,
                         DT_SINGLELINE | hAlign | DT_VCENTER | DT_NOPREFIX);
        return;
    }
    int totalW = 0;
    int maxH = 0;
    SIZE charSz[128] = {};
    int count = std::min(len, 128);
    for (int i = 0; i < count; i++) {
        GetTextExtentPoint32W(hdc, text + i, 1, &charSz[i]);
        totalW += charSz[i].cx + (i + 1 < count ? trackingPx : 0);
        if (charSz[i].cy > maxH) maxH = charSz[i].cy;
    }
    int x = rc.left;
    if (hAlign == DT_CENTER) {
        x = (rc.left + rc.right - totalW) / 2;
    } else if (hAlign == DT_RIGHT) {
        x = rc.right - totalW;
    }
    int y = (rc.top + rc.bottom - maxH) / 2;
    for (int i = 0; i < count; i++) {
        RECT cr = {x, y, x + charSz[i].cx + 2, y + maxH + 2};
        CallRawDrawTextW(hdc, text + i, 1, &cr,
                         DT_SINGLELINE | DT_LEFT | DT_TOP | DT_NOPREFIX |
                             DT_NOCLIP);
        x += charSz[i].cx + trackingPx;
    }
}

static int LerpInt(int a, int b, float t) {
    return a + static_cast<int>(llround((b - a) * static_cast<double>(t)));
}

static RECT LerpRect(const RECT& a, const RECT& b, float t) {
    return {LerpInt(a.left, b.left, t), LerpInt(a.top, b.top, t),
            LerpInt(a.right, b.right, t), LerpInt(a.bottom, b.bottom, t)};
}

// ---------------------------------------------------------------------------
// DesktopGroupManager
// ---------------------------------------------------------------------------

class DesktopGroupManager {
public:
    void Initialize() {
        m_storagePath = GroupPersistence::ResolveStoragePath();
        m_plusCorner = std::clamp(g_settings.plus_button_corner, 0, 3);
        m_groups.clear();
        m_clock = DesktopClockState{};
        m_clock.is24Hour = SystemUses24HourClock();
        m_clock.enabled = g_settings.show_clock;
        m_stats = SystemStatsWidgetState{};
        m_todo = TodoWidgetState{};
        m_focus = FocusWidgetState{};
        m_autoHideTaskbarOnDesktop = true;
        m_desktopTaskbarStyle = 4;  // 4 = OS26 Liquid Glass (Clear MacDock)
        m_desktopTaskbarWidthMode = 0;  // 0=Mini macOS, 1=Compact, 2=Medium, 3=Wide
        m_desktopTaskbarLiftPx = 18;
        m_dock = ClearMacDockState{};
        m_loaded = true;
        GroupPersistence::LoadFromFile(m_storagePath, &m_groups, nullptr,
                                       &m_clock, &m_stats, &m_todo, &m_focus,
                                       &m_autoHideTaskbarOnDesktop,
                                       &m_desktopTaskbarStyle,
                                       &m_desktopTaskbarWidthMode,
                                       &m_desktopTaskbarLiftPx, &m_dock);
        if (g_settings.desktop_taskbar_mode == 1) {
            m_desktopTaskbarStyle = 4;  // Overrides stale style=0 from older JSON.
        } else if (g_settings.desktop_taskbar_mode == 2) {
            m_desktopTaskbarStyle = 0;
        }
        if (!g_settings.show_clock) {
            m_clock.enabled = false;
        }
        m_statsSampler.Sample(m_statsData);
        m_pomodoro.SetPhase(PomodoroPhase::Focus, m_focus, false,
                            GetTickCount64());
        m_reconciledOnce = false;
        m_lastFingerprint = 0;
        Wh_Log(L"Groups v1.5.1: loaded %u group(s) from \"%ls\" | tbMode=%d tbStyle=%d autoHide=%d",
               static_cast<UINT>(m_groups.size()), m_storagePath.c_str(),
               g_settings.desktop_taskbar_mode, m_desktopTaskbarStyle,
               m_autoHideTaskbarOnDesktop ? 1 : 0);
    }

    void SaveNow() {
        if (!m_loaded) {
            return;
        }
        if (m_storagePath.empty()) {
            m_storagePath = GroupPersistence::ResolveStoragePath();
        }
        if (GroupPersistence::SaveToFile(m_storagePath, m_groups, m_plusCorner,
                                         &m_clock, &m_stats, &m_todo,
                                         &m_focus,
                                         &m_autoHideTaskbarOnDesktop,
                                         &m_desktopTaskbarStyle,
                                         &m_desktopTaskbarWidthMode,
                                         &m_desktopTaskbarLiftPx, &m_dock)) {
            m_dirty = false;
        }
    }

    void FlushIfDirty() {
        if (m_dirty) {
            SaveNow();
        }
    }

    std::vector<DesktopGroup>& Groups() { return m_groups; }
    const std::vector<DesktopGroup>& Groups() const { return m_groups; }

    DesktopGroup* FindById(const std::wstring& id) {
        for (auto& g : m_groups) {
            if (g.id == id) {
                return &g;
            }
        }
        return nullptr;
    }

    const DesktopGroup* FindById(const std::wstring& id) const {
        for (const auto& g : m_groups) {
            if (g.id == id) {
                return &g;
            }
        }
        return nullptr;
    }

    std::wstring FindGroupContainingItem(const std::wstring& parsingName,
                                         ULONGLONG volumeSerial,
                                         const std::wstring& fileId) const {
        for (const auto& g : m_groups) {
            for (const auto& m : g.members) {
                if (!parsingName.empty() && !m.parsingName.empty() &&
                    EqualsIgnoreCase(parsingName, m.parsingName)) {
                    return g.id;
                }
                if (!fileId.empty() && m.fileId == fileId &&
                    m.volumeSerial == volumeSerial) {
                    return g.id;
                }
            }
        }
        return {};
    }

    RECT GetPrimaryWorkAreaInClient(HWND listView) const {
        RECT workArea = {};
        if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
            workArea = {0, 0, GetSystemMetrics(SM_CXSCREEN),
                        GetSystemMetrics(SM_CYSCREEN)};
        }
        if (listView) {
            MapWindowPoints(nullptr, listView,
                            reinterpret_cast<LPPOINT>(&workArea), 2);
        }
        return workArea;
    }

    RECT GetPlusButtonRect(HWND listView, int dpi) const {
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        int sz = ScaleDpi(kPlusBtnSize96, dpi);
        int margin = ScaleDpi(kPlusBtnMargin96, dpi);
        int corner = std::clamp(g_settings.plus_button_corner, 0, 3);
        int left = 0, top = 0;
        switch (corner) {
            case 0:  // Top left
                left = wa.left + margin;
                top = wa.top + margin;
                break;
            case 2:  // Bottom left
                left = wa.left + margin;
                top = wa.bottom - margin - sz;
                break;
            case 3:  // Bottom right
                left = wa.right - margin - sz;
                top = wa.bottom - margin - sz;
                break;
            case 1:  // Top right (default)
            default:
                left = wa.right - margin - sz;
                top = wa.top + margin;
                break;
        }
        return {left, top, left + sz, top + sz};
    }

    void RecomputeEffectiveRects(HWND listView, int dpi) {
        if (!listView) {
            return;
        }
        RECT client = {};
        GetClientRect(listView, &client);
        int minW = ScaleDpi(kMinWidth96, dpi);
        int minH = ScaleDpi(kMinHeight96, dpi);
        int clientW = client.right - client.left;
        int clientH = client.bottom - client.top;

        for (auto& g : m_groups) {
            int w = std::max(g.width, minW);
            int h = std::max(g.height, minH);
            if (clientW > 0 && w > clientW) {
                w = clientW;
            }
            if (clientH > 0 && h > clientH) {
                h = clientH;
            }
            int x = g.x;
            int y = g.y;
            if (clientW > 0) {
                x = std::clamp(x, static_cast<int>(client.left),
                               static_cast<int>(client.right) - w);
            }
            if (clientH > 0) {
                y = std::clamp(y, static_cast<int>(client.top),
                               static_cast<int>(client.bottom) - h);
            }
            g.effectiveRect = {x, y, x + w, y + h};
        }
    }

    std::wstring GenerateDefaultGroupName() const {
        for (int n = 1; n <= 999; n++) {
            std::wstring candidate = L"Group " + std::to_wstring(n);
            bool used = false;
            for (const auto& g : m_groups) {
                if (EqualsIgnoreCase(g.name, candidate)) {
                    used = true;
                    break;
                }
            }
            if (!used) {
                return candidate;
            }
        }
        return L"New Group";
    }

    DesktopGroup* CreateGroup(HWND listView, int dpi) {
        if (m_groups.size() >= kMaxGroups) {
            return nullptr;
        }

        DesktopGroup g;
        g.id = GenerateGroupId();
        g.name = GenerateDefaultGroupName();
        g.bgColor = g_settings.group_bg_color;
        g.opacity =
            static_cast<BYTE>(std::clamp(g_settings.group_opacity, 10, 255));
        g.borderColor =
            IsLightColor(g.bgColor) ? RGB(0, 0, 0) : RGB(255, 255, 255);
        g.borderOpacity = IsLightColor(g.bgColor) ? 38 : 48;
        g.cornerRadius = std::clamp(g_settings.group_corner_radius,
                                    kMinCornerRadius, kMaxCornerRadius);
        g.width = ScaleDpi(kDefaultWidth96, dpi);
        g.height = ScaleDpi(kDefaultHeight96, dpi);

        // Pick a smart cascade position inside the primary monitor work area.
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        int margin = ScaleDpi(24, dpi);
        int topPad = ScaleDpi(72, dpi);
        int step = ScaleDpi(32, dpi);
        int baseX = wa.right - g.width - margin;
        int baseY = wa.top + topPad;
        if (baseX < wa.left + margin) {
            baseX = wa.left + margin;
        }

        int slot = static_cast<int>(m_groups.size());
        int candX = baseX - (slot % 5) * step;
        int candY = baseY + (slot % 6) * step;
        if (candX < wa.left + margin) {
            candX = wa.left + margin;
        }
        if (candY + g.height > wa.bottom - margin) {
            candY = std::max(static_cast<int>(wa.top + margin),
                             static_cast<int>(wa.bottom - margin - g.height));
        }

        g.x = candX;
        g.y = candY;
        g.effectiveRect = {g.x, g.y, g.x + g.width, g.y + g.height};

        m_groups.push_back(std::move(g));
        RecomputeEffectiveRects(listView, dpi);
        SaveNow();
        return &m_groups.back();
    }

    bool DeleteGroup(const std::wstring& id) {
        std::vector<std::wstring> one = {id};
        return DeleteGroups(one) > 0;
    }

    size_t DeleteGroups(const std::vector<std::wstring>& ids) {
        std::unordered_set<std::wstring> idSet(ids.begin(), ids.end());
        size_t removed = 0;
        DWORD now = GetTickCount();
        for (auto it = m_groups.begin(); it != m_groups.end();) {
            if (idSet.count(it->id)) {
                if (AnimationsEnabled()) {
                    DyingGroupVisual dv;
                    dv.snapshot = *it;
                    dv.startTick = now;
                    dv.durationMs = kAnimDeleteMs;
                    m_dyingVisuals.push_back(std::move(dv));
                }
                if (m_hoveredGroupId == it->id) {
                    m_hoveredGroupId.clear();
                    m_hoveredPart = GroupHitPart::None;
                }
                if (m_dropHighlightGroupId == it->id) {
                    m_dropHighlightGroupId.clear();
                }
                m_selectedGroupIds.erase(it->id);
                m_hoverAnims.erase(it->id);
                m_spawnAlpha.erase(it->id);
                it = m_groups.erase(it);
                removed++;
            } else {
                ++it;
            }
        }
        if (removed > 0) {
            SaveNow();
        }
        return removed;
    }

    // ---- Multi-group selection ----

    bool IsGroupSelected(const std::wstring& id) const {
        return m_selectedGroupIds.count(id) != 0;
    }

    size_t SelectedCount() const { return m_selectedGroupIds.size(); }

    void ClearSelection() { m_selectedGroupIds.clear(); }

    void SelectSingleGroup(const std::wstring& id) {
        m_selectedGroupIds.clear();
        if (!id.empty() && FindById(id)) {
            m_selectedGroupIds.insert(id);
        }
    }

    void ToggleGroupSelection(const std::wstring& id) {
        if (id.empty() || !FindById(id)) {
            return;
        }
        if (m_selectedGroupIds.count(id)) {
            m_selectedGroupIds.erase(id);
        } else {
            m_selectedGroupIds.insert(id);
        }
    }

    std::vector<std::wstring> SelectedGroupIdsInOrder() const {
        std::vector<std::wstring> out;
        for (const auto& g : m_groups) {
            if (m_selectedGroupIds.count(g.id)) {
                out.push_back(g.id);
            }
        }
        return out;
    }

    bool GetGroupsUnionRect(const std::vector<std::wstring>& ids,
                            RECT* outRect) const {
        if (!outRect) {
            return false;
        }
        std::unordered_set<std::wstring> set(ids.begin(), ids.end());
        bool any = false;
        RECT u = {};
        for (const auto& g : m_groups) {
            if (!set.count(g.id)) {
                continue;
            }
            if (!any) {
                u = g.effectiveRect;
                any = true;
            } else {
                UnionRect(&u, &u, &g.effectiveRect);
            }
        }
        if (any) {
            *outRect = u;
        }
        return any;
    }

    bool RenameGroup(const std::wstring& id, const std::wstring& rawName) {
        DesktopGroup* g = FindById(id);
        if (!g) {
            return false;
        }
        std::wstring clean = TrimWhitespace(rawName);
        if (clean.size() > 80) {
            clean.resize(80);
        }
        if (g->name != clean) {
            g->name = std::move(clean);
            SaveNow();
        }
        return true;
    }

    bool BringToFront(const std::wstring& id) {
        if (m_groups.size() < 2 || m_groups.back().id == id) {
            return false;
        }
        for (auto it = m_groups.begin(); it != m_groups.end(); ++it) {
            if (it->id == id) {
                DesktopGroup copy = std::move(*it);
                m_groups.erase(it);
                m_groups.push_back(std::move(copy));
                m_dirty = true;
                return true;
            }
        }
        return false;
    }

    const DesktopGroup* HitTestTopGroup(POINT pt,
                                        int dpi,
                                        HWND listView,
                                        GroupHitPart* outPart) const {
        for (auto it = m_groups.rbegin(); it != m_groups.rend(); ++it) {
            GroupHitPart part = it->HitTest(pt, dpi, listView);
            if (part != GroupHitPart::None) {
                if (outPart) {
                    *outPart = part;
                }
                return &(*it);
            }
        }
        if (outPart) {
            *outPart = GroupHitPart::None;
        }
        return nullptr;
    }

    const DesktopGroup* FindTopGroupContainingPoint(POINT clientPt) const {
        for (auto it = m_groups.rbegin(); it != m_groups.rend(); ++it) {
            if (PtInRect(&it->effectiveRect, clientPt)) {
                return &(*it);
            }
        }
        return nullptr;
    }

    bool RemoveItemFromAllGroups(const std::wstring& parsingName,
                                 ULONGLONG volumeSerial,
                                 const std::wstring& fileId,
                                 const std::wstring& exceptGroupId = {}) {
        bool removed = false;
        for (auto& g : m_groups) {
            if (!exceptGroupId.empty() && g.id == exceptGroupId) {
                continue;
            }
            for (auto it = g.members.begin(); it != g.members.end();) {
                bool match = (!parsingName.empty() && !it->parsingName.empty() &&
                              EqualsIgnoreCase(parsingName, it->parsingName)) ||
                             (!fileId.empty() && it->fileId == fileId &&
                              it->volumeSerial == volumeSerial);
                if (match) {
                    it = g.members.erase(it);
                    removed = true;
                } else {
                    ++it;
                }
            }
        }
        if (removed) {
            m_dirty = true;
        }
        return removed;
    }

    bool AssignItemToGroup(const ResolvedDesktopItem& item,
                           const std::wstring& targetGroupId,
                           POINT origin) {
        DesktopGroup* target = FindById(targetGroupId);
        if (!target) {
            return false;
        }

        RemoveItemFromAllGroups(item.parsingName, item.volumeSerial,
                                item.fileId, targetGroupId);

        int relX = item.viewPos.x - (target->effectiveRect.left + origin.x);
        int relY = item.viewPos.y - (target->effectiveRect.top + origin.y);

        for (auto& m : target->members) {
            bool match = (!item.parsingName.empty() && !m.parsingName.empty() &&
                          EqualsIgnoreCase(item.parsingName, m.parsingName)) ||
                         (!item.fileId.empty() && m.fileId == item.fileId &&
                          m.volumeSerial == item.volumeSerial);
            if (match) {
                m.parsingName = item.parsingName;
                m.displayName = item.displayName;
                m.volumeSerial = item.volumeSerial;
                m.fileId = item.fileId;
                m.relX = relX;
                m.relY = relY;
                m.missingSinceUnix = 0;
                m.cachedLvIndex = item.lvIndex;
                m.lastKnownViewPos = item.viewPos;
                m.resolved = (item.lvIndex >= 0);
                m_dirty = true;
                return true;
            }
        }

        DesktopGroupMember m;
        m.parsingName = item.parsingName;
        m.displayName = item.displayName;
        m.volumeSerial = item.volumeSerial;
        m.fileId = item.fileId;
        m.relX = relX;
        m.relY = relY;
        m.missingSinceUnix = 0;
        m.cachedLvIndex = item.lvIndex;
        m.lastKnownViewPos = item.viewPos;
        m.resolved = (item.lvIndex >= 0);
        target->members.push_back(std::move(m));
        m_dirty = true;
        return true;
    }

    bool SetGroupLocked(const std::wstring& id, bool locked) {
        DesktopGroup* g = FindById(id);
        if (!g) {
            return false;
        }
        if (g->locked != locked) {
            g->locked = locked;
            SaveNow();
        }
        return true;
    }

    // Re-applies canonical (relX, relY) offsets for every resolved member so
    // Explorer Snap-to-Grid, refresh, or restart never distorts a group's
    // internal layout.
    void EnforceGroupLayouts(HWND listView,
                             const std::wstring& onlyGroupId = {}) {
        if (!listView || !IsWindow(listView) ||
            IsListViewAutoArrange(listView)) {
            return;
        }
        int lvCount = ListView_GetItemCount(listView);
        if (lvCount <= 0) {
            return;
        }
        POINT origin = GetListViewOriginSafe(listView);
        bool anyMoved = false;

        for (auto& g : m_groups) {
            if (!onlyGroupId.empty() && g.id != onlyGroupId) {
                continue;
            }
            for (auto& m : g.members) {
                if (!m.resolved || m.cachedLvIndex < 0 ||
                    m.cachedLvIndex >= lvCount) {
                    continue;
                }
                POINT expected = {g.effectiveRect.left + origin.x + m.relX,
                                  g.effectiveRect.top + origin.y + m.relY};
                POINT cur = {};
                ListView_GetItemPosition(listView, m.cachedLvIndex, &cur);
                if (abs(cur.x - expected.x) > 1 ||
                    abs(cur.y - expected.y) > 1) {
                    ListView_SetItemPosition32(listView, m.cachedLvIndex,
                                               expected.x, expected.y);
                    m.lastKnownViewPos = expected;
                    anyMoved = true;
                }
            }
        }
        if (anyMoved) {
            InvalidateDesktopRect(listView, nullptr);
        }
    }

    // Reconciles all group members with current live desktop items.
    // Returns true if the set of resolved items or metadata changed.
    bool ReconcileMembers(HWND listView,
                          std::vector<ResolvedDesktopItem>* outResolved = nullptr) {
        if (!listView) {
            return false;
        }
        std::vector<ResolvedDesktopItem> items;
        bool usedExact = false;
        if (!DesktopItemResolver::EnumerateDesktopItems(listView, &items,
                                                        &usedExact)) {
            return false;
        }

        // Wait until desktop actually populated before marking items missing.
        int lvCount = ListView_GetItemCount(listView);
        bool desktopPopulated = (lvCount > 0 && !items.empty());
        LONGLONG nowUnix = CurrentUnixSeconds();
        bool persistedChanged = false;

        // Mark all resolved only if exact enumeration succeeded; otherwise
        // preserve existing valid indices only when their label still matches.
        std::vector<bool> itemClaimed(items.size(), false);
        for (auto& g : m_groups) {
            for (auto& m : g.members) {
                if (usedExact) {
                    m.resolved = false;
                    m.cachedLvIndex = -1;
                } else if (m.cachedLvIndex < 0 || m.cachedLvIndex >= lvCount ||
                           (!m.displayName.empty() &&
                            !EqualsIgnoreCase(
                                m.displayName,
                                DesktopItemResolver::GetListViewItemTextSafe(
                                    listView, m.cachedLvIndex)))) {
                    m.resolved = false;
                    m.cachedLvIndex = -1;
                }
            }
        }

        // Pass 1: exact parsingName match (case-insensitive).
        for (auto& g : m_groups) {
            for (auto& m : g.members) {
                if (m.parsingName.empty()) {
                    continue;
                }
                for (size_t i = 0; i < items.size(); i++) {
                    if (itemClaimed[i]) {
                        continue;
                    }
                    if (!items[i].parsingName.empty() &&
                        EqualsIgnoreCase(m.parsingName, items[i].parsingName)) {
                        itemClaimed[i] = true;
                        if (m.displayName != items[i].displayName ||
                            (!items[i].fileId.empty() &&
                             (m.fileId != items[i].fileId ||
                              m.volumeSerial != items[i].volumeSerial)) ||
                            m.missingSinceUnix != 0) {
                            persistedChanged = true;
                        }
                        m.displayName = items[i].displayName;
                        if (!items[i].fileId.empty()) {
                            m.volumeSerial = items[i].volumeSerial;
                            m.fileId = items[i].fileId;
                        }
                        m.cachedLvIndex = items[i].lvIndex;
                        m.lastKnownViewPos = items[i].viewPos;
                        m.resolved = (items[i].lvIndex >= 0);
                        m.missingSinceUnix = 0;
                        break;
                    }
                }
            }
        }

        // Pass 2: renamed file/shortcut matched by NTFS/ReFS volumeSerial + fileId.
        for (auto& g : m_groups) {
            for (auto& m : g.members) {
                if (m.resolved || m.fileId.empty()) {
                    continue;
                }
                for (size_t i = 0; i < items.size(); i++) {
                    if (itemClaimed[i] || items[i].fileId.empty()) {
                        continue;
                    }
                    if (m.volumeSerial == items[i].volumeSerial &&
                        m.fileId == items[i].fileId) {
                        itemClaimed[i] = true;
                        Wh_Log(L"Groups: tracked renamed item \"%ls\" -> \"%ls\"",
                               m.parsingName.c_str(),
                               items[i].parsingName.c_str());
                        m.parsingName = items[i].parsingName;
                        m.displayName = items[i].displayName;
                        m.cachedLvIndex = items[i].lvIndex;
                        m.lastKnownViewPos = items[i].viewPos;
                        m.resolved = (items[i].lvIndex >= 0);
                        m.missingSinceUnix = 0;
                        persistedChanged = true;
                        break;
                    }
                }
            }
        }

        // Pass 3: displayName fallback strictly when fileId wasn't stored and
        // match is unambiguous among remaining unclaimed items.
        for (auto& g : m_groups) {
            for (auto& m : g.members) {
                if (m.resolved || !m.fileId.empty() || m.displayName.empty()) {
                    continue;
                }
                int matchIdx = -1;
                int matches = 0;
                for (size_t i = 0; i < items.size(); i++) {
                    if (itemClaimed[i]) {
                        continue;
                    }
                    if (EqualsIgnoreCase(m.displayName, items[i].displayName)) {
                        matchIdx = static_cast<int>(i);
                        matches++;
                    }
                }
                if (matches == 1 && matchIdx >= 0) {
                    itemClaimed[matchIdx] = true;
                    if (!items[matchIdx].parsingName.empty() &&
                        !EqualsIgnoreCase(m.parsingName,
                                          items[matchIdx].parsingName)) {
                        m.parsingName = items[matchIdx].parsingName;
                        persistedChanged = true;
                    }
                    if (!items[matchIdx].fileId.empty()) {
                        m.volumeSerial = items[matchIdx].volumeSerial;
                        m.fileId = items[matchIdx].fileId;
                        persistedChanged = true;
                    }
                    m.cachedLvIndex = items[matchIdx].lvIndex;
                    m.lastKnownViewPos = items[matchIdx].viewPos;
                    m.resolved = (items[matchIdx].lvIndex >= 0);
                    m.missingSinceUnix = 0;
                }
            }
        }

        // Handle removed items gracefully: retain metadata temporarily so
        // refresh/Restore from Recycle Bin recovers membership, and prune only
        // after extended absence when exact IFolderView enumeration succeeded.
        if (desktopPopulated && usedExact) {
            for (auto& g : m_groups) {
                for (auto it = g.members.begin(); it != g.members.end();) {
                    if (!it->resolved) {
                        if (it->missingSinceUnix == 0) {
                            it->missingSinceUnix = nowUnix;
                            persistedChanged = true;
                        } else if (nowUnix - it->missingSinceUnix >
                                   kMissingPruneSeconds) {
                            it = g.members.erase(it);
                            persistedChanged = true;
                            continue;
                        }
                    }
                    ++it;
                }
            }
        }

        m_reconciledOnce = true;
        m_lastFingerprint = ComputeDesktopFingerprint(listView);
        if (persistedChanged) {
            SaveNow();
        }
        if (outResolved) {
            *outResolved = std::move(items);
        }
        return persistedChanged;
    }

    unsigned long long ComputeDesktopFingerprint(HWND listView) const {
        unsigned long long hash = 1469598103934665603ULL;
        auto mix = [&hash](unsigned long long v) {
            hash ^= v;
            hash *= 1099511628211ULL;
        };
        int count = ListView_GetItemCount(listView);
        mix(static_cast<unsigned long long>(count));
        for (int i = 0; i < count; i++) {
            WCHAR text[MAX_PATH] = {};
            LVITEMW item = {};
            item.pszText = text;
            item.cchTextMax = ARRAYSIZE(text);
            SendMessageW(listView, LVM_GETITEMTEXTW, i,
                         reinterpret_cast<LPARAM>(&item));
            for (const WCHAR* c = text; *c; c++) {
                mix(static_cast<unsigned long long>(*c));
            }
            mix(0xFFFE);
        }
        return hash;
    }

    bool NeedsReconcile(HWND listView) const {
        if (!m_reconciledOnce) {
            return true;
        }
        return ComputeDesktopFingerprint(listView) != m_lastFingerprint;
    }

    void SetGroupAutoLayout(const std::wstring& id, bool autoLayout) {
        if (DesktopGroup* g = FindById(id)) {
            if (g->autoLayout != autoLayout) {
                g->autoLayout = autoLayout;
                SaveNow();
            }
        }
    }

    // Standard uniform grid metrics shared identically across ALL groups.
    GroupGridMetrics ComputeGroupGridMetrics(HWND listView,
                                             int groupWidth,
                                             int dpi,
                                             int resolvedCount,
                                             bool hasHeaderName = true) const {
        GroupGridMetrics m;
        int iconW = ScaleDpi(48, dpi);
        int iconH = ScaleDpi(48, dpi);
        if (listView && IsWindow(listView)) {
            HIMAGELIST himl = ListView_GetImageList(listView, LVSIL_NORMAL);
            if (himl) {
                int iw = 0, ih = 0;
                if (ImageList_GetIconSize(himl, &iw, &ih) && iw > 0 && ih > 0) {
                    iconW = iw;
                    iconH = ih;
                }
            }
        }

        m.cellW = std::max(ScaleDpi(72, dpi), iconW + ScaleDpi(26, dpi));
        m.cellH = std::max(ScaleDpi(72, dpi), iconH + ScaleDpi(26, dpi));
        m.padX = ScaleDpi(16, dpi);
        m.padTop = hasHeaderName ? ScaleDpi(kHeaderHeight96 + 10, dpi)
                                 : ScaleDpi(16, dpi);
        m.padBottom = ScaleDpi(16, dpi);

        int availW = std::max(m.cellW, groupWidth - m.padX * 2);
        m.cols = std::max(1, availW / m.cellW);
        m.rows = std::max(1, resolvedCount > 0
                                 ? (resolvedCount + m.cols - 1) / m.cols
                                 : 1);

        int gridW = m.cols * m.cellW;
        int slackX = std::max(0, (groupWidth - m.padX * 2 - gridW) / 2);
        m.gridStartX = m.padX + slackX;

        // Calibrate icon center relative to ListView item viewPos using any
        // live item (handles Windows label-padding offsets consistently).
        m.anchorOffX = iconW / 2;
        m.anchorOffY = 0;
        if (listView && IsWindow(listView) &&
            ListView_GetItemCount(listView) > 0) {
            POINT origin = GetListViewOriginSafe(listView);
            POINT vpos = {};
            RECT irc = {};
            if (ListView_GetItemPosition(listView, 0, &vpos) &&
                ListView_GetItemRect(listView, 0, &irc, LVIR_ICON)) {
                m.anchorOffX =
                    ((irc.left + irc.right) / 2) - (vpos.x - origin.x);
                m.anchorOffY = irc.top - (vpos.y - origin.y);
            }
        }
        return m;
    }

    // Computes canonical centered uniform-grid (relX, relY) for every resolved
    // member and either moves immediately or queues smooth IconPosAnim glides.
    bool ReflowGroupMembers(HWND listView,
                            const std::wstring& groupId,
                            int dpi,
                            bool animate,
                            std::vector<IconPosAnim>* outAnims,
                            bool allowHeightExpand = false,
                            bool* outHeightChanged = nullptr) {
        if (outHeightChanged) {
            *outHeightChanged = false;
        }
        DesktopGroup* g = FindById(groupId);
        if (!g || !listView || !IsWindow(listView) ||
            IsListViewAutoArrange(listView)) {
            return false;
        }
        int lvCount = ListView_GetItemCount(listView);
        int resolvedCount = 0;
        for (const auto& m : g->members) {
            if (m.resolved && m.cachedLvIndex >= 0 &&
                m.cachedLvIndex < lvCount) {
                resolvedCount++;
            }
        }
        if (resolvedCount == 0) {
            return false;
        }

        int groupW = g->effectiveRect.right - g->effectiveRect.left;
        GroupGridMetrics gm = ComputeGroupGridMetrics(
            listView, groupW, dpi, resolvedCount, !g->name.empty());

        if (allowHeightExpand) {
            int neededH = gm.padTop + gm.rows * gm.cellH + gm.padBottom;
            if (neededH > g->height) {
                RECT client = {};
                GetClientRect(listView, &client);
                int maxH = client.bottom - g->effectiveRect.top;
                int newH = (maxH > 0) ? std::min(neededH, maxH) : neededH;
                if (newH > g->height) {
                    g->height = newH;
                    g->effectiveRect.bottom = g->effectiveRect.top + newH;
                    if (outHeightChanged) {
                        *outHeightChanged = true;
                    }
                }
            }
        }

        POINT origin = GetListViewOriginSafe(listView);
        DWORD now = GetTickCount();
        bool anyChanged = false;
        int idx = 0;

        for (auto& m : g->members) {
            if (!m.resolved || m.cachedLvIndex < 0 ||
                m.cachedLvIndex >= lvCount) {
                continue;
            }
            int col = idx % gm.cols;
            int row = idx / gm.cols;
            int cellCenterX = gm.gridStartX + col * gm.cellW + gm.cellW / 2;
            int cellTopY = gm.padTop + row * gm.cellH;
            int relX = cellCenterX - gm.anchorOffX;
            int relY = cellTopY - gm.anchorOffY;

            if (m.relX != relX || m.relY != relY) {
                m.relX = relX;
                m.relY = relY;
                anyChanged = true;
            }

            POINT targetPos = {g->effectiveRect.left + origin.x + relX,
                               g->effectiveRect.top + origin.y + relY};
            POINT curPos = {};
            ListView_GetItemPosition(listView, m.cachedLvIndex, &curPos);

            if (abs(curPos.x - targetPos.x) > 1 ||
                abs(curPos.y - targetPos.y) > 1) {
                if (animate && AnimationsEnabled() && outAnims) {
                    IconPosAnim anim;
                    anim.lvIndex = m.cachedLvIndex;
                    anim.from = curPos;
                    anim.to = targetPos;
                    anim.startTick = now;
                    anim.durationMs = kAnimReflowMs;
                    anim.groupId = g->id;
                    outAnims->push_back(std::move(anim));
                } else {
                    ListView_SetItemPosition32(listView, m.cachedLvIndex,
                                               targetPos.x, targetPos.y);
                }
                m.lastKnownViewPos = targetPos;
                anyChanged = true;
            }
            idx++;
        }

        if (anyChanged) {
            m_dirty = true;
        }
        return anyChanged;
    }

    // Moves/inserts a dropped member at the grid slot matching iconCenter so
    // users can smoothly reorder icons inside an auto-layout group.
    bool AssignItemToGroupAtPoint(HWND listView,
                                  const ResolvedDesktopItem& item,
                                  const std::wstring& targetGroupId,
                                  POINT iconCenter,
                                  POINT origin,
                                  int dpi,
                                  std::vector<IconPosAnim>* outAnims) {
        DesktopGroup* target = FindById(targetGroupId);
        if (!target) {
            return false;
        }
        if (!target->autoLayout) {
            return AssignItemToGroup(item, targetGroupId, origin);
        }

        RemoveItemFromAllGroups(item.parsingName, item.volumeSerial,
                                item.fileId, targetGroupId);

        // Find existing member entry (if reordering within same group).
        int existingIdx = -1;
        for (size_t i = 0; i < target->members.size(); i++) {
            const auto& m = target->members[i];
            if ((!item.parsingName.empty() && !m.parsingName.empty() &&
                 EqualsIgnoreCase(item.parsingName, m.parsingName)) ||
                (!item.fileId.empty() && m.fileId == item.fileId &&
                 m.volumeSerial == item.volumeSerial)) {
                existingIdx = static_cast<int>(i);
                break;
            }
        }

        DesktopGroupMember entry;
        entry.parsingName = item.parsingName;
        entry.displayName = item.displayName;
        entry.volumeSerial = item.volumeSerial;
        entry.fileId = item.fileId;
        entry.missingSinceUnix = 0;
        entry.cachedLvIndex = item.lvIndex;
        entry.lastKnownViewPos = item.viewPos;
        entry.resolved = (item.lvIndex >= 0);

        if (existingIdx >= 0) {
            target->members.erase(target->members.begin() + existingIdx);
        }

        int groupW = target->effectiveRect.right - target->effectiveRect.left;
        int resolvedCount = target->ResolvedMemberCount() + 1;
        GroupGridMetrics gm = ComputeGroupGridMetrics(
            listView, groupW, dpi, resolvedCount, !target->name.empty());
        int localX = iconCenter.x - target->effectiveRect.left - gm.gridStartX;
        int localY = iconCenter.y - target->effectiveRect.top - gm.padTop;
        int col = std::clamp(localX / gm.cellW, 0, gm.cols - 1);
        int row = std::max(0, localY / gm.cellH);
        size_t slot = static_cast<size_t>(row * gm.cols + col);

        // Map visual slot to vector index among resolved members.
        size_t insertPos = target->members.size();
        size_t seenResolved = 0;
        for (size_t i = 0; i < target->members.size(); i++) {
            if (target->members[i].resolved &&
                target->members[i].cachedLvIndex >= 0) {
                if (seenResolved == slot) {
                    insertPos = i;
                    break;
                }
                seenResolved++;
            }
        }
        target->members.insert(target->members.begin() + insertPos,
                               std::move(entry));
        ReflowGroupMembers(listView, targetGroupId, dpi, true, outAnims, true);
        m_dirty = true;
        return true;
    }

    void SortGroupMembersByName(HWND listView,
                                const std::wstring& groupId,
                                int dpi,
                                std::vector<IconPosAnim>* outAnims) {
        DesktopGroup* g = FindById(groupId);
        if (!g || g->locked) {
            return;
        }
        std::sort(g->members.begin(), g->members.end(),
                  [](const DesktopGroupMember& a, const DesktopGroupMember& b) {
                      return _wcsicmp(a.displayName.c_str(),
                                      b.displayName.c_str()) < 0;
                  });
        ReflowGroupMembers(listView, groupId, dpi, true, outAnims, true);
        SaveNow();
    }

    void OrganizeGroupIcons(HWND listView,
                            const std::wstring& groupId,
                            int dpi,
                            std::vector<IconPosAnim>* outAnims = nullptr) {
        DesktopGroup* g = FindById(groupId);
        if (!g || !listView || IsListViewAutoArrange(listView)) {
            return;
        }
        if (NeedsReconcile(listView)) {
            ReconcileMembers(listView);
        }
        ReflowGroupMembers(listView, groupId, dpi, outAnims != nullptr,
                           outAnims, true);
        SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    }

    void AlignOrCenterGroups(HWND listView,
                             const std::vector<std::wstring>& ids,
                             GroupAlignMode mode,
                             int dpi,
                             std::vector<GroupRectAnim>* outGroupAnims,
                             std::vector<IconPosAnim>* outIconAnims) {
        if (ids.empty() || !listView) {
            return;
        }
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT client = {};
        GetClientRect(listView, &client);
        RECT u = {};
        if (!GetGroupsUnionRect(ids, &u)) {
            return;
        }
        POINT origin = GetListViewOriginSafe(listView);
        DWORD now = GetTickCount();
        bool animate = AnimationsEnabled() && outGroupAnims != nullptr;

        auto queueMoveTo = [&](DesktopGroup* g, RECT target) {
            int w = target.right - target.left;
            int h = target.bottom - target.top;
            if (client.right > client.left) {
                target.left = std::clamp(
                    static_cast<int>(target.left),
                    static_cast<int>(client.left),
                    std::max(static_cast<int>(client.left),
                             static_cast<int>(client.right) - w));
                target.right = target.left + w;
            }
            if (client.bottom > client.top) {
                target.top = std::clamp(
                    static_cast<int>(target.top),
                    static_cast<int>(client.top),
                    std::max(static_cast<int>(client.top),
                             static_cast<int>(client.bottom) - h));
                target.bottom = target.top + h;
            }
            RECT fromRect = g->effectiveRect;
            g->x = target.left;
            g->y = target.top;
            g->width = w;
            g->height = h;
            g->effectiveRect = target;

            if (EqualRect(&fromRect, &target)) {
                return;
            }
            if (animate) {
                GroupRectAnim ga;
                ga.groupId = g->id;
                ga.from = fromRect;
                ga.to = target;
                ga.startTick = now;
                ga.durationMs = kAnimMoveMs;
                outGroupAnims->push_back(std::move(ga));
            }
            if (!IsListViewAutoArrange(listView)) {
                int lvCount = ListView_GetItemCount(listView);
                for (auto& m : g->members) {
                    if (!m.resolved || m.cachedLvIndex < 0 ||
                        m.cachedLvIndex >= lvCount) {
                        continue;
                    }
                    POINT curPos = {};
                    ListView_GetItemPosition(listView, m.cachedLvIndex, &curPos);
                    POINT newPos = {target.left + origin.x + m.relX,
                                    target.top + origin.y + m.relY};
                    if (animate && outIconAnims) {
                        IconPosAnim ia;
                        ia.lvIndex = m.cachedLvIndex;
                        ia.from = curPos;
                        ia.to = newPos;
                        ia.startTick = now;
                        ia.durationMs = kAnimMoveMs;
                        ia.groupId = g->id;
                        outIconAnims->push_back(std::move(ia));
                    } else {
                        ListView_SetItemPosition32(listView, m.cachedLvIndex,
                                                   newPos.x, newPos.y);
                    }
                    m.lastKnownViewPos = newPos;
                }
            }
        };

        int waCx = (wa.left + wa.right) / 2;
        int waCy = (wa.top + wa.bottom) / 2;
        int uCx = (u.left + u.right) / 2;
        int uCy = (u.top + u.bottom) / 2;

        if (mode == GroupAlignMode::CenterH ||
            mode == GroupAlignMode::CenterV ||
            mode == GroupAlignMode::CenterBoth) {
            int dx = (mode == GroupAlignMode::CenterH ||
                      mode == GroupAlignMode::CenterBoth)
                         ? (waCx - uCx)
                         : 0;
            int dy = (mode == GroupAlignMode::CenterV ||
                      mode == GroupAlignMode::CenterBoth)
                         ? (waCy - uCy)
                         : 0;
            for (const auto& id : ids) {
                if (DesktopGroup* g = FindById(id)) {
                    RECT t = g->effectiveRect;
                    OffsetRect(&t, dx, dy);
                    queueMoveTo(g, t);
                }
            }
        } else if (mode == GroupAlignMode::AlignLeft ||
                   mode == GroupAlignMode::AlignRight ||
                   mode == GroupAlignMode::AlignTop ||
                   mode == GroupAlignMode::AlignBottom) {
            for (const auto& id : ids) {
                if (DesktopGroup* g = FindById(id)) {
                    RECT t = g->effectiveRect;
                    int w = t.right - t.left;
                    int h = t.bottom - t.top;
                    if (mode == GroupAlignMode::AlignLeft) {
                        t.left = u.left;
                        t.right = t.left + w;
                    } else if (mode == GroupAlignMode::AlignRight) {
                        t.right = u.right;
                        t.left = t.right - w;
                    } else if (mode == GroupAlignMode::AlignTop) {
                        t.top = u.top;
                        t.bottom = t.top + h;
                    } else if (mode == GroupAlignMode::AlignBottom) {
                        t.bottom = u.bottom;
                        t.top = t.bottom - h;
                    }
                    queueMoveTo(g, t);
                }
            }
        } else if (mode == GroupAlignMode::DistributeH && ids.size() >= 3) {
            std::vector<DesktopGroup*> list;
            int totalW = 0;
            for (const auto& id : ids) {
                if (DesktopGroup* g = FindById(id)) {
                    list.push_back(g);
                    totalW += (g->effectiveRect.right - g->effectiveRect.left);
                }
            }
            std::sort(list.begin(), list.end(),
                      [](const DesktopGroup* a, const DesktopGroup* b) {
                          return a->effectiveRect.left < b->effectiveRect.left;
                      });
            int span = u.right - u.left;
            int gap = (list.size() > 1)
                          ? (span - totalW) / static_cast<int>(list.size() - 1)
                          : 0;
            if (gap < ScaleDpi(8, dpi)) {
                gap = ScaleDpi(kSnapGap96, dpi);
            }
            int curX = list.front()->effectiveRect.left;
            for (DesktopGroup* g : list) {
                int w = g->effectiveRect.right - g->effectiveRect.left;
                RECT t = {curX, g->effectiveRect.top, curX + w,
                          g->effectiveRect.bottom};
                queueMoveTo(g, t);
                curX += w + gap;
            }
        } else if (mode == GroupAlignMode::DistributeV && ids.size() >= 3) {
            std::vector<DesktopGroup*> list;
            int totalH = 0;
            for (const auto& id : ids) {
                if (DesktopGroup* g = FindById(id)) {
                    list.push_back(g);
                    totalH += (g->effectiveRect.bottom - g->effectiveRect.top);
                }
            }
            std::sort(list.begin(), list.end(),
                      [](const DesktopGroup* a, const DesktopGroup* b) {
                          return a->effectiveRect.top < b->effectiveRect.top;
                      });
            int span = u.bottom - u.top;
            int gap = (list.size() > 1)
                          ? (span - totalH) / static_cast<int>(list.size() - 1)
                          : 0;
            if (gap < ScaleDpi(8, dpi)) {
                gap = ScaleDpi(kSnapGap96, dpi);
            }
            int curY = list.front()->effectiveRect.top;
            for (DesktopGroup* g : list) {
                int h = g->effectiveRect.bottom - g->effectiveRect.top;
                RECT t = {g->effectiveRect.left, curY, g->effectiveRect.right,
                          curY + h};
                queueMoveTo(g, t);
                curY += h + gap;
            }
        } else if (mode == GroupAlignMode::MatchSize && ids.size() >= 2) {
            int maxW = 0, maxH = 0;
            for (const auto& id : ids) {
                if (const DesktopGroup* g = FindById(id)) {
                    maxW = std::max(
                        maxW,
                        static_cast<int>(g->effectiveRect.right -
                                         g->effectiveRect.left));
                    maxH = std::max(
                        maxH,
                        static_cast<int>(g->effectiveRect.bottom -
                                         g->effectiveRect.top));
                }
            }
            for (const auto& id : ids) {
                if (DesktopGroup* g = FindById(id)) {
                    if (g->locked) {
                        continue;
                    }
                    RECT t = {g->effectiveRect.left, g->effectiveRect.top,
                              g->effectiveRect.left + maxW,
                              g->effectiveRect.top + maxH};
                    queueMoveTo(g, t);
                    if (g->autoLayout) {
                        ReflowGroupMembers(listView, g->id, dpi, animate,
                                           outIconAnims, true);
                    }
                }
            }
        }

        SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    }

    void AutoFitGroup(HWND listView, const std::wstring& groupId, int dpi) {
        DesktopGroup* g = FindById(groupId);
        if (!g || !listView) {
            return;
        }
        ReconcileMembers(listView);

        RECT unionRect = {};
        bool any = false;
        for (const auto& m : g->members) {
            if (!m.resolved || m.cachedLvIndex < 0) {
                continue;
            }
            RECT rc = {};
            if (!ListView_GetItemRect(listView, m.cachedLvIndex, &rc,
                                      LVIR_ICON)) {
                continue;
            }
            if (!any) {
                unionRect = rc;
                any = true;
            } else {
                UnionRect(&unionRect, &unionRect, &rc);
            }
        }
        if (!any) {
            return;
        }

        int padX = ScaleDpi(20, dpi);
        int padTop = !g->name.empty() ? ScaleDpi(kHeaderHeight96 + 12, dpi)
                                      : ScaleDpi(20, dpi);
        int padBottom = ScaleDpi(20, dpi);
        int minW = ScaleDpi(kMinWidth96, dpi);
        int minH = ScaleDpi(kMinHeight96, dpi);

        RECT fitted = {unionRect.left - padX, unionRect.top - padTop,
                       unionRect.right + padX, unionRect.bottom + padBottom};
        if (fitted.right - fitted.left < minW) {
            int cx = (fitted.left + fitted.right) / 2;
            fitted.left = cx - minW / 2;
            fitted.right = fitted.left + minW;
        }
        if (fitted.bottom - fitted.top < minH) {
            fitted.bottom = fitted.top + minH;
        }

        RECT client = {};
        GetClientRect(listView, &client);
        int w = fitted.right - fitted.left;
        int h = fitted.bottom - fitted.top;
        int x = std::clamp(static_cast<int>(fitted.left),
                           static_cast<int>(client.left),
                           std::max(static_cast<int>(client.left),
                                    static_cast<int>(client.right) - w));
        int y = std::clamp(static_cast<int>(fitted.top),
                           static_cast<int>(client.top),
                           std::max(static_cast<int>(client.top),
                                    static_cast<int>(client.bottom) - h));

        POINT origin = GetListViewOriginSafe(listView);
        g->x = x;
        g->y = y;
        g->width = w;
        g->height = h;
        g->effectiveRect = {x, y, x + w, y + h};

        for (auto& m : g->members) {
            if (m.resolved && m.cachedLvIndex >= 0) {
                POINT pos = {};
                ListView_GetItemPosition(listView, m.cachedLvIndex, &pos);
                m.relX = pos.x - (x + origin.x);
                m.relY = pos.y - (y + origin.y);
                m.lastKnownViewPos = pos;
            }
        }

        SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    }

    // Hover / selection / drop-target / animation visual state.
    bool m_plusButtonHovered = false;
    std::wstring m_hoveredGroupId;
    GroupHitPart m_hoveredPart = GroupHitPart::None;
    std::wstring m_dropHighlightGroupId;
    std::wstring m_editingGroupId;
    std::unordered_set<std::wstring> m_activeDragGroupIds;
    std::unordered_set<std::wstring> m_selectedGroupIds;
    std::vector<SnapGuide> m_activeGuides;
    std::vector<DyingGuide> m_dyingGuides;
    std::vector<DyingGroupVisual> m_dyingVisuals;
    std::unordered_map<std::wstring, HoverAnimState> m_hoverAnims;
    std::unordered_map<std::wstring, RECT> m_animDisplayRects;
    std::unordered_map<std::wstring, float> m_spawnAlpha;

    // Desktop Clock Widget state.
    DesktopClockState m_clock;
    bool m_clockHovered = false;
    ClockHitPart m_clockHoverPart = ClockHitPart::None;
    bool m_clockDragging = false;
    bool m_clockResizing = false;
    bool m_hasClockAnimRect = false;
    RECT m_clockAnimRect = {};
    float m_clockHoverFactor = 0.0f;

    // Companion desktop widgets: System Stats, Focus Pill, Daily To-Do.
    SystemStatsWidgetState m_stats;
    SystemStatsData m_statsData;
    SystemStatsSampler m_statsSampler;
    TodoWidgetState m_todo;
    FocusWidgetState m_focus;
    PomodoroRuntime m_pomodoro;
    bool m_autoHideTaskbarOnDesktop = true;
    int m_desktopTaskbarStyle = 4;  // 0=Normal, 1=Floating, 2=Glass, 3=Floating Glass, 4=OS26 Clear MacDock
    int m_desktopTaskbarWidthMode = 0;  // 0=Mini macOS, 1=Compact, 2=Medium, 3=Wide
    int m_desktopTaskbarLiftPx = 18;
    ClearMacDockState m_dock;

    WidgetKind m_hoveredWidget = WidgetKind::None;
    ClockHitPart m_hoveredWidgetPart = ClockHitPart::None;
    WidgetKind m_draggingWidget = WidgetKind::None;
    bool m_resizingWidget = false;
    bool m_focusPlayHovered = false;
    bool m_todoAddHovered = false;
    int m_todoHoverRow = -1;
    bool m_todoHoverDelete = false;
    std::wstring m_editingTodoId;

    RECT GetClockRect(HWND listView, int dpi) const {
        if (m_hasClockAnimRect) {
            return m_clockAnimRect;
        }
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT client = {};
        if (listView) {
            GetClientRect(listView, &client);
        }
        return m_clock.GetRect(wa, client, dpi);
    }

    RECT GetClockCanonicalRect(HWND listView, int dpi) const {
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT client = {};
        if (listView) {
            GetClientRect(listView, &client);
        }
        return m_clock.GetRect(wa, client, dpi);
    }

    RECT GetStatsRect(HWND listView, int dpi) const {
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT client = {};
        if (listView) GetClientRect(listView, &client);
        int cx = (wa.left + wa.right) / 2;
        int top = wa.top + ScaleDpi(34, dpi);
        if (m_clock.enabled) {
            RECT cr = m_clock.GetRect(wa, client, dpi);
            cx = (cr.left + cr.right) / 2;
            top = cr.bottom + ScaleDpi(12, dpi);
        }
        return m_stats.GetRect(cx, top, client, dpi);
    }

    RECT GetFocusRect(HWND listView, int dpi) const {
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT client = {};
        if (listView) GetClientRect(listView, &client);
        int cx = (wa.left + wa.right) / 2;
        int top = wa.top + ScaleDpi(34, dpi);
        if (m_stats.enabled && !m_stats.hasSavedPos) {
            RECT sr = GetStatsRect(listView, dpi);
            cx = (sr.left + sr.right) / 2;
            top = sr.bottom + ScaleDpi(12, dpi);
        } else if (m_clock.enabled) {
            RECT cr = m_clock.GetRect(wa, client, dpi);
            cx = (cr.left + cr.right) / 2;
            top = cr.bottom + ScaleDpi(12, dpi);
        }
        return m_focus.GetRect(cx, top, client, dpi);
    }

    RECT GetTodoRect(HWND listView, int dpi) const {
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT client = {};
        if (listView) GetClientRect(listView, &client);
        int cx = (wa.left + wa.right) / 2;
        int top = wa.top + ScaleDpi(34, dpi);
        if (m_focus.enabled && !m_focus.hasSavedPos) {
            RECT fr = GetFocusRect(listView, dpi);
            cx = (fr.left + fr.right) / 2;
            top = fr.bottom + ScaleDpi(12, dpi);
        } else if (m_stats.enabled && !m_stats.hasSavedPos) {
            RECT sr = GetStatsRect(listView, dpi);
            cx = (sr.left + sr.right) / 2;
            top = sr.bottom + ScaleDpi(12, dpi);
        } else if (m_clock.enabled) {
            RECT cr = m_clock.GetRect(wa, client, dpi);
            cx = (cr.left + cr.right) / 2;
            top = cr.bottom + ScaleDpi(12, dpi);
        }
        return m_todo.GetRect(cx, top, client, dpi);
    }

    bool IsWidgetEnabled(WidgetKind kind) const {
        switch (kind) {
            case WidgetKind::Clock: return m_clock.enabled;
            case WidgetKind::Stats: return m_stats.enabled;
            case WidgetKind::Focus: return m_focus.enabled;
            case WidgetKind::Todo: return m_todo.enabled;
            default: return false;
        }
    }

    bool IsWidgetLocked(WidgetKind kind) const {
        switch (kind) {
            case WidgetKind::Clock: return m_clock.locked;
            case WidgetKind::Stats: return m_stats.locked;
            case WidgetKind::Focus: return m_focus.locked;
            case WidgetKind::Todo: return m_todo.locked;
            default: return false;
        }
    }

    RECT GetWidgetRect(WidgetKind kind, HWND listView, int dpi) const {
        switch (kind) {
            case WidgetKind::Clock: return GetClockRect(listView, dpi);
            case WidgetKind::Stats: return GetStatsRect(listView, dpi);
            case WidgetKind::Focus: return GetFocusRect(listView, dpi);
            case WidgetKind::Todo: return GetTodoRect(listView, dpi);
            default: return {};
        }
    }

    void SetWidgetPos(WidgetKind kind, int x, int y) {
        switch (kind) {
            case WidgetKind::Clock:
                m_clock.x = x; m_clock.y = y; m_clock.hasSavedPos = true; break;
            case WidgetKind::Stats:
                m_stats.x = x; m_stats.y = y; m_stats.hasSavedPos = true; break;
            case WidgetKind::Focus:
                m_focus.x = x; m_focus.y = y; m_focus.hasSavedPos = true; break;
            case WidgetKind::Todo:
                m_todo.x = x; m_todo.y = y; m_todo.hasSavedPos = true; break;
            default: break;
        }
    }

    // ---- To-Do CRUD helpers ----
    std::wstring AddTodoItem(const std::wstring& rawText) {
        std::wstring text = TrimWhitespace(rawText);
        if (text.empty() || m_todo.items.size() >= TodoWidgetState::kMaxItems) {
            return {};
        }
        if (text.size() > 120) text.resize(120);
        static ULONGLONG s_seq = 1;
        TodoItem it;
        it.id = L"td_" + std::to_wstring(GetTickCount64()) + L"_" +
                std::to_wstring(s_seq++);
        it.text = std::move(text);
        it.done = false;
        std::wstring id = it.id;
        m_todo.items.push_back(std::move(it));
        SaveNow();
        return id;
    }

    bool ToggleTodoItem(size_t idx) {
        if (idx >= m_todo.items.size()) return false;
        m_todo.items[idx].done = !m_todo.items[idx].done;
        SaveNow();
        return true;
    }

    bool DeleteTodoItem(size_t idx) {
        if (idx >= m_todo.items.size()) return false;
        m_todo.items.erase(m_todo.items.begin() + static_cast<ptrdiff_t>(idx));
        SaveNow();
        return true;
    }

    bool UpdateTodoItemText(const std::wstring& id,
                            const std::wstring& rawText) {
        std::wstring text = TrimWhitespace(rawText);
        if (text.size() > 120) text.resize(120);
        for (size_t i = 0; i < m_todo.items.size(); i++) {
            if (m_todo.items[i].id == id) {
                if (text.empty()) {
                    m_todo.items.erase(m_todo.items.begin() +
                                       static_cast<ptrdiff_t>(i));
                } else {
                    m_todo.items[i].text = std::move(text);
                }
                SaveNow();
                return true;
            }
        }
        return false;
    }

    size_t ClearCompletedTodos() {
        size_t before = m_todo.items.size();
        m_todo.items.erase(
            std::remove_if(m_todo.items.begin(), m_todo.items.end(),
                           [](const TodoItem& it) { return it.done; }),
            m_todo.items.end());
        size_t removed = before - m_todo.items.size();
        if (removed > 0) SaveNow();
        return removed;
    }

    void AlignWidget(WidgetKind kind,
                     HWND listView,
                     int mode,
                     int dpi) {
        if (!IsWidgetEnabled(kind)) return;
        RECT wa = GetPrimaryWorkAreaInClient(listView);
        RECT cur = GetWidgetRect(kind, listView, dpi);
        int w = cur.right - cur.left;
        int h = cur.bottom - cur.top;
        int margin = ScaleDpi(kScreenMargin96, dpi);
        int nx = cur.left, ny = cur.top;
        switch (mode) {
            case 0: nx = (wa.left + wa.right - w) / 2; break;
            case 1: ny = (wa.top + wa.bottom - h) / 2; break;
            case 2:
                nx = (wa.left + wa.right - w) / 2;
                ny = (wa.top + wa.bottom - h) / 2;
                break;
            case 3: nx = wa.left + margin; ny = wa.top + margin; break;
            case 4: nx = wa.right - margin - w; ny = wa.top + margin; break;
            case 5: nx = wa.left + margin; ny = wa.bottom - margin - h; break;
            case 6: nx = wa.right - margin - w; ny = wa.bottom - margin - h; break;
            default: break;
        }
        SetWidgetPos(kind, nx, ny);
        SaveNow();
    }

    RECT GetDisplayRect(const DesktopGroup& g) const {
        auto it = m_animDisplayRects.find(g.id);
        return it != m_animDisplayRects.end() ? it->second : g.effectiveRect;
    }

    float GetHoverFactor(const std::wstring& id) const {
        auto it = m_hoverAnims.find(id);
        return it != m_hoverAnims.end() ? it->second.value : 0.0f;
    }

    float GetSpawnAlpha(const std::wstring& id) const {
        auto it = m_spawnAlpha.find(id);
        return it != m_spawnAlpha.end() ? it->second : 1.0f;
    }

private:
    std::vector<DesktopGroup> m_groups;
    std::wstring m_storagePath;
    int m_plusCorner = 1;
    bool m_loaded = false;
    bool m_dirty = false;
    bool m_reconciledOnce = false;
    unsigned long long m_lastFingerprint = 0;
};

// ---------------------------------------------------------------------------
// GroupRenderer (cached SDF anti-aliased rounded containers & "+" button)
// ---------------------------------------------------------------------------

class GroupRenderer {
public:
    void Clear() {
        for (auto& entry : m_surfaceCache) {
            if (entry.second.bitmap) {
                DeleteObject(entry.second.bitmap);
            }
        }
        m_surfaceCache.clear();
        for (auto& entry : m_plusCache) {
            if (entry.second.bitmap) {
                DeleteObject(entry.second.bitmap);
            }
        }
        m_plusCache.clear();
        if (m_inkDc && m_inkOldBmp) {
            SelectObject(m_inkDc, m_inkOldBmp);
            m_inkOldBmp = nullptr;
        }
        if (m_inkDib) {
            DeleteObject(m_inkDib);
            m_inkDib = nullptr;
        }
        if (m_inkDc) {
            DeleteDC(m_inkDc);
            m_inkDc = nullptr;
        }
        m_inkBits = nullptr;
        m_inkW = 0;
        m_inkH = 0;
        m_inkCache.clear();
    }

    void PaintAll(HWND listView,
                  HDC hdc,
                  const RECT& paintRect,
                  const DesktopGroupManager& manager) {
        if (!listView || !hdc) {
            return;
        }

        RECT clipBox = {};
        int clipType = GetClipBox(hdc, &clipBox);
        if (clipType == NULLREGION) {
            return;
        }
        RECT activeClip = clipBox;
        if (!IsRectEmpty(&paintRect)) {
            if (!IntersectRect(&activeClip, &clipBox, &paintRect)) {
                return;
            }
        }

        int savedDc = SaveDC(hdc);
        int dpi = GetWindowDpiSafe(listView);
        DWORD now = GetTickCount();

        // Magnetic alignment & screen-center guide lines (active + smoothly fading).
        auto drawGuide = [&](const SnapGuide& guide, float alphaMul) {
            if (alphaMul <= 0.01f) {
                return;
            }
            COLORREF col =
                guide.isScreenCenter ? RGB(102, 212, 255) : RGB(224, 236, 252);
            int thick = std::max(1, ScaleDpi(1, dpi));
            int gx = guide.vertical ? guide.pos : guide.start;
            int gy = guide.vertical ? guide.start : guide.pos;
            int gw = guide.vertical ? thick : std::max(1, guide.end - guide.start);
            int gh = guide.vertical ? std::max(1, guide.end - guide.start) : thick;
            RECT gr = {gx, gy, gx + gw, gy + gh};
            RECT inter = {};
            if (!IntersectRect(&inter, &gr, &activeClip)) {
                return;
            }
            BYTE baseA = guide.isScreenCenter ? 210 : 145;
            BYTE finalA = static_cast<BYTE>(
                std::clamp(baseA * alphaMul, 0.0f, 255.0f));
            BlitSurface(hdc, GetOrCreateFlatLineSurface(col, finalA), gx, gy, gw,
                        gh, 255);
        };
        for (const SnapGuide& guide : manager.m_activeGuides) {
            drawGuide(guide, 1.0f);
        }
        for (const DyingGuide& dg : manager.m_dyingGuides) {
            float t = dg.durationMs > 0
                          ? static_cast<float>(now - dg.startTick) /
                                static_cast<float>(dg.durationMs)
                          : 1.0f;
            if (t < 1.0f) {
                drawGuide(dg.guide, 1.0f - EaseOutQuint(t));
            }
        }

        // Dying (fade-and-shrink) group visuals.
        for (const DyingGroupVisual& dv : manager.m_dyingVisuals) {
            float t = dv.durationMs > 0
                          ? static_cast<float>(now - dv.startTick) /
                                static_cast<float>(dv.durationMs)
                          : 1.0f;
            if (t >= 1.0f) {
                continue;
            }
            float ease = EaseOutCubic(t);
            float alpha = 1.0f - ease;
            float scale = 1.0f - 0.06f * ease;
            RECT base = dv.snapshot.effectiveRect;
            int bw = base.right - base.left;
            int bh = base.bottom - base.top;
            int sw = std::max(8, static_cast<int>(bw * scale));
            int sh = std::max(8, static_cast<int>(bh * scale));
            int cx = (base.left + base.right) / 2;
            int cy = (base.top + base.bottom) / 2;
            DesktopGroup temp = dv.snapshot;
            temp.effectiveRect = {cx - sw / 2, cy - sh / 2, cx - sw / 2 + sw,
                                  cy - sh / 2 + sh};
            RECT hit = {};
            if (IntersectRect(&hit, &temp.effectiveRect, &activeClip)) {
                PaintGroup(hdc, temp, dpi, false, false, false, false, false,
                           false, false, false, 0.0f,
                           static_cast<BYTE>(alpha * 255.0f));
            }
        }

        for (const DesktopGroup& g : manager.Groups()) {
            RECT displayRect = manager.GetDisplayRect(g);
            RECT shadowBound = displayRect;
            InflateRect(&shadowBound, ScaleDpi(10, dpi), ScaleDpi(10, dpi));
            RECT hit = {};
            if (!IntersectRect(&hit, &shadowBound, &activeClip)) {
                continue;
            }
            bool isDropTarget = (g.id == manager.m_dropHighlightGroupId);
            bool isHovered = (g.id == manager.m_hoveredGroupId);
            bool isDragging = manager.m_activeDragGroupIds.count(g.id) != 0;
            bool isSelected = manager.IsGroupSelected(g.id);
            bool lockHovered =
                isHovered && manager.m_hoveredPart == GroupHitPart::LockButton;
            bool resizeHovered =
                isHovered &&
                (manager.m_hoveredPart == GroupHitPart::ResizeCorner ||
                 manager.m_hoveredPart == GroupHitPart::ResizeRight ||
                 manager.m_hoveredPart == GroupHitPart::ResizeBottom);
            bool isEditing = (g.id == manager.m_editingGroupId);
            float hoverFactor =
                isHovered ? std::max(0.25f, manager.GetHoverFactor(g.id))
                          : manager.GetHoverFactor(g.id);
            BYTE masterAlpha = static_cast<BYTE>(
                std::clamp(manager.GetSpawnAlpha(g.id) * 255.0f + 0.5f, 0.0f,
                           255.0f));

            DesktopGroup visual = g;
            visual.effectiveRect = displayRect;
            PaintGroup(hdc, visual, dpi, isHovered, isDropTarget, isDragging,
                       isSelected, false, lockHovered, resizeHovered,
                       isEditing, hoverFactor, masterAlpha);
        }

        if (manager.m_clock.enabled) {
            PaintClockWidget(hdc, listView, manager, dpi, activeClip);
        }
        if (manager.m_stats.enabled) {
            PaintStatsWidget(hdc, listView, manager, dpi, activeClip);
        }
        if (manager.m_focus.enabled) {
            PaintFocusWidget(hdc, listView, manager, dpi, activeClip);
        }
        if (manager.m_todo.enabled) {
            PaintTodoWidget(hdc, listView, manager, dpi, activeClip);
        }

        if (g_settings.show_plus_button) {
            RECT plusRect = manager.GetPlusButtonRect(listView, dpi);
            RECT hit = {};
            if (IntersectRect(&hit, &plusRect, &activeClip)) {
                PaintPlusButton(hdc, plusRect, dpi,
                                manager.m_plusButtonHovered);
            }
            if (manager.m_plusButtonHovered) {
                PaintPlusTooltip(hdc, plusRect, dpi, activeClip);
            }
        }

        if (savedDc) {
            RestoreDC(hdc, savedDc);
        }
    }

private:
    struct Surface {
        HBITMAP bitmap = nullptr;
        int width = 0;
        int height = 0;
    };

    struct SurfaceKey {
        int width;
        int height;
        int radiusPx;
        COLORREF bgColor;
        BYTE opacity;
        COLORREF borderColor;
        BYTE borderOpacity;
        int borderWidthPx;
        int headerHeightPx;
        bool dividerLight;

        bool operator==(const SurfaceKey& o) const {
            return width == o.width && height == o.height &&
                   radiusPx == o.radiusPx && bgColor == o.bgColor &&
                   opacity == o.opacity && borderColor == o.borderColor &&
                   borderOpacity == o.borderOpacity &&
                   borderWidthPx == o.borderWidthPx &&
                   headerHeightPx == o.headerHeightPx &&
                   dividerLight == o.dividerLight;
        }
    };

    struct SurfaceKeyHash {
        size_t operator()(const SurfaceKey& k) const {
            unsigned long long h = 1469598103934665603ULL;
            auto mix = [&h](unsigned long long v) {
                h ^= v;
                h *= 1099511628211ULL;
            };
            mix(k.width);
            mix(k.height);
            mix(k.radiusPx);
            mix(k.bgColor);
            mix(k.opacity);
            mix(k.borderColor);
            mix(k.borderOpacity);
            mix(k.borderWidthPx);
            mix(k.headerHeightPx);
            mix(k.dividerLight ? 1 : 0);
            return static_cast<size_t>(h);
        }
    };

    struct PlusKey {
        int size;
        int radiusPx;
        bool hovered;
        bool operator==(const PlusKey& o) const {
            return size == o.size && radiusPx == o.radiusPx &&
                   hovered == o.hovered;
        }
    };

    struct PlusKeyHash {
        size_t operator()(const PlusKey& k) const {
            return (static_cast<size_t>(k.size) << 16) ^
                   (static_cast<size_t>(k.radiusPx) << 2) ^
                   (k.hovered ? 1u : 0u);
        }
    };

    struct InkMetrics {
        RECT ink = {};     // Tight pixel bounds relative to draw origin (0,0).
        int advanceW = 0;
        int lineH = 0;
        bool valid = false;
    };

    struct InkCacheKey {
        std::wstring fontFamily;
        int fontWeight = 400;
        int heightPx = 0;
        std::wstring text;

        bool operator==(const InkCacheKey& o) const {
            return fontWeight == o.fontWeight && heightPx == o.heightPx &&
                   fontFamily == o.fontFamily && text == o.text;
        }
    };

    struct InkCacheKeyHash {
        size_t operator()(const InkCacheKey& k) const {
            size_t h = std::hash<std::wstring>{}(k.fontFamily);
            h ^= std::hash<std::wstring>{}(k.text) + 0x9e3779b9 + (h << 6) +
                 (h >> 2);
            h ^= static_cast<size_t>(k.fontWeight) * 2654435761u;
            h ^= static_cast<size_t>(k.heightPx) * 40503u;
            return h;
        }
    };

    static constexpr size_t kMaxSurfaceCache = 96;
    static constexpr size_t kMaxInkCache = 16;
    std::unordered_map<SurfaceKey, Surface, SurfaceKeyHash> m_surfaceCache;
    std::unordered_map<PlusKey, Surface, PlusKeyHash> m_plusCache;
    std::unordered_map<InkCacheKey, InkMetrics, InkCacheKeyHash> m_inkCache;
    HDC m_inkDc = nullptr;
    HBITMAP m_inkDib = nullptr;
    HGDIOBJ m_inkOldBmp = nullptr;
    void* m_inkBits = nullptr;
    int m_inkW = 0;
    int m_inkH = 0;

    InkMetrics MeasureTextInkBounds(HFONT font,
                                    const std::wstring& fontFamily,
                                    int fontWeight,
                                    int heightPx,
                                    LPCWSTR text,
                                    int len) {
        InkMetrics res;
        if (!font || !text || len <= 0) {
            return res;
        }

        InkCacheKey key{fontFamily, fontWeight, heightPx,
                        std::wstring(text, len)};
        auto it = m_inkCache.find(key);
        if (it != m_inkCache.end()) {
            return it->second;
        }

        if (!m_inkDc) {
            m_inkDc = CreateCompatibleDC(nullptr);
            if (!m_inkDc) {
                return res;
            }
        }

        HGDIOBJ prevFont = SelectObject(m_inkDc, font);
        SIZE ext = {};
        GetTextExtentPoint32W(m_inkDc, text, len, &ext);
        res.advanceW = ext.cx;
        res.lineH = ext.cy;
        res.ink = {0, 0, ext.cx, ext.cy};

        if (ext.cx > 0 && ext.cy > 0) {
            int padX = std::max(16, static_cast<int>(ext.cy) / 2);
            int padY = std::max(8, static_cast<int>(ext.cy) / 4);
            int bw = std::min(2048, static_cast<int>(ext.cx) + padX * 2);
            int bh = std::min(512, static_cast<int>(ext.cy) + padY * 2);

            if (bw > m_inkW || bh > m_inkH || !m_inkDib || !m_inkBits) {
                int newW = std::max(bw, m_inkW);
                int newH = std::max(bh, m_inkH);
                BITMAPINFO bmi = {};
                bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bmi.bmiHeader.biWidth = newW;
                bmi.bmiHeader.biHeight = -newH;
                bmi.bmiHeader.biPlanes = 1;
                bmi.bmiHeader.biBitCount = 32;
                bmi.bmiHeader.biCompression = BI_RGB;
                void* newBits = nullptr;
                HBITMAP newDib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS,
                                                  &newBits, nullptr, 0);
                if (newDib && newBits) {
                    if (m_inkOldBmp) {
                        SelectObject(m_inkDc, m_inkOldBmp);
                    }
                    if (m_inkDib) {
                        DeleteObject(m_inkDib);
                    }
                    m_inkDib = newDib;
                    m_inkBits = newBits;
                    m_inkW = newW;
                    m_inkH = newH;
                    m_inkOldBmp = SelectObject(m_inkDc, m_inkDib);
                } else if (newDib) {
                    DeleteObject(newDib);
                }
            }

            if (m_inkDib && m_inkBits && bw <= m_inkW && bh <= m_inkH) {
                BYTE* base = static_cast<BYTE*>(m_inkBits);
                size_t rowBytes = static_cast<size_t>(bw) * 4;
                for (int y = 0; y < bh; y++) {
                    memset(base + static_cast<size_t>(y) * m_inkW * 4, 0,
                           rowBytes);
                }
                SetBkMode(m_inkDc, TRANSPARENT);
                SetTextColor(m_inkDc, RGB(255, 255, 255));
                SelectObject(m_inkDc, font);
                RECT drawRc = {padX, padY, bw, bh};
                CallRawDrawTextW(m_inkDc, text, len, &drawRc,
                                 DT_SINGLELINE | DT_LEFT | DT_TOP |
                                     DT_NOPREFIX | DT_NOCLIP);
                GdiFlush();

                int minX = bw, minY = bh, maxX = -1, maxY = -1;
                for (int y = 0; y < bh; y++) {
                    const uint32_t* row = reinterpret_cast<const uint32_t*>(
                        base + static_cast<size_t>(y) * m_inkW * 4);
                    for (int x = 0; x < bw; x++) {
                        uint32_t p = row[x];
                        if ((p & 0xFFu) > 24 || ((p >> 8) & 0xFFu) > 24 ||
                            ((p >> 16) & 0xFFu) > 24) {
                            if (x < minX) minX = x;
                            if (x > maxX) maxX = x;
                            if (y < minY) minY = y;
                            if (y > maxY) maxY = y;
                        }
                    }
                }
                if (maxX >= minX && maxY >= minY) {
                    res.ink.left = minX - padX;
                    res.ink.top = minY - padY;
                    res.ink.right = maxX + 1 - padX;
                    res.ink.bottom = maxY + 1 - padY;
                    res.valid = true;
                }
            }
        }

        if (prevFont) {
            SelectObject(m_inkDc, prevFont);
        }
        if (m_inkCache.size() >= kMaxInkCache) {
            m_inkCache.clear();
        }
        m_inkCache.emplace(std::move(key), res);
        return res;
    }

    static float SdRoundedBox(float px, float py, float halfW, float halfH, float r) {
        float qx = fabsf(px) - halfW + r;
        float qy = fabsf(py) - halfH + r;
        float mx = qx > 0.0f ? qx : 0.0f;
        float my = qy > 0.0f ? qy : 0.0f;
        float outside = sqrtf(mx * mx + my * my);
        float inside = (qx > qy ? qx : qy);
        if (inside > 0.0f) {
            inside = 0.0f;
        }
        return outside + inside - r;
    }

    static float SdSegment(float px,
                           float py,
                           float ax,
                           float ay,
                           float bx,
                           float by) {
        float pax = px - ax, pay = py - ay;
        float bax = bx - ax, bay = by - ay;
        float denom = bax * bax + bay * bay;
        float h = denom > 0.0f ? (pax * bax + pay * bay) / denom : 0.0f;
        h = std::clamp(h, 0.0f, 1.0f);
        float dx = pax - bax * h;
        float dy = pay - bay * h;
        return sqrtf(dx * dx + dy * dy);
    }

    static inline void BlendPremulPixel(BYTE* dstBgra,
                                        BYTE r,
                                        BYTE g,
                                        BYTE b,
                                        float srcA) {
        if (srcA <= 0.0005f) {
            return;
        }
        if (srcA > 1.0f) {
            srcA = 1.0f;
        }
        float dstA = dstBgra[3] / 255.0f;
        float outA = srcA + dstA * (1.0f - srcA);
        float dstB = dstBgra[0] / 255.0f;
        float dstG = dstBgra[1] / 255.0f;
        float dstR = dstBgra[2] / 255.0f;
        float outB = (b / 255.0f) * srcA + dstB * (1.0f - srcA);
        float outG = (g / 255.0f) * srcA + dstG * (1.0f - srcA);
        float outR = (r / 255.0f) * srcA + dstR * (1.0f - srcA);
        dstBgra[0] = static_cast<BYTE>(std::clamp(outB * 255.0f + 0.5f, 0.0f, 255.0f));
        dstBgra[1] = static_cast<BYTE>(std::clamp(outG * 255.0f + 0.5f, 0.0f, 255.0f));
        dstBgra[2] = static_cast<BYTE>(std::clamp(outR * 255.0f + 0.5f, 0.0f, 255.0f));
        dstBgra[3] = static_cast<BYTE>(std::clamp(outA * 255.0f + 0.5f, 0.0f, 255.0f));
    }

    Surface GetOrCreateGroupSurface(const SurfaceKey& key) {
        auto it = m_surfaceCache.find(key);
        if (it != m_surfaceCache.end()) {
            return it->second;
        }
        if (m_surfaceCache.size() >= kMaxSurfaceCache) {
            for (auto& e : m_surfaceCache) {
                if (e.second.bitmap) {
                    DeleteObject(e.second.bitmap);
                }
            }
            m_surfaceCache.clear();
        }

        Surface surf;
        if (key.width <= 0 || key.height <= 0) {
            return surf;
        }

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = key.width;
        bmi.bmiHeader.biHeight = -key.height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) {
                DeleteObject(dib);
            }
            return surf;
        }

        BYTE* px = static_cast<BYTE*>(bits);
        ZeroMemory(px, static_cast<size_t>(key.width) * key.height * 4);

        const float halfW = key.width * 0.5f;
        const float halfH = key.height * 0.5f;
        const float maxR = (halfW < halfH ? halfW : halfH) - 1.0f;
        const float r = std::clamp(static_cast<float>(key.radiusPx), 1.0f,
                                   maxR > 1.0f ? maxR : 1.0f);
        const float bw = static_cast<float>(std::max(1, key.borderWidthPx));
        const float bgA = key.opacity / 255.0f;
        const float bdA = key.borderOpacity / 255.0f;
        const BYTE bgR = GetRValue(key.bgColor);
        const BYTE bgG = GetGValue(key.bgColor);
        const BYTE bgB = GetBValue(key.bgColor);
        const BYTE bdR = GetRValue(key.borderColor);
        const BYTE bdG = GetGValue(key.borderColor);
        const BYTE bdB = GetBValue(key.borderColor);

        const BYTE divCol = key.dividerLight ? 255 : 0;
        const float divA = key.dividerLight ? 0.09f : 0.08f;

        const int cornerSpan = static_cast<int>(ceilf(r + bw + 2.0f));
        const int innerStrokeY = key.borderWidthPx + 1;
        const bool applyGlassSheen = (key.headerHeightPx >= 0 && key.opacity >= 30 &&
                                      key.borderOpacity > 0);
        const bool lightGlass = IsLightColor(key.bgColor);

        for (int y = 0; y < key.height; y++) {
            float fy = (y + 0.5f) - halfH;
            bool nearTopOrBottom =
                (y < cornerSpan) || (y >= key.height - cornerSpan);
            bool isDividerRow = (key.headerHeightPx > 0 &&
                                 y == key.headerHeightPx);
            // Refined frosted-glass vertical sheen (subtle top lift, calm base).
            float yNorm = static_cast<float>(y) / std::max(1, key.height - 1);
            float gradShift =
                applyGlassSheen
                    ? (((0.5f - yNorm) * (lightGlass ? 11.0f : 16.0f)) +
                       (yNorm < 0.35f ? (0.35f - yNorm) * (lightGlass ? 14.0f : 18.0f) : 0.0f))
                    : 0.0f;
            BYTE rowBgR = static_cast<BYTE>(
                std::clamp(bgR + gradShift, 0.0f, 255.0f));
            BYTE rowBgG = static_cast<BYTE>(
                std::clamp(bgG + gradShift, 0.0f, 255.0f));
            BYTE rowBgB = static_cast<BYTE>(
                std::clamp(bgB + gradShift, 0.0f, 255.0f));

            BYTE* row = px + static_cast<size_t>(y) * key.width * 4;

            if (!nearTopOrBottom) {
                // Fast scanline path for flat middle rows (no sqrt needed).
                int leftBorderEnd = std::min(key.width, key.borderWidthPx + 2);
                int rightBorderStart =
                    std::max(leftBorderEnd, key.width - key.borderWidthPx - 2);

                for (int x = 0; x < leftBorderEnd; x++) {
                    float fx = (x + 0.5f) - halfW;
                    float d = SdRoundedBox(fx, fy, halfW - 0.5f, halfH - 0.5f, r);
                    float shapeCov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    BYTE* p = row + x * 4;
                    BlendPremulPixel(p, rowBgR, rowBgG, rowBgB, shapeCov * bgA);
                    float borderCov =
                        shapeCov * std::clamp(d + bw + 0.5f, 0.0f, 1.0f);
                    BlendPremulPixel(p, bdR, bdG, bdB, borderCov * bdA);
                }

                // Pure interior fill (premultiplied directly).
                BYTE pB = static_cast<BYTE>(rowBgB * bgA + 0.5f);
                BYTE pG = static_cast<BYTE>(rowBgG * bgA + 0.5f);
                BYTE pR = static_cast<BYTE>(rowBgR * bgA + 0.5f);
                BYTE pA = static_cast<BYTE>(bgA * 255.0f + 0.5f);
                for (int x = leftBorderEnd; x < rightBorderStart; x++) {
                    BYTE* p = row + x * 4;
                    p[0] = pB;
                    p[1] = pG;
                    p[2] = pR;
                    p[3] = pA;
                    if (isDividerRow &&
                        x >= key.borderWidthPx + 10 &&
                        x < key.width - key.borderWidthPx - 10) {
                        BlendPremulPixel(p, divCol, divCol, divCol, divA);
                    }
                }

                for (int x = rightBorderStart; x < key.width; x++) {
                    float fx = (x + 0.5f) - halfW;
                    float d = SdRoundedBox(fx, fy, halfW - 0.5f, halfH - 0.5f, r);
                    float shapeCov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    BYTE* p = row + x * 4;
                    BlendPremulPixel(p, rowBgR, rowBgG, rowBgB, shapeCov * bgA);
                    float borderCov =
                        shapeCov * std::clamp(d + bw + 0.5f, 0.0f, 1.0f);
                    BlendPremulPixel(p, bdR, bdG, bdB, borderCov * bdA);
                }
            } else {
                for (int x = 0; x < key.width; x++) {
                    float fx = (x + 0.5f) - halfW;
                    float d = SdRoundedBox(fx, fy, halfW - 0.5f, halfH - 0.5f, r);
                    if (d > 1.0f) {
                        continue;
                    }
                    float shapeCov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    BYTE* p = row + x * 4;
                    BlendPremulPixel(p, rowBgR, rowBgG, rowBgB, shapeCov * bgA);
                    float borderCov =
                        shapeCov * std::clamp(d + bw + 0.5f, 0.0f, 1.0f);
                    BlendPremulPixel(p, bdR, bdG, bdB, borderCov * bdA);
                    // VisionOS/macOS directional inner glass rim highlight: bright
                    // top bevel tapering gracefully around upper corners, plus
                    // whisper-thin bounce light along the bottom edge.
                    if (applyGlassSheen && d < -bw && d > -bw - 1.45f) {
                        if (fy < 0.0f) {
                            float topWeight =
                                std::clamp((-fy) / std::max(1.0f, halfH * 0.55f),
                                           0.0f, 1.0f);
                            float specA = (lightGlass ? 0.38f : 0.18f) *
                                          topWeight * topWeight * shapeCov;
                            BlendPremulPixel(p, 255, 255, 255, specA);
                        } else {
                            float botWeight =
                                std::clamp(fy / std::max(1.0f, halfH * 0.70f),
                                           0.0f, 1.0f);
                            float bounceA = (lightGlass ? 0.14f : 0.05f) *
                                            botWeight * shapeCov;
                            BlendPremulPixel(p, 255, 255, 255, bounceA);
                        }
                    }
                    if (isDividerRow && d < -bw - 1.0f &&
                        x >= innerStrokeY + 10 &&
                        x < key.width - innerStrokeY - 10) {
                        BlendPremulPixel(p, divCol, divCol, divCol, divA);
                    }
                }
            }
        }

        surf.bitmap = dib;
        surf.width = key.width;
        surf.height = key.height;
        m_surfaceCache.emplace(key, surf);
        return surf;
    }

    Surface GetOrCreatePlusSurface(const PlusKey& key) {
        auto it = m_plusCache.find(key);
        if (it != m_plusCache.end()) {
            return it->second;
        }

        Surface surf;
        if (key.size <= 0) {
            return surf;
        }

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = key.size;
        bmi.bmiHeader.biHeight = -key.size;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) {
                DeleteObject(dib);
            }
            return surf;
        }

        BYTE* px = static_cast<BYTE*>(bits);
        ZeroMemory(px, static_cast<size_t>(key.size) * key.size * 4);

        const float half = key.size * 0.5f;
        const float r = std::clamp(static_cast<float>(key.radiusPx), 2.0f,
                                   half - 1.0f);
        const float bgA = (key.hovered ? 210.0f : 168.0f) / 255.0f;
        const BYTE bgR = key.hovered ? 44 : 28;
        const BYTE bgG = key.hovered ? 49 : 31;
        const BYTE bgB = key.hovered ? 60 : 38;
        const float bdA = (key.hovered ? 115.0f : 58.0f) / 255.0f;
        const float armLen = key.size * 0.22f;
        const float strokeHalf = std::max(0.85f, key.size * 0.032f);

        for (int y = 0; y < key.size; y++) {
            float fy = (y + 0.5f) - half;
            for (int x = 0; x < key.size; x++) {
                float fx = (x + 0.5f) - half;
                float d = SdRoundedBox(fx, fy, half - 0.5f, half - 0.5f, r);
                if (d > 1.0f) {
                    continue;
                }
                BYTE* p = px + (static_cast<size_t>(y) * key.size + x) * 4;
                float shapeCov = std::clamp(0.5f - d, 0.0f, 1.0f);
                BlendPremulPixel(p, bgR, bgG, bgB, shapeCov * bgA);

                float borderCov =
                    shapeCov * std::clamp(d + 1.5f, 0.0f, 1.0f);
                BlendPremulPixel(p, 255, 255, 255, borderCov * bdA);

                float dh = SdSegment(fx, fy, -armLen, 0.0f, armLen, 0.0f);
                float dv = SdSegment(fx, fy, 0.0f, -armLen, 0.0f, armLen);
                float dPlus = (dh < dv ? dh : dv) - strokeHalf;
                float plusCov = std::clamp(0.5f - dPlus, 0.0f, 1.0f);
                if (plusCov > 0.0f) {
                    BlendPremulPixel(p, 245, 247, 250,
                                     plusCov * (key.hovered ? 1.0f : 0.90f));
                }
            }
        }

        surf.bitmap = dib;
        surf.width = key.size;
        surf.height = key.size;
        m_plusCache.emplace(key, surf);
        return surf;
    }

    Surface GetOrCreateFlatLineSurface(COLORREF color, BYTE alpha) {
        SurfaceKey key = {};
        key.width = 4;
        key.height = 4;
        key.radiusPx = -1;  // Distinct key space for solid translucent guide.
        key.bgColor = color;
        key.opacity = alpha;
        auto it = m_surfaceCache.find(key);
        if (it != m_surfaceCache.end()) {
            return it->second;
        }
        Surface surf;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = 4;
        bmi.bmiHeader.biHeight = -4;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return surf;
        }
        float a = alpha / 255.0f;
        BYTE pB = static_cast<BYTE>(GetBValue(color) * a + 0.5f);
        BYTE pG = static_cast<BYTE>(GetGValue(color) * a + 0.5f);
        BYTE pR = static_cast<BYTE>(GetRValue(color) * a + 0.5f);
        BYTE* px = static_cast<BYTE*>(bits);
        for (int i = 0; i < 16; i++) {
            px[i * 4 + 0] = pB;
            px[i * 4 + 1] = pG;
            px[i * 4 + 2] = pR;
            px[i * 4 + 3] = alpha;
        }
        surf.bitmap = dib;
        surf.width = 4;
        surf.height = 4;
        m_surfaceCache.emplace(key, surf);
        return surf;
    }

    void BlitSurface(HDC hdc,
                     const Surface& surf,
                     int x,
                     int y,
                     int dstW = 0,
                     int dstH = 0,
                     BYTE constAlpha = 255) {
        if (!surf.bitmap || constAlpha == 0) {
            return;
        }
        HDC memDC = CreateCompatibleDC(hdc);
        if (!memDC) {
            return;
        }
        HGDIOBJ old = SelectObject(memDC, surf.bitmap);
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, constAlpha, AC_SRC_ALPHA};
        GdiAlphaBlend(hdc, x, y, dstW > 0 ? dstW : surf.width,
                      dstH > 0 ? dstH : surf.height, memDC, 0, 0, surf.width,
                      surf.height, bf);
        SelectObject(memDC, old);
        DeleteDC(memDC);
    }

    void PaintGroup(HDC hdc,
                    const DesktopGroup& g,
                    int dpi,
                    bool isHovered,
                    bool isDropTarget,
                    bool isDragging,
                    bool isSelected,
                    bool menuHovered,
                    bool lockHovered,
                    bool resizeHovered,
                    bool isEditing,
                    float hoverFactor,
                    BYTE masterAlpha) {
        int w = g.effectiveRect.right - g.effectiveRect.left;
        int h = g.effectiveRect.bottom - g.effectiveRect.top;
        if (w <= 0 || h <= 0 || masterAlpha == 0) {
            return;
        }

        // Dual-layer optical shadow (contact + ambient) at rest; lifts when dragging.
        {
            for (int l = 0; l < 2; l++) {
                int pad = isDragging
                              ? ScaleDpi(l == 0 ? 13 : 5, dpi)
                              : ScaleDpi(l == 0 ? 8 : 2, dpi);
                int offY = isDragging
                               ? ScaleDpi(l == 0 ? 6 : 2, dpi)
                               : ScaleDpi(l == 0 ? 4 : 1, dpi);
                BYTE shA = isDragging
                               ? static_cast<BYTE>(l == 0 ? 32 : 40)
                               : static_cast<BYTE>(l == 0 ? 18 : 24);
                SurfaceKey shk;
                shk.width = w + pad * 2;
                shk.height = h + pad * 2;
                shk.radiusPx = ScaleDpi(g.cornerRadius, dpi) + pad / 2;
                shk.bgColor = RGB(0, 0, 0);
                shk.opacity = shA;
                shk.borderColor = RGB(0, 0, 0);
                shk.borderOpacity = 0;
                shk.borderWidthPx = 0;
                shk.headerHeightPx = -1;
                shk.dividerLight = false;
                BlitSurface(hdc, GetOrCreateGroupSurface(shk),
                            g.effectiveRect.left - pad,
                            g.effectiveRect.top - pad + offY, 0, 0,
                            masterAlpha);
            }
        }

        bool lightBg = IsLightColor(g.bgColor);
        SurfaceKey key;
        key.width = w;
        key.height = h;
        key.radiusPx = ScaleDpi(g.cornerRadius, dpi);
        key.bgColor = g.bgColor;
        int effOpacity = g.opacity;
        if (isDropTarget) {
            effOpacity = std::min(255, effOpacity + 28);
        } else if (isDragging) {
            effOpacity = std::min(255, effOpacity + 18);
        } else if (hoverFactor > 0.01f) {
            effOpacity =
                std::min(255, effOpacity + static_cast<int>(10 * hoverFactor));
        }
        key.opacity = static_cast<BYTE>(effOpacity);
        if (isDropTarget) {
            key.borderColor = lightBg ? RGB(0, 103, 192) : RGB(120, 205, 255);
            key.borderOpacity = 220;
            key.borderWidthPx = std::max(2, ScaleDpi(2, dpi));
        } else if (isSelected) {
            key.borderColor = lightBg ? RGB(0, 103, 192) : RGB(115, 200, 255);
            key.borderOpacity = isDragging ? 225 : 185;
            key.borderWidthPx = std::max(2, ScaleDpi(2, dpi));
        } else {
            key.borderColor = g.borderColor;
            int bdA = g.borderOpacity;
            if (isDragging) {
                bdA = std::min(220, bdA + 55);
            } else if (hoverFactor > 0.01f) {
                bdA = std::min(
                    195, bdA + static_cast<int>(32 * hoverFactor));
            }
            key.borderOpacity = static_cast<BYTE>(bdA);
            key.borderWidthPx = std::max(1, ScaleDpi(1, dpi));
        }
        // Minimal clean glass surface (no divider line).
        key.headerHeightPx = 0;
        key.dividerLight = !lightBg;

        Surface surf = GetOrCreateGroupSurface(key);
        BlitSurface(hdc, surf, g.effectiveRect.left, g.effectiveRect.top, 0, 0,
                    masterAlpha);
        if (masterAlpha < 80) {
            return;
        }

        COLORREF textColor = lightBg ? RGB(26, 30, 38) : RGB(240, 243, 248);
        COLORREF mutedColor =
            lightBg ? RGB(86, 92, 106) : RGB(180, 186, 198);

        // Minimal padlock glyph only when the group is locked as one unit.
        if (g.locked) {
            RECT lockRect = g.LockButtonRect(dpi);
            if (lockHovered) {
                SurfaceKey lk;
                lk.width = lockRect.right - lockRect.left;
                lk.height = lockRect.bottom - lockRect.top;
                lk.radiusPx = ScaleDpi(6, dpi);
                lk.bgColor = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);
                lk.opacity = lightBg ? 24 : 30;
                lk.borderColor = lk.bgColor;
                lk.borderOpacity = lightBg ? 18 : 24;
                lk.borderWidthPx = 1;
                lk.headerHeightPx = 0;
                lk.dividerLight = !lightBg;
                BlitSurface(hdc, GetOrCreateGroupSurface(lk), lockRect.left,
                            lockRect.top);
            }
            COLORREF lockCol = lockHovered ? textColor : mutedColor;
            int lcx = (lockRect.left + lockRect.right) / 2;
            int lcy = (lockRect.top + lockRect.bottom) / 2;
            int bodyW = std::max(8, ScaleDpi(10, dpi));
            int bodyH = std::max(6, ScaleDpi(7, dpi));
            int bodyL = lcx - bodyW / 2;
            int bodyT = lcy - ScaleDpi(1, dpi);
            int bodyR = bodyL + bodyW;
            int bodyB = bodyT + bodyH;
            int shackleR = std::max(3, ScaleDpi(3, dpi));
            int penW = std::max(1, ScaleDpi(1, dpi) + (dpi >= 168 ? 1 : 0));

            HPEN sPen = CreatePen(PS_SOLID, penW, lockCol);
            HBRUSH nullBr = static_cast<HBRUSH>(GetStockObject(NULL_BRUSH));
            HGDIOBJ osp = SelectObject(hdc, sPen);
            HGDIOBJ osb = SelectObject(hdc, nullBr);
            Arc(hdc, lcx - shackleR, bodyT - shackleR * 2 + 1,
                lcx + shackleR + 1, bodyT + 2,
                lcx + shackleR + 1, bodyT, lcx - shackleR, bodyT);
            SelectObject(hdc, osp);
            SelectObject(hdc, osb);
            DeleteObject(sPen);

            HBRUSH bBrush = CreateSolidBrush(lockCol);
            HPEN bPen = CreatePen(PS_SOLID, 1, lockCol);
            HGDIOBJ obb = SelectObject(hdc, bBrush);
            HGDIOBJ obp = SelectObject(hdc, bPen);
            RoundRect(hdc, bodyL, bodyT, bodyR, bodyB, ScaleDpi(2, dpi),
                      ScaleDpi(2, dpi));
            SelectObject(hdc, obb);
            SelectObject(hdc, obp);
            DeleteObject(bBrush);
            DeleteObject(bPen);
        }

        // Clean, modern optional group name (no count pill, no 3-dot button).
        if (!isEditing && !g.name.empty()) {
            SetBkMode(hdc, TRANSPARENT);
            RECT titleRect = g.TitleRect(dpi);
            HFONT titleFont =
                CreateCustomFont(-MulDiv(10, dpi, 72), FW_MEDIUM,
                                 g.fontFamily, false, false);
            HGDIOBJ oldFont = titleFont ? SelectObject(hdc, titleFont) : nullptr;

            SetTextColor(hdc, textColor);
            CallRawDrawTextW(hdc, g.name.c_str(),
                             static_cast<int>(g.name.size()), &titleRect,
                             DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                 DT_END_ELLIPSIS | DT_NOPREFIX);

            if (oldFont) {
                SelectObject(hdc, oldFont);
            }
            if (titleFont) {
                DeleteObject(titleFont);
            }
        }

        // Subtle corner resize grip, hidden when locked and smoothly visible on hover.
        if (!g.locked &&
            (isHovered || isDragging || isDropTarget || hoverFactor > 0.08f)) {
            COLORREF gripCol = resizeHovered ? textColor : mutedColor;
            HPEN gripPen = CreatePen(PS_SOLID, std::max(1, ScaleDpi(1, dpi)),
                                     gripCol);
            HGDIOBJ oldPen = SelectObject(hdc, gripPen);
            int radiusPx = ScaleDpi(g.cornerRadius, dpi);
            int arcInset = static_cast<int>(ceilf(radiusPx * 0.30f));
            int pad = std::max(ScaleDpi(6, dpi), arcInset + ScaleDpi(3, dpi));
            int rx = g.effectiveRect.right - pad;
            int ry = g.effectiveRect.bottom - pad;
            int len1 = ScaleDpi(4, dpi);
            int len2 = ScaleDpi(8, dpi);
            MoveToEx(hdc, rx - len1, ry, nullptr);
            LineTo(hdc, rx, ry - len1);
            MoveToEx(hdc, rx - len2, ry, nullptr);
            LineTo(hdc, rx, ry - len2);
            SelectObject(hdc, oldPen);
            DeleteObject(gripPen);
        }
    }

    void PaintPlusButton(HDC hdc, const RECT& rect, int dpi, bool hovered) {
        PlusKey key;
        key.size = rect.right - rect.left;
        key.radiusPx = ScaleDpi(10, dpi);
        key.hovered = hovered;
        Surface surf = GetOrCreatePlusSurface(key);
        BlitSurface(hdc, surf, rect.left, rect.top);
    }

    void PaintPlusTooltip(HDC hdc,
                          const RECT& btnRect,
                          int dpi,
                          const RECT& activeClip) {
        const WCHAR* label = L"New Group";
        HFONT font = CreateFontW(
            -MulDiv(9, dpi, 72), 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        HGDIOBJ oldFont = font ? SelectObject(hdc, font) : nullptr;
        SIZE sz = {};
        GetTextExtentPoint32W(hdc, label, static_cast<int>(wcslen(label)), &sz);
        int padX = ScaleDpi(10, dpi);
        int w = sz.cx + padX * 2;
        int h = ScaleDpi(28, dpi);
        int gap = ScaleDpi(8, dpi);
        int cy = (btnRect.top + btnRect.bottom) / 2;

        bool placeRight = (g_settings.plus_button_corner == 0 ||
                           g_settings.plus_button_corner == 2);
        RECT box = placeRight
                       ? RECT{btnRect.right + gap, cy - h / 2,
                              btnRect.right + gap + w, cy - h / 2 + h}
                       : RECT{btnRect.left - gap - w, cy - h / 2,
                              btnRect.left - gap, cy - h / 2 + h};

        RECT hit = {};
        if (IntersectRect(&hit, &box, &activeClip)) {
            SurfaceKey sk;
            sk.width = box.right - box.left;
            sk.height = box.bottom - box.top;
            sk.radiusPx = ScaleDpi(8, dpi);
            sk.bgColor = RGB(28, 31, 38);
            sk.opacity = 215;
            sk.borderColor = RGB(255, 255, 255);
            sk.borderOpacity = 64;
            sk.borderWidthPx = std::max(1, ScaleDpi(1, dpi));
            sk.headerHeightPx = 0;
            sk.dividerLight = true;
            BlitSurface(hdc, GetOrCreateGroupSurface(sk), box.left, box.top);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(245, 247, 250));
            CallRawDrawTextW(hdc, label, -1, &box,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                 DT_NOPREFIX);
        }

        if (oldFont) {
            SelectObject(hdc, oldFont);
        }
        if (font) {
            DeleteObject(font);
        }
    }

    // ---- Premium macOS-style desktop clock widget renderer ----

    static void DrawSoftTextShadow(HDC hdc,
                                   LPCWSTR text,
                                   int len,
                                   RECT rc,
                                   UINT fmt,
                                   COLORREF shadowCol,
                                   COLORREF mainCol,
                                   int offY) {
        RECT sr = rc;
        OffsetRect(&sr, 0, offY);
        SetTextColor(hdc, shadowCol);
        CallRawDrawTextW(hdc, text, len, &sr, fmt);
        SetTextColor(hdc, mainCol);
        CallRawDrawTextW(hdc, text, len, &rc, fmt);
    }

    void PaintAnalogClockDial(HDC hdc,
                              const RECT& rect,
                              const DesktopClockState& ck,
                              const SYSTEMTIME& st,
                              int dpi,
                              bool lightBg) {
        int size = std::min(rect.right - rect.left, rect.bottom - rect.top);
        if (size <= 16) {
            return;
        }
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = size;
        bmi.bmiHeader.biHeight = -size;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return;
        }
        BYTE* px = static_cast<BYTE*>(bits);
        ZeroMemory(px, static_cast<size_t>(size) * size * 4);

        const float half = size * 0.5f;
        const float dialR = half * 0.80f;
        const float pi = 3.14159265358979323846f;

        // Angles in radians (12 o'clock = -pi/2).
        float secF = static_cast<float>(st.wSecond);
        float minF = static_cast<float>(st.wMinute) + secF / 60.0f;
        float hrF = static_cast<float>(st.wHour % 12) + minF / 60.0f;
        float secAng = (secF / 60.0f) * 2.0f * pi - pi * 0.5f;
        float minAng = (minF / 60.0f) * 2.0f * pi - pi * 0.5f;
        float hrAng = (hrF / 12.0f) * 2.0f * pi - pi * 0.5f;

        auto handEnd = [](float ang, float len) -> std::pair<float, float> {
            return {cosf(ang) * len, sinf(ang) * len};
        };
        auto [hx, hy] = handEnd(hrAng, dialR * 0.54f);
        auto [mx, my] = handEnd(minAng, dialR * 0.78f);
        auto [sx, sy] = handEnd(secAng, dialR * 0.85f);
        auto [stx, sty] = handEnd(secAng + pi, dialR * 0.22f);

        COLORREF autoHandCol =
            (!ck.showBackground || ck.style == ClockStyle::MinimalFloating)
                ? RGB(248, 250, 255)
                : (lightBg ? RGB(20, 22, 28) : RGB(246, 248, 252));
        COLORREF effHandCol =
            ck.useCustomTextColor ? ck.textColor : autoHandCol;
        const BYTE handR = GetRValue(effHandCol);
        const BYTE handG = GetGValue(effHandCol);
        const BYTE handB = GetBValue(effHandCol);
        const BYTE tickR = ck.useCustomTextColor ? handR
                                                 : (lightBg && ck.showBackground
                                                        ? 32
                                                        : 235);
        const BYTE tickG = ck.useCustomTextColor ? handG
                                                 : (lightBg && ck.showBackground
                                                        ? 36
                                                        : 240);
        const BYTE tickB = ck.useCustomTextColor ? handB
                                                 : (lightBg && ck.showBackground
                                                        ? 44
                                                        : 248);
        const BYTE accentR = GetRValue(ck.accentColor);
        const BYTE accentG = GetGValue(ck.accentColor);
        const BYTE accentB = GetBValue(ck.accentColor);

        // Precompute 60 precision watch ticks (bold cardinal, crisp hour, delicate minute).
        struct Seg { float ax, ay, bx, by, w, a; };
        Seg ticks[60];
        for (int i = 0; i < 60; i++) {
            float a = (i / 60.0f) * 2.0f * pi - pi * 0.5f;
            bool isHour = (i % 5 == 0);
            bool cardinal = (i % 15 == 0);
            float rIn = dialR * (cardinal ? 0.77f : (isHour ? 0.83f : 0.90f));
            float rOut = dialR * 0.945f;
            ticks[i] = {cosf(a) * rIn, sinf(a) * rIn, cosf(a) * rOut,
                        sinf(a) * rOut,
                        cardinal ? std::max(1.4f, size * 0.014f)
                                 : (isHour ? std::max(0.95f, size * 0.0095f)
                                           : std::max(0.45f, size * 0.0042f)),
                        cardinal ? 0.92f : (isHour ? 0.58f : 0.22f)};
        }

        const float hrW = std::max(2.2f, size * 0.023f);
        const float minW = std::max(1.5f, size * 0.015f);
        const float secW = std::max(0.8f, size * 0.0075f);
        const float capR = std::max(2.8f, size * 0.032f);
        const float pinR = std::max(1.2f, size * 0.013f);
        const float shOffX = std::max(1.0f, size * 0.008f);
        const float shOffY = std::max(1.5f, size * 0.014f);

        for (int y = 0; y < size; y++) {
            float fy = (y + 0.5f) - half;
            for (int x = 0; x < size; x++) {
                float fx = (x + 0.5f) - half;
                float dist = sqrtf(fx * fx + fy * fy);
                if (dist > dialR + 2.0f) {
                    continue;
                }
                BYTE* p = px + (static_cast<size_t>(y) * size + x) * 4;

                // Subtle concave porcelain/metallic dial face + double bezel ring.
                float faceCov = std::clamp(0.5f - (dist - dialR), 0.0f, 1.0f);
                float radialShade = (dist / dialR) * (dist / dialR);
                float faceA = (lightBg ? 0.035f : 0.045f) + radialShade * 0.035f;
                BlendPremulPixel(p, lightBg ? 0 : 255, lightBg ? 0 : 255,
                                 lightBg ? 0 : 255, faceCov * faceA);
                float outerRing =
                    faceCov * std::clamp(dist - dialR + 1.5f, 0.0f, 1.0f);
                BlendPremulPixel(p, tickR, tickG, tickB, outerRing * 0.18f);
                float innerRingD = fabsf(dist - dialR * 0.72f) - 0.45f;
                if (innerRingD < 0.8f) {
                    float ic = std::clamp(0.5f - innerRingD, 0.0f, 1.0f);
                    BlendPremulPixel(p, tickR, tickG, tickB, ic * 0.07f);
                }

                // 60 watch ticks.
                if (dist > dialR * 0.73f) {
                    for (int i = 0; i < 60; i++) {
                        float dt = SdSegment(fx, fy, ticks[i].ax, ticks[i].ay,
                                             ticks[i].bx, ticks[i].by) -
                                   ticks[i].w;
                        if (dt < 0.8f) {
                            float cov = std::clamp(0.5f - dt, 0.0f, 1.0f);
                            BlendPremulPixel(p, tickR, tickG, tickB,
                                             cov * ticks[i].a);
                        }
                    }
                }

                // Soft floating drop shadow directly under the hands.
                float dhSh = SdSegment(fx - shOffX, fy - shOffY, 0.0f, 0.0f, hx,
                                       hy) -
                             (hrW + 0.6f);
                if (dhSh < 1.2f) {
                    BlendPremulPixel(p, 0, 0, 0,
                                     std::clamp(0.5f - dhSh, 0.0f, 1.0f) *
                                         (lightBg ? 0.14f : 0.30f));
                }
                float dmSh = SdSegment(fx - shOffX, fy - shOffY, 0.0f, 0.0f, mx,
                                       my) -
                             (minW + 0.6f);
                if (dmSh < 1.2f) {
                    BlendPremulPixel(p, 0, 0, 0,
                                     std::clamp(0.5f - dmSh, 0.0f, 1.0f) *
                                         (lightBg ? 0.12f : 0.28f));
                }

                // Crisp hour & minute hands.
                float dh = SdSegment(fx, fy, 0.0f, 0.0f, hx, hy) - hrW;
                if (dh < 1.0f) {
                    float cov = std::clamp(0.5f - dh, 0.0f, 1.0f);
                    BlendPremulPixel(p, handR, handG, handB, cov * 0.97f);
                }
                float dm = SdSegment(fx, fy, 0.0f, 0.0f, mx, my) - minW;
                if (dm < 1.0f) {
                    float cov = std::clamp(0.5f - dm, 0.0f, 1.0f);
                    BlendPremulPixel(p, handR, handG, handB, cov * 0.99f);
                }

                // Sweeping second hand + counterweight.
                float ds = SdSegment(fx, fy, stx, sty, sx, sy) - secW;
                if (ds < 1.0f) {
                    float cov = std::clamp(0.5f - ds, 0.0f, 1.0f);
                    BlendPremulPixel(p, accentR, accentG, accentB, cov);
                }

                // Center metallic jewel cap & pin.
                float dCap = dist - capR;
                if (dCap < 1.0f) {
                    float cov = std::clamp(0.5f - dCap, 0.0f, 1.0f);
                    BlendPremulPixel(p, accentR, accentG, accentB, cov);
                }
                float dPin = dist - pinR;
                if (dPin < 1.0f) {
                    float cov = std::clamp(0.5f - dPin, 0.0f, 1.0f);
                    BlendPremulPixel(p, lightBg ? 245 : 22, lightBg ? 247 : 25,
                                     lightBg ? 250 : 32, cov);
                }
            }
        }

        // Draw day/date label on the dial face BEFORE blitting hands so the
        // hands glide cleanly over the printed date like a real watch dial.
        if (ck.showDate) {
            WCHAR dayBuf[32] = {};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd d", dayBuf,
                            ARRAYSIZE(dayBuf), nullptr);
            CharUpperW(dayBuf);
            HFONT f = CreateClockFont(
                -MulDiv(static_cast<int>(8 * ck.SizeScale() + 0.5f), dpi, 72),
                FW_SEMIBOLD, ck.fontFamily);
            HGDIOBJ of = f ? SelectObject(hdc, f) : nullptr;
            int cy = rect.top + static_cast<int>(size * 0.67f);
            RECT dr = {rect.left, cy - ScaleDpi(9, dpi), rect.right,
                       cy + ScaleDpi(9, dpi)};
            SetBkMode(hdc, TRANSPARENT);
            COLORREF autoDateCol =
                (!ck.showBackground)
                    ? RGB(224, 230, 242)
                    : (lightBg ? RGB(82, 88, 102) : RGB(192, 198, 212));
            SetTextColor(hdc,
                         ck.useCustomDateColor ? ck.dateColor : autoDateCol);
            CallRawDrawTextW(hdc, dayBuf, -1, &dr,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                 DT_NOPREFIX);
            if (of) SelectObject(hdc, of);
            if (f) DeleteObject(f);
        }

        Surface s{dib, size, size};
        BlitSurface(hdc, s, rect.left + (rect.right - rect.left - size) / 2,
                    rect.top + (rect.bottom - rect.top - size) / 2);
        DeleteObject(dib);
    }

    void PaintClockWidget(HDC hdc,
                          HWND listView,
                          const DesktopGroupManager& manager,
                          int dpi,
                          const RECT& activeClip) {
        const DesktopClockState& ck = manager.m_clock;
        RECT rect = manager.GetClockRect(listView, dpi);
        RECT bound = rect;
        InflateRect(&bound, ScaleDpi(12, dpi), ScaleDpi(12, dpi));
        RECT inter = {};
        if (!IntersectRect(&inter, &bound, &activeClip)) {
            return;
        }

        int w = rect.right - rect.left;
        int h = rect.bottom - rect.top;
        if (w <= 0 || h <= 0) {
            return;
        }

        bool lightBg = IsLightColor(ck.bgColor);
        bool isFloating =
            (ck.style == ClockStyle::MinimalFloating) || !ck.showBackground;

        if (!isFloating && ck.opacity > 0) {
            // Dual-layer optical shadow (contact + ambient) matching groups.
            for (int l = 0; l < 2; l++) {
                int pad = manager.m_clockDragging
                              ? ScaleDpi(l == 0 ? 14 : 5, dpi)
                              : ScaleDpi(l == 0 ? 9 : 2, dpi);
                int offY = manager.m_clockDragging
                               ? ScaleDpi(l == 0 ? 7 : 2, dpi)
                               : ScaleDpi(l == 0 ? 4 : 1, dpi);
                BYTE shA = manager.m_clockDragging
                               ? static_cast<BYTE>(l == 0 ? 34 : 42)
                               : static_cast<BYTE>(l == 0 ? 20 : 26);
                SurfaceKey shk;
                shk.width = w + pad * 2;
                shk.height = h + pad * 2;
                shk.radiusPx = ScaleDpi(ck.cornerRadius, dpi) + pad / 2;
                shk.bgColor = RGB(0, 0, 0);
                shk.opacity = shA;
                shk.borderColor = RGB(0, 0, 0);
                shk.borderOpacity = 0;
                shk.borderWidthPx = 0;
                shk.headerHeightPx = -1;
                shk.dividerLight = false;
                BlitSurface(hdc, GetOrCreateGroupSurface(shk), rect.left - pad,
                            rect.top - pad + offY);
            }

            // Frosted rounded squircle card with top specular bevel.
            SurfaceKey sk;
            sk.width = w;
            sk.height = h;
            sk.radiusPx = ScaleDpi(ck.cornerRadius, dpi);
            sk.bgColor = ck.bgColor;
            int op = ck.opacity;
            if (manager.m_clockDragging) {
                op = std::min(255, op + 20);
            } else if (manager.m_clockHovered) {
                op = std::min(255, op + 10);
            }
            sk.opacity = static_cast<BYTE>(op);
            sk.borderColor = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);
            sk.borderOpacity = static_cast<BYTE>(
                manager.m_clockDragging
                    ? 125
                    : (manager.m_clockHovered ? 88 : (lightBg ? 38 : 54)));
            sk.borderWidthPx = std::max(1, ScaleDpi(1, dpi));
            sk.headerHeightPx = 0;
            sk.dividerLight = !lightBg;
            BlitSurface(hdc, GetOrCreateGroupSurface(sk), rect.left, rect.top);
        } else if (manager.m_clockHovered || manager.m_clockDragging) {
            // Subtle hover frame only when moving/hovering floating clock.
            SurfaceKey fk;
            fk.width = w;
            fk.height = h;
            fk.radiusPx = ScaleDpi(18, dpi);
            fk.bgColor = RGB(255, 255, 255);
            fk.opacity = manager.m_clockDragging ? 22 : 12;
            fk.borderColor = RGB(255, 255, 255);
            fk.borderOpacity = manager.m_clockDragging ? 90 : 48;
            fk.borderWidthPx = 1;
            fk.headerHeightPx = -1;
            fk.dividerLight = true;
            BlitSurface(hdc, GetOrCreateGroupSurface(fk), rect.left, rect.top);
        }

        SYSTEMTIME st = {};
        GetLocalTime(&st);

        if (ck.style == ClockStyle::AnalogGlass) {
            PaintAnalogClockDial(hdc, rect, ck, st, dpi, lightBg);
        } else {
            // Digital Glass / Minimal Floating typography.
            int dispHour = ck.is24Hour ? st.wHour : (st.wHour % 12);
            if (!ck.is24Hour && dispHour == 0) {
                dispHour = 12;
            }
            WCHAR timeBuf[32] = {};
            if (ck.showSeconds) {
                swprintf_s(timeBuf,
                           ck.is24Hour ? L"%02u:%02u:%02u" : L"%u:%02u:%02u",
                           dispHour, st.wMinute, st.wSecond);
            } else {
                swprintf_s(timeBuf, ck.is24Hour ? L"%02u:%02u" : L"%u:%02u",
                           dispHour, st.wMinute);
            }
            const WCHAR* ampm =
                ck.is24Hour ? L"" : (st.wHour >= 12 ? L"PM" : L"AM");

            WCHAR dateBuf[64] = {};
            if (ck.showDate) {
                GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st,
                                L"dddd, MMMM d", dateBuf, ARRAYSIZE(dateBuf),
                                nullptr);
                CharUpperW(dateBuf);
            }

            float s = ck.SizeScale();
            COLORREF autoFg = isFloating
                                  ? RGB(250, 251, 255)
                                  : (lightBg ? RGB(18, 20, 26)
                                             : RGB(246, 248, 252));
            COLORREF fg = ck.useCustomTextColor ? ck.textColor : autoFg;
            COLORREF autoMuted = isFloating
                                     ? RGB(224, 230, 242)
                                     : (lightBg ? RGB(82, 88, 102)
                                                : RGB(186, 194, 208));
            COLORREF muted = ck.useCustomDateColor ? ck.dateColor : autoMuted;
            COLORREF shadowCol =
                isFloating ? RGB(12, 16, 24)
                           : (lightBg ? RGB(230, 234, 242) : RGB(10, 12, 18));
            int shOff =
                ck.showTextShadow ? (isFloating ? ScaleDpi(2, dpi) : 1) : 0;

            SetBkMode(hdc, TRANSPARENT);
            int timePt =
                static_cast<int>((ck.showSeconds ? 36 : 46) * s + 0.5f);
            int timeHeightPx = -MulDiv(timePt, dpi, 72);
            int effWeight = std::clamp(ck.fontWeight, 100, 900);
            HFONT timeFont =
                CreateClockFont(timeHeightPx, effWeight, ck.fontFamily);
            HGDIOBJ oldFont = timeFont ? SelectObject(hdc, timeFont) : nullptr;

            int timeLen = static_cast<int>(wcslen(timeBuf));
            InkMetrics tInk = MeasureTextInkBounds(
                timeFont, ck.fontFamily, effWeight, timeHeightPx, timeBuf,
                timeLen);

            HFONT ampmFont = nullptr;
            InkMetrics aInk;
            int ampmWeight = std::max(FW_MEDIUM, effWeight);
            int ampmHeightPx =
                -MulDiv(static_cast<int>(12 * s + 0.5f), dpi, 72);
            if (!ck.is24Hour) {
                ampmFont =
                    CreateClockFont(ampmHeightPx, ampmWeight, ck.fontFamily);
                if (ampmFont) {
                    aInk = MeasureTextInkBounds(ampmFont, ck.fontFamily,
                                                ampmWeight, ampmHeightPx, ampm,
                                                2);
                }
            }

            HFONT dateFont = nullptr;
            InkMetrics dInk;
            int dateLen = static_cast<int>(wcslen(dateBuf));
            int dateHeightPx = -MulDiv(
                static_cast<int>(std::max(7.0f, 9.5f * s) + 0.5f), dpi, 72);
            if (ck.showDate && dateLen > 0) {
                dateFont =
                    CreateClockFont(dateHeightPx, FW_SEMIBOLD, ck.fontFamily);
                if (dateFont) {
                    dInk = MeasureTextInkBounds(dateFont, ck.fontFamily,
                                                FW_SEMIBOLD, dateHeightPx,
                                                dateBuf, dateLen);
                }
            }

            // Center the clock digits dead-center above the date using actual
            // visible ink bounds, with AM/PM tucked snugly to the right of the
            // digits and optically aligned to the digits' top edge.
            int clockCx = (rect.left + rect.right) / 2;
            int timeInkH = std::max(1, static_cast<int>(tInk.ink.bottom -
                                                        tInk.ink.top));
            int dateInkW = (ck.showDate && dateLen > 0)
                               ? std::max(0, static_cast<int>(dInk.ink.right -
                                                              dInk.ink.left))
                               : 0;
            int dateInkH = (ck.showDate && dateLen > 0)
                               ? std::max(1, static_cast<int>(dInk.ink.bottom -
                                                              dInk.ink.top))
                               : 0;

            int edgePad = isFloating ? ScaleDpi(8, dpi) : ScaleDpi(12, dpi);
            int timeDrawX =
                clockCx - (static_cast<int>(tInk.ink.left + tInk.ink.right)) / 2;
            int ampmVisualGap =
                (!ck.is24Hour)
                    ? ScaleDpi(std::max(4, static_cast<int>(6 * s + 0.5f)), dpi)
                    : 0;
            int ampmDrawX =
                (timeDrawX + tInk.ink.right) + ampmVisualGap - aInk.ink.left;

            if (!ck.is24Hour && ampmFont) {
                int apInkRight = ampmDrawX + aInk.ink.right;
                int limitR = rect.right - edgePad;
                if (apInkRight > limitR) {
                    int shift = apInkRight - limitR;
                    int maxShift = std::max(
                        0, (timeDrawX + static_cast<int>(tInk.ink.left)) -
                               (static_cast<int>(rect.left) + edgePad));
                    shift = std::min(shift, maxShift);
                    timeDrawX -= shift;
                    ampmDrawX -= shift;
                }
            }

            int rowGap = (ck.showDate && dateLen > 0)
                             ? ScaleDpi(
                                   std::max(6, static_cast<int>(10 * s + 0.5f)),
                                   dpi)
                             : 0;
            int totalH = timeInkH + rowGap + dateInkH;
            int stackTop = std::max(static_cast<int>(rect.top) + ScaleDpi(4, dpi),
                                    static_cast<int>(rect.top) +
                                        (h - totalH) / 2);

            int timeDrawY = stackTop - tInk.ink.top;
            RECT timeRc = {timeDrawX, timeDrawY,
                           timeDrawX + std::max(tInk.advanceW,
                                                static_cast<int>(tInk.ink.right)) +
                               ScaleDpi(12, dpi),
                           timeDrawY + std::max(tInk.lineH,
                                                static_cast<int>(tInk.ink.bottom)) +
                               ScaleDpi(6, dpi)};
            if (timeFont) SelectObject(hdc, timeFont);
            if (shOff > 0) {
                DrawSoftTextShadow(hdc, timeBuf, timeLen, timeRc,
                                   DT_SINGLELINE | DT_LEFT | DT_TOP |
                                       DT_NOPREFIX | DT_NOCLIP,
                                   shadowCol, fg, shOff);
            } else {
                SetTextColor(hdc, fg);
                CallRawDrawTextW(hdc, timeBuf, timeLen, &timeRc,
                                 DT_SINGLELINE | DT_LEFT | DT_TOP |
                                     DT_NOPREFIX | DT_NOCLIP);
            }

            if (!ck.is24Hour && ampmFont) {
                SelectObject(hdc, ampmFont);
                int ampmDrawY = stackTop - aInk.ink.top +
                                ScaleDpi(static_cast<int>(1 * s + 0.5f), dpi);
                RECT apRc = {ampmDrawX, ampmDrawY,
                             ampmDrawX +
                                 std::max(aInk.advanceW,
                                          static_cast<int>(aInk.ink.right)) +
                                 ScaleDpi(10, dpi),
                             ampmDrawY +
                                 std::max(aInk.lineH,
                                          static_cast<int>(aInk.ink.bottom)) +
                                 ScaleDpi(6, dpi)};
                if (shOff > 0) {
                    DrawSoftTextShadow(hdc, ampm, 2, apRc,
                                       DT_SINGLELINE | DT_LEFT | DT_TOP |
                                           DT_NOPREFIX | DT_NOCLIP,
                                       shadowCol, ck.accentColor, 1);
                } else {
                    SetTextColor(hdc, ck.accentColor);
                    CallRawDrawTextW(hdc, ampm, 2, &apRc,
                                     DT_SINGLELINE | DT_LEFT | DT_TOP |
                                         DT_NOPREFIX | DT_NOCLIP);
                }
            }

            if (ck.showDate && dateLen > 0 && dateFont) {
                SelectObject(hdc, dateFont);
                int dateDrawY = (stackTop + timeInkH + rowGap) - dInk.ink.top;
                bool fitsExact = (dateInkW <= w - 2 * edgePad);
                if (fitsExact) {
                    int dateDrawX =
                        clockCx -
                        (static_cast<int>(dInk.ink.left + dInk.ink.right)) / 2;
                    RECT dr = {
                        dateDrawX, dateDrawY,
                        dateDrawX +
                            std::max(dInk.advanceW,
                                     static_cast<int>(dInk.ink.right)) +
                            ScaleDpi(10, dpi),
                        dateDrawY +
                            std::max(dInk.lineH,
                                     static_cast<int>(dInk.ink.bottom)) +
                            ScaleDpi(6, dpi)};
                    if (shOff > 0) {
                        DrawSoftTextShadow(hdc, dateBuf, dateLen, dr,
                                           DT_SINGLELINE | DT_LEFT | DT_TOP |
                                               DT_NOPREFIX | DT_NOCLIP,
                                           shadowCol, muted, 1);
                    } else {
                        SetTextColor(hdc, muted);
                        CallRawDrawTextW(hdc, dateBuf, dateLen, &dr,
                                         DT_SINGLELINE | DT_LEFT | DT_TOP |
                                             DT_NOPREFIX | DT_NOCLIP);
                    }
                } else {
                    RECT dr = {rect.left + edgePad, dateDrawY,
                               rect.right - edgePad,
                               dateDrawY +
                                   std::max(dInk.lineH,
                                            static_cast<int>(dInk.ink.bottom)) +
                                   ScaleDpi(6, dpi)};
                    if (shOff > 0) {
                        DrawSoftTextShadow(hdc, dateBuf, dateLen, dr,
                                           DT_SINGLELINE | DT_CENTER | DT_TOP |
                                               DT_END_ELLIPSIS | DT_NOPREFIX,
                                           shadowCol, muted, 1);
                    } else {
                        SetTextColor(hdc, muted);
                        CallRawDrawTextW(hdc, dateBuf, dateLen, &dr,
                                         DT_SINGLELINE | DT_CENTER | DT_TOP |
                                             DT_END_ELLIPSIS | DT_NOPREFIX);
                    }
                }
            }

            if (oldFont) {
                SelectObject(hdc, oldFont);
            }
            if (timeFont) {
                DeleteObject(timeFont);
            }
            if (ampmFont) {
                DeleteObject(ampmFont);
            }
            if (dateFont) {
                DeleteObject(dateFont);
            }
        }

        // Corner resize grip (matches groups) + live scale pill while resizing.
        if (!ck.locked && (manager.m_clockHovered || manager.m_clockDragging ||
                           manager.m_clockResizing)) {
            bool activeResize = manager.m_clockResizing ||
                                IsClockResizePart(manager.m_clockHoverPart);
            bool lightGrip = !isFloating && lightBg;
            COLORREF gripCol =
                activeResize
                    ? (lightGrip ? RGB(18, 22, 30) : RGB(255, 255, 255))
                    : (lightGrip ? RGB(90, 96, 110) : RGB(196, 204, 218));
            int effRad = isFloating ? ScaleDpi(18, dpi)
                                    : ScaleDpi(ck.cornerRadius, dpi);
            int arcInset = static_cast<int>(ceilf(effRad * 0.30f));
            int pad = std::max(ScaleDpi(6, dpi), arcInset + ScaleDpi(3, dpi));
            if (pad * 2 < std::min(w, h)) {
                HPEN gripPen = CreatePen(PS_SOLID, std::max(1, ScaleDpi(1, dpi)),
                                         gripCol);
                HGDIOBJ oldPen = SelectObject(hdc, gripPen);
                int rx = rect.right - pad;
                int ry = rect.bottom - pad;
                int len1 = ScaleDpi(4, dpi);
                int len2 = ScaleDpi(8, dpi);
                MoveToEx(hdc, rx - len1, ry, nullptr);
                LineTo(hdc, rx, ry - len1);
                MoveToEx(hdc, rx - len2, ry, nullptr);
                LineTo(hdc, rx, ry - len2);
                SelectObject(hdc, oldPen);
                DeleteObject(gripPen);
            }

            if (manager.m_clockResizing && w >= ScaleDpi(72, dpi)) {
                WCHAR pctBuf[16] = {};
                swprintf_s(pctBuf, L"%d%%", ck.fontScalePct);
                HFONT pctFont =
                    CreateUiFont(-MulDiv(8, dpi, 72), FW_SEMIBOLD, true);
                HGDIOBJ oldPf = pctFont ? SelectObject(hdc, pctFont) : nullptr;
                SIZE ps = {};
                GetTextExtentPoint32W(hdc, pctBuf,
                                      static_cast<int>(wcslen(pctBuf)), &ps);
                int bw = ps.cx + ScaleDpi(12, dpi);
                int bh = ps.cy + ScaleDpi(4, dpi);
                int bx = (rect.left + rect.right - bw) / 2;
                int by = rect.bottom + ScaleDpi(5, dpi);
                SurfaceKey bk;
                bk.width = bw;
                bk.height = bh;
                bk.radiusPx = bh / 2;
                bk.bgColor = RGB(14, 17, 24);
                bk.opacity = 200;
                bk.borderColor = RGB(255, 255, 255);
                bk.borderOpacity = 65;
                bk.borderWidthPx = 1;
                bk.headerHeightPx = -1;
                bk.dividerLight = true;
                BlitSurface(hdc, GetOrCreateGroupSurface(bk), bx, by);
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(244, 247, 252));
                RECT br = {bx, by, bx + bw, by + bh};
                CallRawDrawTextW(hdc, pctBuf, -1, &br,
                                 DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                     DT_NOPREFIX);
                if (oldPf) SelectObject(hdc, oldPf);
                if (pctFont) DeleteObject(pctFont);
            }
        }
    }

    // ---- Shared card frame, grip & SDF arc helpers for companion widgets ----

    void PaintWidgetCardFrame(HDC hdc,
                              const RECT& rect,
                              bool showBg,
                              COLORREF bgColor,
                              BYTE opacity,
                              int radius96,
                              bool hovered,
                              bool dragging,
                              int dpi) {
        int w = rect.right - rect.left;
        int h = rect.bottom - rect.top;
        if (w <= 0 || h <= 0) return;
        bool lightBg = IsLightColor(bgColor);
        if (showBg && opacity > 0) {
            // Dual-layer optical shadow (contact + diffused ambient).
            for (int l = 0; l < 2; l++) {
                int pad = dragging ? ScaleDpi(l == 0 ? 13 : 5, dpi)
                                   : ScaleDpi(l == 0 ? 8 : 2, dpi);
                int offY = dragging ? ScaleDpi(l == 0 ? 6 : 2, dpi)
                                    : ScaleDpi(l == 0 ? 4 : 1, dpi);
                BYTE shA = dragging ? static_cast<BYTE>(l == 0 ? 32 : 40)
                                    : static_cast<BYTE>(l == 0 ? 18 : 24);
                SurfaceKey shk;
                shk.width = w + pad * 2;
                shk.height = h + pad * 2;
                shk.radiusPx = ScaleDpi(radius96, dpi) + pad / 2;
                shk.bgColor = RGB(0, 0, 0);
                shk.opacity = shA;
                shk.borderColor = RGB(0, 0, 0);
                shk.borderOpacity = 0;
                shk.borderWidthPx = 0;
                shk.headerHeightPx = -1;
                shk.dividerLight = false;
                BlitSurface(hdc, GetOrCreateGroupSurface(shk), rect.left - pad,
                            rect.top - pad + offY);
            }

            SurfaceKey sk;
            sk.width = w;
            sk.height = h;
            sk.radiusPx = ScaleDpi(radius96, dpi);
            sk.bgColor = bgColor;
            int op = opacity;
            if (dragging) op = std::min(255, op + 20);
            else if (hovered) op = std::min(255, op + 10);
            sk.opacity = static_cast<BYTE>(op);
            sk.borderColor = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);
            sk.borderOpacity = static_cast<BYTE>(
                dragging ? 120 : (hovered ? 85 : (lightBg ? 36 : 50)));
            sk.borderWidthPx = std::max(1, ScaleDpi(1, dpi));
            sk.headerHeightPx = 0;
            sk.dividerLight = !lightBg;
            BlitSurface(hdc, GetOrCreateGroupSurface(sk), rect.left, rect.top);
        } else if (hovered || dragging) {
            SurfaceKey fk;
            fk.width = w;
            fk.height = h;
            fk.radiusPx = ScaleDpi(14, dpi);
            fk.bgColor = RGB(255, 255, 255);
            fk.opacity = dragging ? 20 : 11;
            fk.borderColor = RGB(255, 255, 255);
            fk.borderOpacity = dragging ? 86 : 46;
            fk.borderWidthPx = 1;
            fk.headerHeightPx = -1;
            fk.dividerLight = true;
            BlitSurface(hdc, GetOrCreateGroupSurface(fk), rect.left, rect.top);
        }
    }

    void PaintWidgetGrip(HDC hdc,
                         const RECT& rect,
                         int radius96,
                         bool showBg,
                         COLORREF bgColor,
                         bool hovered,
                         bool dragging,
                         bool resizing,
                         bool activeResize,
                         int scalePct,
                         int dpi) {
        if (!hovered && !dragging && !resizing) return;
        int w = rect.right - rect.left;
        int h = rect.bottom - rect.top;
        bool lightGrip = showBg && IsLightColor(bgColor);
        COLORREF gripCol =
            activeResize ? (lightGrip ? RGB(18, 22, 30) : RGB(255, 255, 255))
                         : (lightGrip ? RGB(90, 96, 110) : RGB(196, 204, 218));
        int effRad = showBg ? ScaleDpi(radius96, dpi) : ScaleDpi(14, dpi);
        int pad = std::max(ScaleDpi(6, dpi),
                           static_cast<int>(ceilf(effRad * 0.30f)) +
                               ScaleDpi(3, dpi));
        if (pad * 2 < std::min(w, h)) {
            HPEN p = CreatePen(PS_SOLID, std::max(1, ScaleDpi(1, dpi)), gripCol);
            HGDIOBJ op = SelectObject(hdc, p);
            int rx = rect.right - pad;
            int ry = rect.bottom - pad;
            int l1 = ScaleDpi(4, dpi), l2 = ScaleDpi(7, dpi);
            MoveToEx(hdc, rx - l1, ry, nullptr);
            LineTo(hdc, rx, ry - l1);
            MoveToEx(hdc, rx - l2, ry, nullptr);
            LineTo(hdc, rx, ry - l2);
            SelectObject(hdc, op);
            DeleteObject(p);
        }
        if (resizing && scalePct > 0 && w >= ScaleDpi(72, dpi)) {
            WCHAR pctBuf[16] = {};
            swprintf_s(pctBuf, L"%d%%", scalePct);
            HFONT pf = CreateUiFont(-MulDiv(8, dpi, 72), FW_SEMIBOLD, true);
            HGDIOBJ opf = pf ? SelectObject(hdc, pf) : nullptr;
            SIZE ps = {};
            GetTextExtentPoint32W(hdc, pctBuf,
                                  static_cast<int>(wcslen(pctBuf)), &ps);
            int bw = ps.cx + ScaleDpi(10, dpi);
            int bh = ps.cy + ScaleDpi(3, dpi);
            int bx = rect.left + ScaleDpi(8, dpi);
            int by = rect.bottom - bh - ScaleDpi(6, dpi);
            SurfaceKey bk;
            bk.width = bw; bk.height = bh; bk.radiusPx = bh / 2;
            bk.bgColor = RGB(14, 17, 24); bk.opacity = 200;
            bk.borderColor = RGB(255, 255, 255); bk.borderOpacity = 65;
            bk.borderWidthPx = 1; bk.headerHeightPx = -1; bk.dividerLight = true;
            BlitSurface(hdc, GetOrCreateGroupSurface(bk), bx, by);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(244, 247, 252));
            RECT br = {bx, by, bx + bw, by + bh};
            CallRawDrawTextW(hdc, pctBuf, -1, &br,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
            if (opf) SelectObject(hdc, opf);
            if (pf) DeleteObject(pf);
        }
    }

    static void DrawSpacedWordsW(HDC hdc,
                                 const wchar_t* text,
                                 const RECT& rc,
                                 int extraWordGapPx,
                                 int extraCharGapPx) {
        if (!text || !text[0]) return;
        // Preserve native cursive shaping for Arabic/RTL text.
        for (const wchar_t* p = text; *p; p++) {
            if (*p >= 0x0600 && *p <= 0x06FF) {
                RECT tmp = rc;
                CallRawDrawTextW(hdc, text, -1, &tmp,
                                 DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                     DT_END_ELLIPSIS | DT_NOPREFIX);
                return;
            }
        }
        int x = rc.left;
        int maxR = rc.right;
        const wchar_t* p = text;
        SIZE spaceSz = {};
        GetTextExtentPoint32W(hdc, L" ", 1, &spaceSz);
        int wordGap = std::max(4, static_cast<int>(spaceSz.cx) + extraWordGapPx);
        while (*p && x < maxR) {
            while (*p == L' ') {
                x += wordGap;
                p++;
            }
            if (!*p || x >= maxR) break;
            const wchar_t* start = p;
            while (*p && *p != L' ') p++;
            int len = static_cast<int>(p - start);
            SIZE ws = {};
            GetTextExtentPoint32W(hdc, start, len, &ws);
            if (extraCharGapPx <= 0) {
                RECT wr = {x, rc.top, maxR, rc.bottom};
                CallRawDrawTextW(hdc, start, len, &wr,
                                 DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                     DT_END_ELLIPSIS | DT_NOPREFIX);
                x += ws.cx;
            } else {
                for (int i = 0; i < len && x < maxR; i++) {
                    SIZE cs = {};
                    GetTextExtentPoint32W(hdc, start + i, 1, &cs);
                    RECT cr = {x, rc.top, maxR, rc.bottom};
                    CallRawDrawTextW(hdc, start + i, 1, &cr,
                                     DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                         DT_NOPREFIX);
                    x += cs.cx + (i + 1 < len ? extraCharGapPx : 0);
                }
            }
        }
    }

    static COLORREF DarkenColor(COLORREF c, float factor) {
        return RGB(static_cast<int>(GetRValue(c) * factor),
                   static_cast<int>(GetGValue(c) * factor),
                   static_cast<int>(GetBValue(c) * factor));
    }

    static void PaintSdfRing(HDC hdc,
                             int cx,
                             int cy,
                             int outerR,
                             float thickness,
                             int pct,
                             COLORREF trackCol,
                             BYTE trackAlpha,
                             COLORREF fillStart,
                             COLORREF fillEnd = CLR_INVALID,
                             bool lightBg = false) {
        if (fillEnd == CLR_INVALID) fillEnd = fillStart;
        int pad = 6;
        int dim = outerR * 2 + pad * 2;
        if (dim <= 12) return;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = dim;
        bmi.bmiHeader.biHeight = -dim;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return;
        }
        BYTE* px = static_cast<BYTE*>(bits);
        memset(px, 0, static_cast<size_t>(dim) * dim * 4);
        float half = dim * 0.5f;
        float midR = outerR - thickness * 0.5f;
        float halfT = thickness * 0.5f;
        float innerDiscR = outerR - thickness - 1.5f;
        float frac = std::clamp(pct, 0, 100) / 100.0f;
        const float kTwoPi = 6.2831853f;
        float endAngle = frac * kTwoPi;
        float capStartX = 0.0f, capStartY = -midR;
        float capEndX = sinf(endAngle) * midR;
        float capEndY = -cosf(endAngle) * midR;

        BYTE tR = GetRValue(trackCol), tG = GetGValue(trackCol),
             tB = GetBValue(trackCol);
        float sR = GetRValue(fillStart), sG = GetGValue(fillStart),
              sB = GetBValue(fillStart);
        float eR = GetRValue(fillEnd), eG = GetGValue(fillEnd),
              eB = GetBValue(fillEnd);
        float trA = trackAlpha / 255.0f;

        for (int y = 0; y < dim; y++) {
            float fy = (y + 0.5f) - half;
            BYTE* row = px + static_cast<size_t>(y) * dim * 4;
            for (int x = 0; x < dim; x++) {
                float fx = (x + 0.5f) - half;
                float dist = sqrtf(fx * fx + fy * fy);
                BYTE* p = row + x * 4;

                // Subtle modern inner glass disc inside the complication dial.
                if (innerDiscR > 4.0f && dist < innerDiscR + 1.0f) {
                    float dCov = std::clamp(0.5f - (dist - innerDiscR), 0.0f, 1.0f);
                    if (dCov > 0.001f) {
                        float ny = std::clamp((fy + innerDiscR) / (innerDiscR * 2.0f), 0.0f, 1.0f);
                        if (lightBg) {
                            BlendPremulPixel(p, 255, 255, 255,
                                             dCov * (0.56f - 0.18f * ny));
                        } else {
                            BlendPremulPixel(p, 255, 255, 255,
                                             dCov * (0.08f - 0.03f * ny));
                        }
                    }
                    // Delicate top-lit inner rim for crisp dial depth.
                    float rimD = fabsf(dist - (innerDiscR - 0.5f));
                    if (rimD < 1.2f) {
                        float rCov = (1.0f - rimD / 1.2f) *
                                     (lightBg ? 0.52f : 0.14f);
                        BlendPremulPixel(p, 255, 255, 255, rCov);
                    }
                }

                float ringD = fabsf(dist - midR) - halfT;
                float dS = 1e9f, dE = 1e9f;
                float ang = 0.0f;
                float gFrac = 0.0f;
                float arcSdf = 1e9f;
                if (frac > 0.002f) {
                    ang = atan2f(fx, -fy);
                    if (ang < 0.0f) ang += kTwoPi;
                    if (frac >= 0.999f) {
                        arcSdf = ringD;
                        gFrac = std::clamp(ang / kTwoPi, 0.0f, 1.0f);
                    } else {
                        dS = sqrtf((fx - capStartX) * (fx - capStartX) +
                                   (fy - capStartY) * (fy - capStartY)) -
                             halfT;
                        dE = sqrtf((fx - capEndX) * (fx - capEndX) +
                                   (fy - capEndY) * (fy - capEndY)) -
                             halfT;
                        if (ang <= endAngle) {
                            arcSdf = std::min(ringD, std::min(dS, dE));
                            gFrac = std::clamp(
                                ang / std::max(endAngle, 0.001f), 0.0f, 1.0f);
                        } else {
                            arcSdf = std::min(dS, dE);
                            // Fix 12 o'clock wrap: left half of start cap stays at start color (0.0), not end color (1.0).
                            gFrac = (dS <= dE) ? 0.0f : 1.0f;
                        }
                    }

                    // Smooth symmetric ambient glow hugging the arc and both rounded caps.
                    if (arcSdf > 0.0f && arcSdf < 4.5f) {
                        float gt = std::clamp(1.0f - arcSdf / 4.5f, 0.0f, 1.0f);
                        float glR = sR + (eR - sR) * gFrac;
                        float glG = sG + (eG - sG) * gFrac;
                        float glB = sB + (eB - sB) * gFrac;
                        BlendPremulPixel(
                            p, static_cast<BYTE>(glR), static_cast<BYTE>(glG),
                            static_cast<BYTE>(glB),
                            gt * gt * (lightBg ? 0.20f : 0.26f));
                    }
                }

                if (ringD <= 1.5f) {
                    float cov = std::clamp(0.5f - ringD, 0.0f, 1.0f);
                    BlendPremulPixel(p, tR, tG, tB, cov * trA);
                }

                if (frac > 0.002f && arcSdf <= 1.5f) {
                    float fillCov = std::clamp(0.5f - arcSdf, 0.0f, 1.0f);
                    if (fillCov > 0.0f) {
                        float cR = sR + (eR - sR) * gFrac;
                        float cG = sG + (eG - sG) * gFrac;
                        float cB = sB + (eB - sB) * gFrac;
                        // Subtle top glass sheen without cap seam blobs.
                        float ny = std::clamp((fy + outerR) / (outerR * 2.0f),
                                              0.0f, 1.0f);
                        float sheen = std::clamp(1.0f - ny * 1.4f, 0.0f, 1.0f) *
                                      0.10f;
                        cR = cR + (255.0f - cR) * sheen;
                        cG = cG + (255.0f - cG) * sheen;
                        cB = cB + (255.0f - cB) * sheen;
                        BlendPremulPixel(
                            p,
                            static_cast<BYTE>(std::clamp(cR, 0.0f, 255.0f)),
                            static_cast<BYTE>(std::clamp(cG, 0.0f, 255.0f)),
                            static_cast<BYTE>(std::clamp(cB, 0.0f, 255.0f)),
                            fillCov);
                    }
                }
            }
        }

        HDC mem = CreateCompatibleDC(hdc);
        HGDIOBJ old = SelectObject(mem, dib);
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        GdiAlphaBlend(hdc, cx - dim / 2, cy - dim / 2, dim, dim, mem, 0, 0, dim,
                      dim, bf);
        SelectObject(mem, old);
        DeleteDC(mem);
        DeleteObject(dib);
    }

    static void PaintGradientPillBar(HDC hdc,
                                     int x,
                                     int y,
                                     int w,
                                     int h,
                                     COLORREF cStart,
                                     COLORREF cEnd) {
        if (w < 2 || h < 2) return;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return;
        }
        BYTE* px = static_cast<BYTE*>(bits);
        float hw = w * 0.5f, hh = h * 0.5f, r = std::min(hw, hh);
        float sR = GetRValue(cStart), sG = GetGValue(cStart), sB = GetBValue(cStart);
        float eR = GetRValue(cEnd), eG = GetGValue(cEnd), eB = GetBValue(cEnd);
        for (int yy = 0; yy < h; yy++) {
            float fy = (yy + 0.5f) - hh;
            float ny = (yy + 0.5f) / h;
            float gloss = std::clamp(1.0f - ny * 1.9f, 0.0f, 1.0f) * 0.22f;
            BYTE* row = px + static_cast<size_t>(yy) * w * 4;
            for (int xx = 0; xx < w; xx++) {
                float fx = (xx + 0.5f) - hw;
                float d = SdRoundedBox(fx, fy, hw, hh, r);
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov <= 0.001f) continue;
                float tx = static_cast<float>(xx) / std::max(1, w - 1);
                float cr = (sR + (eR - sR) * tx) * (1.0f - gloss) + 255.0f * gloss;
                float cg = (sG + (eG - sG) * tx) * (1.0f - gloss) + 255.0f * gloss;
                float cb = (sB + (eB - sB) * tx) * (1.0f - gloss) + 255.0f * gloss;
                BYTE* p = row + xx * 4;
                p[0] = static_cast<BYTE>(std::clamp(cb * cov + 0.5f, 0.0f, 255.0f));
                p[1] = static_cast<BYTE>(std::clamp(cg * cov + 0.5f, 0.0f, 255.0f));
                p[2] = static_cast<BYTE>(std::clamp(cr * cov + 0.5f, 0.0f, 255.0f));
                p[3] = static_cast<BYTE>(std::clamp(255.0f * cov + 0.5f, 0.0f, 255.0f));
            }
        }
        HDC mem = CreateCompatibleDC(hdc);
        HGDIOBJ old = SelectObject(mem, dib);
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        GdiAlphaBlend(hdc, x, y, w, h, mem, 0, 0, w, h, bf);
        SelectObject(mem, old);
        DeleteDC(mem);
        DeleteObject(dib);
    }

    // ---- System Stats Widget (CPU / RAM / Disk) ----

    void PaintStatsWidget(HDC hdc,
                          HWND listView,
                          const DesktopGroupManager& manager,
                          int dpi,
                          const RECT& activeClip) {
        const SystemStatsWidgetState& st = manager.m_stats;
        RECT rect = manager.GetStatsRect(listView, dpi);
        RECT bound = rect;
        InflateRect(&bound, ScaleDpi(12, dpi), ScaleDpi(12, dpi));
        RECT inter = {};
        if (!IntersectRect(&inter, &bound, &activeClip)) return;

        bool hovered = (manager.m_hoveredWidget == WidgetKind::Stats);
        bool dragging = (manager.m_draggingWidget == WidgetKind::Stats);
        bool resizing = dragging && manager.m_resizingWidget;
        PaintWidgetCardFrame(hdc, rect, st.showBackground, st.bgColor,
                             st.opacity, st.cornerRadius, hovered, dragging,
                             dpi);

        int w = rect.right - rect.left;
        int h = rect.bottom - rect.top;
        float s = st.SizeScale();
        bool isFloat = !st.showBackground;
        bool lightBg = !isFloat && IsLightColor(st.bgColor);
        COLORREF fg = isFloat ? RGB(248, 250, 255)
                              : (lightBg ? RGB(20, 24, 32) : RGB(244, 246, 252));
        COLORREF muted = isFloat ? RGB(214, 222, 236)
                                 : (lightBg ? RGB(84, 92, 108) : RGB(174, 184, 202));
        COLORREF trackCol = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);

        struct MetricSlot {
            const wchar_t* label;
            int pct;
            COLORREF color;
            COLORREF colorEnd;
            WCHAR detail[24];
        };
        MetricSlot slots[3];
        int count = st.showDisk ? 3 : 2;
        slots[0] = {L"CPU", manager.m_statsData.cpuPct,
                    RGB(56, 189, 248), RGB(37, 99, 235), L""};
        slots[1] = {L"RAM", manager.m_statsData.ramPct,
                    RGB(52, 211, 153), RGB(5, 150, 105), L""};
        swprintf_s(slots[1].detail, L"%.0fG", manager.m_statsData.ramUsedGb);
        slots[2] = {manager.m_statsData.driveLabel,
                    manager.m_statsData.diskUsedPct,
                    RGB(251, 191, 36), RGB(234, 88, 12), L""};
        swprintf_s(slots[2].detail, L"%.0fG free",
                   manager.m_statsData.diskFreeGb);

        SetBkMode(hdc, TRANSPARENT);
        if (st.style == 0) {
            // Modern Activity-style gradient rings with inner glass disc + ambient glow.
            int padX = ScaleDpi(static_cast<int>(14 * s + 0.5f), dpi);
            int slotW = std::max(1, (w - padX * 2) / count);
            int outerR = std::max(
                18, std::min(slotW / 2 - ScaleDpi(10, dpi),
                             static_cast<int>(h * 0.31f)));
            float thick = std::max(3.6f, outerR * 0.22f);
            int ringCy = rect.top + static_cast<int>(h * 0.42f);

            HFONT pctFont = CreateCustomFont(
                -MulDiv(static_cast<int>(std::max(9.0f, 13.0f * s) + 0.5f), dpi,
                        72),
                FW_BOLD, st.fontFamily, false, true);
            HFONT lblFont = CreateCustomFont(
                -MulDiv(static_cast<int>(std::max(7.0f, 9.0f * s) + 0.5f), dpi,
                        72),
                FW_BOLD, st.fontFamily, false, false);
            HGDIOBJ oldF = pctFont ? SelectObject(hdc, pctFont) : nullptr;
            COLORREF labelCol = lightBg ? RGB(51, 65, 85) : muted;

            for (int i = 0; i < count; i++) {
                int scx = rect.left + padX + slotW * i + slotW / 2;
                PaintSdfRing(hdc, scx, ringCy, outerR, thick, slots[i].pct,
                             trackCol, lightBg ? 34 : 42, slots[i].color,
                             slots[i].colorEnd, lightBg);

                WCHAR valBuf[16] = {};
                swprintf_s(valBuf, L"%d%%", slots[i].pct);
                if (pctFont) SelectObject(hdc, pctFont);
                RECT vr = {scx - outerR, ringCy - outerR / 2, scx + outerR,
                           ringCy + outerR / 2};
                SetTextColor(hdc, fg);
                CallRawDrawTextW(hdc, valBuf, -1, &vr,
                                 DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                     DT_NOPREFIX);

                if (lblFont) SelectObject(hdc, lblFont);
                RECT lr = {rect.left + padX + slotW * i,
                           ringCy + outerR + ScaleDpi(5, dpi),
                           rect.left + padX + slotW * (i + 1),
                           rect.bottom - ScaleDpi(5, dpi)};
                SetTextColor(hdc, labelCol);
                DrawTrackedTextW(hdc, slots[i].label, -1, lr,
                                 std::max(1, ScaleDpi(2, dpi)), DT_CENTER);
            }
            if (oldF) SelectObject(hdc, oldF);
            if (pctFont) DeleteObject(pctFont);
            if (lblFont) DeleteObject(lblFont);
        } else {
            // Modern gradient horizontal telemetry bars.
            int padX = ScaleDpi(static_cast<int>(18 * s + 0.5f), dpi);
            int padY = ScaleDpi(static_cast<int>(14 * s + 0.5f), dpi);
            int rowH = std::max(1, (h - padY * 2) / count);
            HFONT lf = CreateCustomFont(
                -MulDiv(static_cast<int>(std::max(8.0f, 10.0f * s) + 0.5f), dpi,
                        72),
                FW_BOLD, st.fontFamily, false, false);
            HFONT vf = CreateCustomFont(
                -MulDiv(static_cast<int>(std::max(8.0f, 10.0f * s) + 0.5f), dpi,
                        72),
                FW_BOLD, st.fontFamily, false, true);
            HGDIOBJ oldF = lf ? SelectObject(hdc, lf) : nullptr;
            int barH = std::max(7, ScaleDpi(static_cast<int>(9 * s + 0.5f), dpi));

            for (int i = 0; i < count; i++) {
                int rt = rect.top + padY + i * rowH;
                int dotD = std::max(6, ScaleDpi(7, dpi));
                int labelTop = rt;
                int labelBot = rt + rowH - barH - ScaleDpi(4, dpi);
                // Tiny colored metric dot beside label.
                SurfaceKey md;
                md.width = dotD; md.height = dotD; md.radiusPx = dotD / 2;
                md.bgColor = slots[i].colorEnd; md.opacity = 240;
                md.borderColor = md.bgColor; md.borderOpacity = 0;
                md.borderWidthPx = 0; md.headerHeightPx = -1;
                md.dividerLight = true;
                BlitSurface(hdc, GetOrCreateGroupSurface(md),
                            rect.left + padX,
                            (labelTop + labelBot - dotD) / 2);

                RECT labelRc = {rect.left + padX + dotD + ScaleDpi(7, dpi),
                                labelTop,
                                rect.right - padX - ScaleDpi(80, dpi),
                                labelBot};
                if (lf) SelectObject(hdc, lf);
                SetTextColor(hdc, fg);
                DrawTrackedTextW(hdc, slots[i].label, -1, labelRc,
                                 std::max(1, ScaleDpi(1, dpi)), DT_LEFT);

                WCHAR rightBuf[32] = {};
                if (slots[i].detail[0]) {
                    swprintf_s(rightBuf, L"%d%% · %s", slots[i].pct,
                               slots[i].detail);
                } else {
                    swprintf_s(rightBuf, L"%d%%", slots[i].pct);
                }
                if (vf) SelectObject(hdc, vf);
                RECT valRc = {rect.left + padX, labelTop,
                              rect.right - padX, labelBot};
                SetTextColor(hdc, lightBg ? slots[i].colorEnd : slots[i].color);
                CallRawDrawTextW(hdc, rightBuf, -1, &valRc,
                                 DT_SINGLELINE | DT_RIGHT | DT_VCENTER |
                                     DT_NOPREFIX);

                int barW = std::max(8, w - padX * 2);
                int barY = rt + rowH - barH - ScaleDpi(5, dpi);
                SurfaceKey tk;
                tk.width = barW; tk.height = barH; tk.radiusPx = barH / 2;
                tk.bgColor = trackCol; tk.opacity = lightBg ? 26 : 36;
                tk.borderColor = trackCol; tk.borderOpacity = 0;
                tk.borderWidthPx = 0; tk.headerHeightPx = -1;
                tk.dividerLight = !lightBg;
                BlitSurface(hdc, GetOrCreateGroupSurface(tk), rect.left + padX,
                            barY);

                int fillW = static_cast<int>(
                    barW * std::clamp(slots[i].pct, 0, 100) / 100.0f + 0.5f);
                if (fillW >= 4) {
                    PaintGradientPillBar(hdc, rect.left + padX, barY, fillW,
                                         barH, slots[i].color,
                                         slots[i].colorEnd);
                }
            }
            if (oldF) SelectObject(hdc, oldF);
            if (lf) DeleteObject(lf);
            if (vf) DeleteObject(vf);
        }

        if (!st.locked) {
            PaintWidgetGrip(hdc, rect, st.cornerRadius, st.showBackground,
                            st.bgColor, hovered, dragging, resizing,
                            resizing ||
                                (hovered &&
                                 IsClockResizePart(manager.m_hoveredWidgetPart)),
                            st.scalePct, dpi);
        }
    }

    // ---- Focus / Pomodoro Pill Widget (click opens fullscreen flip clock) ----

    void PaintFocusWidget(HDC hdc,
                          HWND listView,
                          const DesktopGroupManager& manager,
                          int dpi,
                          const RECT& activeClip) {
        const FocusWidgetState& fw = manager.m_focus;
        const PomodoroRuntime& rt = manager.m_pomodoro;
        RECT rect = manager.GetFocusRect(listView, dpi);
        RECT bound = rect;
        InflateRect(&bound, ScaleDpi(12, dpi), ScaleDpi(12, dpi));
        RECT inter = {};
        if (!IntersectRect(&inter, &bound, &activeClip)) return;

        bool hovered = (manager.m_hoveredWidget == WidgetKind::Focus);
        bool dragging = (manager.m_draggingWidget == WidgetKind::Focus);
        bool resizing = dragging && manager.m_resizingWidget;
        PaintWidgetCardFrame(hdc, rect, fw.showBackground, fw.bgColor,
                             fw.opacity, fw.cornerRadius, hovered, dragging,
                             dpi);

        int h = rect.bottom - rect.top;
        float s = fw.SizeScale();
        bool isFloat = !fw.showBackground;
        bool lightBg = !isFloat && IsLightColor(fw.bgColor);
        COLORREF accent = fw.PhaseAccent(rt.phase);
        COLORREF fg = isFloat ? RGB(248, 250, 255)
                              : (lightBg ? RGB(20, 24, 32) : RGB(244, 246, 252));
        COLORREF muted = isFloat ? RGB(214, 222, 236)
                                 : (lightBg ? RGB(84, 92, 108) : RGB(174, 184, 202));

        // Left glowing phase badge (sleek SDF anti-aliased Live-Activity orb).
        int padL = ScaleDpi(static_cast<int>(15 * s + 0.5f), dpi);
        int badgeSz = std::max(18, ScaleDpi(static_cast<int>(26 * s + 0.5f), dpi));
        int dotD = std::max(8, ScaleDpi(static_cast<int>(9.0f * s + 0.5f), dpi));
        int dotCx = rect.left + padL + badgeSz / 2;
        int cy = (rect.top + rect.bottom) / 2;
        {
            SurfaceKey bk;
            bk.width = badgeSz; bk.height = badgeSz; bk.radiusPx = badgeSz / 2;
            bk.bgColor = accent; bk.opacity = rt.running ? 56 : 30;
            bk.borderColor = accent; bk.borderOpacity = rt.running ? 128 : 72;
            bk.borderWidthPx = 1; bk.headerHeightPx = -1; bk.dividerLight = true;
            BlitSurface(hdc, GetOrCreateGroupSurface(bk), dotCx - badgeSz / 2,
                        cy - badgeSz / 2);
            SurfaceKey dk;
            dk.width = dotD; dk.height = dotD; dk.radiusPx = dotD / 2;
            dk.bgColor = rt.running ? accent : muted;
            dk.opacity = 248;
            dk.borderColor = dk.bgColor; dk.borderOpacity = 0;
            dk.borderWidthPx = 0; dk.headerHeightPx = -1; dk.dividerLight = true;
            BlitSurface(hdc, GetOrCreateGroupSurface(dk), dotCx - dotD / 2,
                        cy - dotD / 2);
        }

        // Bold geometric countdown readout (Bahnschrift Bold).
        int mins = std::clamp(rt.remainingSec / 60, 0, 99);
        int secs = std::clamp(rt.remainingSec % 60, 0, 59);
        WCHAR tBuf[16] = {};
        swprintf_s(tBuf, L"%02d:%02d", mins, secs);
        const WCHAR* phaseStr =
            rt.phase == PomodoroPhase::ShortBreak
                ? L"SHORT BREAK"
                : (rt.phase == PomodoroPhase::LongBreak ? L"LONG BREAK"
                                                        : L"FOCUS");

        SetBkMode(hdc, TRANSPARENT);
        HFONT tf = CreateCustomFont(
            -MulDiv(static_cast<int>(std::max(12.0f, 21.0f * s) + 0.5f), dpi,
                    72),
            FW_BOLD, fw.fontFamily, false, true);
        HGDIOBJ oldF = tf ? SelectObject(hdc, tf) : nullptr;
        SIZE tSz = {};
        GetTextExtentPoint32W(hdc, tBuf, static_cast<int>(wcslen(tBuf)), &tSz);
        int tx = dotCx + badgeSz / 2 +
                 ScaleDpi(static_cast<int>(10 * s + 0.5f), dpi);
        RECT tr = {tx, rect.top - ScaleDpi(1, dpi), tx + tSz.cx + ScaleDpi(6, dpi),
                   rect.bottom - ScaleDpi(1, dpi)};
        SetTextColor(hdc, fg);
        CallRawDrawTextW(hdc, tBuf, -1, &tr,
                         DT_SINGLELINE | DT_LEFT | DT_VCENTER | DT_NOPREFIX);

        // Play / Pause circle button at right edge.
        RECT playRc = FocusWidgetState::PlayButtonRect(rect, dpi, s);
        int pSz = playRc.right - playRc.left;
        SurfaceKey pk;
        pk.width = pSz; pk.height = pSz; pk.radiusPx = pSz / 2;
        pk.bgColor = (manager.m_focusPlayHovered || rt.running)
                         ? accent
                         : (lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255));
        pk.opacity = manager.m_focusPlayHovered
                         ? 248
                         : (rt.running ? 210 : (lightBg ? 28 : 38));
        pk.borderColor = (rt.running || manager.m_focusPlayHovered)
                             ? RGB(255, 255, 255)
                             : fg;
        pk.borderOpacity = (rt.running || manager.m_focusPlayHovered) ? 80 : 28;
        pk.borderWidthPx = 1; pk.headerHeightPx = -1; pk.dividerLight = true;
        BlitSurface(hdc, GetOrCreateGroupSurface(pk), playRc.left, playRc.top);

        COLORREF iconCol =
            (manager.m_focusPlayHovered || rt.running) ? RGB(10, 12, 18) : fg;
        int pcx = (playRc.left + playRc.right) / 2;
        int pcy = (playRc.top + playRc.bottom) / 2;
        HBRUSH ib = CreateSolidBrush(iconCol);
        HPEN ip = CreatePen(PS_SOLID, 1, iconCol);
        HGDIOBJ oib = SelectObject(hdc, ib), oip = SelectObject(hdc, ip);
        if (rt.running) {
            int bw = std::max(2, pSz / 8);
            int bh = std::max(6, pSz * 2 / 5);
            int gap = std::max(2, bw);
            Rectangle(hdc, pcx - gap - bw, pcy - bh / 2, pcx - gap,
                      pcy + bh / 2);
            Rectangle(hdc, pcx + gap, pcy - bh / 2, pcx + gap + bw,
                      pcy + bh / 2);
        } else {
            int r = std::max(4, pSz / 4);
            POINT tri[3] = {{pcx - r / 2 + 1, pcy - r},
                            {pcx + r + 1, pcy},
                            {pcx - r / 2 + 1, pcy + r}};
            Polygon(hdc, tri, 3);
        }
        SelectObject(hdc, oib); SelectObject(hdc, oip);
        DeleteObject(ib); DeleteObject(ip);

        // Stacked uppercase phase badge + 4 crisp cycle progress dots (generous breathing room!).
        HFONT pf = CreateCustomFont(
            -MulDiv(static_cast<int>(std::max(6.5f, 8.0f * s) + 0.5f), dpi, 72),
            FW_BOLD, fw.fontFamily, false, false);
        if (pf) SelectObject(hdc, pf);
        int phLeft = tr.right + ScaleDpi(static_cast<int>(16 * s + 0.5f), dpi);
        RECT phRc = {phLeft,
                     cy - ScaleDpi(static_cast<int>(18 * s + 0.5f), dpi),
                     playRc.left - ScaleDpi(10, dpi),
                     cy - ScaleDpi(static_cast<int>(1 * s + 0.5f), dpi)};
        if (phRc.right > phRc.left + ScaleDpi(28, dpi)) {
            const wchar_t* labelTxt =
                (hovered && !manager.m_focusPlayHovered) ? L"OPEN FOCUS"
                                                         : phaseStr;
            COLORREF labelCol = lightBg ? DarkenColor(accent, 0.72f) : accent;
            SetTextColor(hdc, labelCol);
            DrawSpacedWordsW(hdc, labelTxt, phRc, ScaleDpi(3, dpi),
                             std::max(1, ScaleDpi(1, dpi)));

            int dotSz = std::max(5, ScaleDpi(static_cast<int>(5.5f * s + 0.5f), dpi));
            int dotGap = dotSz + ScaleDpi(static_cast<int>(5.5f * s + 0.5f), dpi);
            int dotsY = cy + ScaleDpi(static_cast<int>(10 * s + 0.5f), dpi);
            int doneCount = rt.completedFocus % 4;
            for (int i = 0; i < 4; i++) {
                bool filled = (i < doneCount) ||
                              (i == doneCount &&
                               rt.phase == PomodoroPhase::Focus && rt.running);
                SurfaceKey cdk;
                cdk.width = dotSz; cdk.height = dotSz; cdk.radiusPx = dotSz / 2;
                cdk.bgColor = filled ? labelCol : muted;
                cdk.opacity = filled ? 235 : 92;
                cdk.borderColor = cdk.bgColor; cdk.borderOpacity = 0;
                cdk.borderWidthPx = 0; cdk.headerHeightPx = -1;
                cdk.dividerLight = true;
                BlitSurface(hdc, GetOrCreateGroupSurface(cdk),
                            phRc.left + i * dotGap, dotsY - dotSz / 2);
            }
        }
        if (oldF) SelectObject(hdc, oldF);
        if (tf) DeleteObject(tf);
        if (pf) DeleteObject(pf);

        // Bottom sleek 3px progress bar when timer has elapsed progress.
        if (rt.totalSec > 0 && rt.remainingSec < rt.totalSec) {
            float prog = std::clamp(
                1.0f - static_cast<float>(rt.remainingSec) / rt.totalSec, 0.0f,
                1.0f);
            int inset = ScaleDpi(fw.cornerRadius / 2 + 8, dpi);
            int bw = std::max(
                0, static_cast<int>(rect.right - rect.left) - inset * 2);
            int barH = std::max(3, ScaleDpi(3, dpi));
            int barY = rect.bottom - barH - ScaleDpi(4, dpi);
            if (bw >= 6) {
                SurfaceKey tk;
                tk.width = bw; tk.height = barH; tk.radiusPx = barH / 2;
                tk.bgColor = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);
                tk.opacity = lightBg ? 24 : 30;
                tk.borderColor = tk.bgColor; tk.borderOpacity = 0;
                tk.borderWidthPx = 0; tk.headerHeightPx = -1;
                tk.dividerLight = true;
                BlitSurface(hdc, GetOrCreateGroupSurface(tk),
                            rect.left + inset, barY);
            }
            int fillW = static_cast<int>(bw * prog + 0.5f);
            if (fillW >= 3) {
                SurfaceKey bk;
                bk.width = fillW; bk.height = barH; bk.radiusPx = barH / 2;
                bk.bgColor = accent; bk.opacity = 235;
                bk.borderColor = accent; bk.borderOpacity = 0;
                bk.borderWidthPx = 0; bk.headerHeightPx = -1;
                bk.dividerLight = true;
                BlitSurface(hdc, GetOrCreateGroupSurface(bk),
                            rect.left + inset, barY);
            }
        }
        (void)h;
        if (!fw.locked) {
            PaintWidgetGrip(hdc, rect, fw.cornerRadius, fw.showBackground,
                            fw.bgColor, hovered, dragging, resizing,
                            resizing ||
                                (hovered &&
                                 IsClockResizePart(manager.m_hoveredWidgetPart)),
                            fw.scalePct, dpi);
        }
    }

    // ---- Daily To-Do Widget ----

    void PaintTodoWidget(HDC hdc,
                         HWND listView,
                         const DesktopGroupManager& manager,
                         int dpi,
                         const RECT& activeClip) {
        const TodoWidgetState& td = manager.m_todo;
        RECT rect = manager.GetTodoRect(listView, dpi);
        RECT bound = rect;
        InflateRect(&bound, ScaleDpi(12, dpi), ScaleDpi(12, dpi));
        RECT inter = {};
        if (!IntersectRect(&inter, &bound, &activeClip)) return;

        bool hovered = (manager.m_hoveredWidget == WidgetKind::Todo);
        bool dragging = (manager.m_draggingWidget == WidgetKind::Todo);
        bool resizing = dragging && manager.m_resizingWidget;
        PaintWidgetCardFrame(hdc, rect, td.showBackground, td.bgColor,
                             td.opacity, td.cornerRadius, hovered, dragging,
                             dpi);

        bool isFloat = !td.showBackground;
        bool lightBg = !isFloat && IsLightColor(td.bgColor);
        COLORREF fg = isFloat ? RGB(248, 250, 255)
                              : (lightBg ? RGB(22, 26, 34) : RGB(240, 243, 250));
        COLORREF muted = isFloat ? RGB(204, 214, 230)
                                 : (lightBg ? RGB(104, 112, 128) : RGB(154, 164, 182));

        SetBkMode(hdc, TRANSPARENT);
        // Header (bold title + remaining count badge + refined "+" pill button).
        RECT addRc = TodoWidgetState::AddButtonRect(rect, dpi);
        int pendingCnt = 0;
        for (const auto& ti : td.items) {
            if (!ti.done) pendingCnt++;
        }
        if (!td.title.empty()) {
            HFONT hf = CreateCustomFont(-MulDiv(27, dpi, 144), FW_BOLD,
                                        td.fontFamily, false, false);
            HGDIOBJ oldF = hf ? SelectObject(hdc, hf) : nullptr;
            SIZE tExt = {};
            GetTextExtentPoint32W(hdc, td.title.c_str(),
                                  static_cast<int>(td.title.size()), &tExt);
            RECT tr = {rect.left + ScaleDpi(16, dpi), rect.top,
                       std::min(addRc.left - ScaleDpi(54, dpi),
                                rect.left + ScaleDpi(16, dpi) + tExt.cx +
                                    ScaleDpi(16, dpi)),
                       rect.top + ScaleDpi(TodoWidgetState::kHeaderH96, dpi)};
            if (isFloat) {
                DrawSoftTextShadow(hdc, td.title.c_str(), -1, tr,
                                   DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                       DT_END_ELLIPSIS | DT_NOPREFIX,
                                   RGB(10, 14, 22), fg, 1);
            } else {
                SetTextColor(hdc, fg);
                CallRawDrawTextW(hdc, td.title.c_str(), -1, &tr,
                                 DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                     DT_END_ELLIPSIS | DT_NOPREFIX);
            }
            if (oldF) SelectObject(hdc, oldF);
            if (hf) DeleteObject(hf);

            // Sleek count pill right beside header title.
            if (!td.items.empty()) {
                WCHAR cntBuf[24] = {};
                swprintf_s(cntBuf, L"%d LEFT", pendingCnt);
                HFONT cf = CreateCustomFont(-MulDiv(8, dpi, 72), FW_BOLD,
                                            td.fontFamily, false, true);
                HGDIOBJ ocf = cf ? SelectObject(hdc, cf) : nullptr;
                SIZE cs = {};
                GetTextExtentPoint32W(hdc, cntBuf,
                                      static_cast<int>(wcslen(cntBuf)), &cs);
                int cw = cs.cx + ScaleDpi(12, dpi);
                int ch = ScaleDpi(18, dpi);
                int cx0 = std::min(static_cast<int>(addRc.left) - cw - ScaleDpi(8, dpi),
                                   static_cast<int>(rect.left) + ScaleDpi(24, dpi) +
                                       static_cast<int>(tExt.cx));
                int cy0 = rect.top +
                          (ScaleDpi(TodoWidgetState::kHeaderH96, dpi) - ch) / 2;
                if (cx0 > rect.left + ScaleDpi(48, dpi)) {
                    SurfaceKey cp;
                    cp.width = cw; cp.height = ch; cp.radiusPx = ch / 2;
                    cp.bgColor = td.accentColor;
                    cp.opacity = lightBg ? 32 : 42;
                    cp.borderColor = td.accentColor;
                    cp.borderOpacity = lightBg ? 64 : 84;
                    cp.borderWidthPx = 1; cp.headerHeightPx = -1;
                    cp.dividerLight = true;
                    BlitSurface(hdc, GetOrCreateGroupSurface(cp), cx0, cy0);
                    RECT cr = {cx0, cy0, cx0 + cw, cy0 + ch};
                    SetTextColor(hdc, td.accentColor);
                    CallRawDrawTextW(hdc, cntBuf, -1, &cr,
                                     DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                         DT_NOPREFIX);
                }
                if (ocf) SelectObject(hdc, ocf);
                if (cf) DeleteObject(cf);
            }
            // Delicate hairline header divider.
            if (!isFloat) {
                SurfaceKey dk;
                dk.width = std::max(10, static_cast<int>(rect.right - rect.left) -
                                            ScaleDpi(32, dpi));
                dk.height = 1; dk.radiusPx = 0;
                dk.bgColor = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);
                dk.opacity = lightBg ? 18 : 26;
                dk.borderColor = dk.bgColor; dk.borderOpacity = 0;
                dk.borderWidthPx = 0; dk.headerHeightPx = -1;
                dk.dividerLight = true;
                BlitSurface(hdc, GetOrCreateGroupSurface(dk),
                            rect.left + ScaleDpi(16, dpi),
                            rect.top + ScaleDpi(TodoWidgetState::kHeaderH96, dpi));
            }
        }

        // Refined "+" add-task button pill.
        if (!td.title.empty() || hovered || td.items.empty()) {
            SurfaceKey ak;
            ak.width = addRc.right - addRc.left;
            ak.height = addRc.bottom - addRc.top;
            ak.radiusPx = ak.width / 2;
            ak.bgColor = manager.m_todoAddHovered
                             ? td.accentColor
                             : (lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255));
            ak.opacity = manager.m_todoAddHovered
                             ? 235
                             : (lightBg ? 18 : 26);
            ak.borderColor = ak.bgColor;
            ak.borderOpacity = manager.m_todoAddHovered ? 0 : 28;
            ak.borderWidthPx = 1; ak.headerHeightPx = -1;
            ak.dividerLight = !lightBg;
            BlitSurface(hdc, GetOrCreateGroupSurface(ak), addRc.left,
                        addRc.top);
            COLORREF plusCol =
                manager.m_todoAddHovered ? RGB(10, 14, 22) : fg;
            HPEN pp = CreatePen(PS_SOLID, std::max(2, ScaleDpi(2, dpi)), plusCol);
            HGDIOBJ opp = SelectObject(hdc, pp);
            int pcx = (addRc.left + addRc.right) / 2;
            int pcy = (addRc.top + addRc.bottom) / 2;
            int arm = ScaleDpi(5, dpi);
            MoveToEx(hdc, pcx - arm, pcy, nullptr);
            LineTo(hdc, pcx + arm + 1, pcy);
            MoveToEx(hdc, pcx, pcy - arm, nullptr);
            LineTo(hdc, pcx, pcy + arm + 1);
            SelectObject(hdc, opp);
            DeleteObject(pp);
        }

        int maxRows = td.MaxVisibleRows(rect, dpi);
        HFONT rf = CreateCustomFont(-MulDiv(12, dpi, 72), FW_BOLD,
                                    td.fontFamily, false, false);
        HFONT doneFont = CreateCustomFont(-MulDiv(23, dpi, 144), FW_MEDIUM,
                                          td.fontFamily, true, false);
        HFONT hintFont = CreateCustomFont(-MulDiv(11, dpi, 72), FW_BOLD,
                                          td.fontFamily, false, false);
        HGDIOBJ oldRf = rf ? SelectObject(hdc, rf) : nullptr;

        if (td.items.empty()) {
            if (hintFont) SelectObject(hdc, hintFont);
            RECT er = {rect.left + ScaleDpi(16, dpi), td.ContentTop(rect, dpi),
                       rect.right - ScaleDpi(16, dpi),
                       rect.bottom - ScaleDpi(12, dpi)};
            SetTextColor(hdc, muted);
            CallRawDrawTextW(hdc, L"Click + to add a task", -1, &er,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                 DT_NOPREFIX);
        } else {
            int visible =
                std::min(maxRows, static_cast<int>(td.items.size()));
            for (int i = 0; i < visible; i++) {
                const TodoItem& it = td.items[i];
                if (it.id == manager.m_editingTodoId) continue;
                RECT row = td.RowRect(rect, i, dpi);
                bool rowHov = hovered && (manager.m_todoHoverRow == i);
                if (rowHov) {
                    SurfaceKey rk;
                    rk.width = row.right - row.left;
                    rk.height = row.bottom - row.top;
                    rk.radiusPx = ScaleDpi(6, dpi);
                    rk.bgColor = lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255);
                    rk.opacity = lightBg ? 14 : 18;
                    rk.borderColor = rk.bgColor; rk.borderOpacity = 0;
                    rk.borderWidthPx = 0; rk.headerHeightPx = -1;
                    rk.dividerLight = !lightBg;
                    BlitSurface(hdc, GetOrCreateGroupSurface(rk), row.left,
                                row.top);
                }

                // Circular checkbox.
                RECT chk = TodoWidgetState::RowCheckRect(row, dpi);
                int cSz = chk.right - chk.left;
                SurfaceKey ck;
                ck.width = cSz; ck.height = cSz; ck.radiusPx = cSz / 2;
                ck.bgColor = it.done ? td.accentColor
                                     : (lightBg ? RGB(0, 0, 0) : RGB(255, 255, 255));
                ck.opacity = it.done ? 235 : 0;
                ck.borderColor = it.done ? td.accentColor
                                         : (lightBg ? RGB(92, 104, 128) : muted);
                ck.borderOpacity = it.done ? 235 : 175;
                ck.borderWidthPx = std::max(1, ScaleDpi(1, dpi));
                ck.headerHeightPx = -1; ck.dividerLight = !lightBg;
                BlitSurface(hdc, GetOrCreateGroupSurface(ck), chk.left, chk.top);

                if (it.done) {
                    int cx = (chk.left + chk.right) / 2;
                    int cy = (chk.top + chk.bottom) / 2;
                    HPEN cp = CreatePen(PS_SOLID, std::max(1, ScaleDpi(2, dpi)),
                                        RGB(10, 14, 22));
                    HGDIOBJ ocp = SelectObject(hdc, cp);
                    MoveToEx(hdc, cx - ScaleDpi(4, dpi), cy, nullptr);
                    LineTo(hdc, cx - ScaleDpi(1, dpi), cy + ScaleDpi(4, dpi));
                    LineTo(hdc, cx + ScaleDpi(5, dpi), cy - ScaleDpi(4, dpi));
                    SelectObject(hdc, ocp);
                    DeleteObject(cp);
                }

                RECT delRc = TodoWidgetState::RowDeleteRect(row, dpi);
                if (rowHov) {
                    COLORREF dc = manager.m_todoHoverDelete ? fg : muted;
                    HPEN xp =
                        CreatePen(PS_SOLID, std::max(1, ScaleDpi(1, dpi)), dc);
                    HGDIOBJ oxp = SelectObject(hdc, xp);
                    int dx = (delRc.left + delRc.right) / 2;
                    int dy = (delRc.top + delRc.bottom) / 2;
                    int arm = ScaleDpi(3, dpi);
                    MoveToEx(hdc, dx - arm, dy - arm, nullptr);
                    LineTo(hdc, dx + arm + 1, dy + arm + 1);
                    MoveToEx(hdc, dx + arm, dy - arm, nullptr);
                    LineTo(hdc, dx - arm - 1, dy + arm + 1);
                    SelectObject(hdc, oxp);
                    DeleteObject(xp);
                }

                if (it.done && doneFont) SelectObject(hdc, doneFont);
                else if (rf) SelectObject(hdc, rf);
                RECT textRc = {chk.right + ScaleDpi(14, dpi), row.top,
                               rowHov ? (delRc.left - ScaleDpi(6, dpi))
                                      : (row.right - ScaleDpi(10, dpi)),
                               row.bottom};
                if (isFloat) {
                    DrawSoftTextShadow(hdc, it.text.c_str(), -1, textRc,
                                       DT_SINGLELINE | DT_LEFT | DT_VCENTER |
                                           DT_END_ELLIPSIS | DT_NOPREFIX,
                                       RGB(10, 14, 22), it.done ? muted : fg,
                                       1);
                } else {
                    SetTextColor(hdc, it.done ? muted : fg);
                    DrawSpacedWordsW(hdc, it.text.c_str(), textRc,
                                     ScaleDpi(3, dpi), 0);
                }
                // Crisp subtle white hairline separator line between tasks.
                if (i + 1 < visible) {
                    int divLeft = rect.left + ScaleDpi(16, dpi);
                    int divRight = rect.right - ScaleDpi(16, dpi);
                    if (divRight > divLeft + 8) {
                        SurfaceKey sl;
                        sl.width = divRight - divLeft;
                        sl.height = std::max(1, ScaleDpi(1, dpi));
                        sl.radiusPx = 0;
                        sl.bgColor = RGB(255, 255, 255);
                        sl.opacity = lightBg ? 225 : (isFloat ? 72 : 58);
                        sl.borderColor = sl.bgColor;
                        sl.borderOpacity = 0;
                        sl.borderWidthPx = 0;
                        sl.headerHeightPx = -1;
                        sl.dividerLight = true;
                        BlitSurface(hdc, GetOrCreateGroupSurface(sl),
                                    divLeft, row.bottom);
                    }
                }
            }
            if (static_cast<int>(td.items.size()) > visible) {
                if (hintFont) SelectObject(hdc, hintFont);
                else if (rf) SelectObject(hdc, rf);
                WCHAR moreBuf[24] = {};
                swprintf_s(moreBuf, L"+%d more",
                           static_cast<int>(td.items.size()) - visible);
                RECT mr = {rect.left + ScaleDpi(16, dpi),
                           rect.bottom - ScaleDpi(19, dpi),
                           rect.right - ScaleDpi(16, dpi),
                           rect.bottom - ScaleDpi(4, dpi)};
                SetTextColor(hdc, muted);
                CallRawDrawTextW(hdc, moreBuf, -1, &mr,
                                 DT_SINGLELINE | DT_RIGHT | DT_VCENTER |
                                     DT_NOPREFIX);
            }
        }
        if (oldRf) SelectObject(hdc, oldRf);
        if (rf) DeleteObject(rf);
        if (doneFont) DeleteObject(doneFont);
        if (hintFont) DeleteObject(hintFont);

        if (!td.locked) {
            PaintWidgetGrip(hdc, rect, td.cornerRadius, td.showBackground,
                            td.bgColor, hovered, dragging, resizing,
                            resizing ||
                                (hovered &&
                                 IsClockResizePart(manager.m_hoveredWidgetPart)),
                            0, dpi);
        }
    }
};

// ---------------------------------------------------------------------------
// PomodoroFullscreenOverlay (dedicated full-screen modern split-flap flip clock)
// ---------------------------------------------------------------------------

class PomodoroFullscreenOverlay {
public:
    enum ControlId : int {
        kCtrlNone = -1,
        kCtrlTabFocus = 0,
        kCtrlTabShort = 1,
        kCtrlTabLong = 2,
        kCtrlMinus5 = 3,
        kCtrlReset = 4,
        kCtrlToggleRun = 5,
        kCtrlSkip = 6,
        kCtrlPlus5 = 7,
        kCtrlExit = 8,
        kCtrlCount = 9,
    };

    HWND Hwnd() const { return m_hwnd; }
    bool IsOpen() const { return m_hwnd && IsWindow(m_hwnd); }

    bool Open(HWND ownerDesktop,
              DesktopGroupManager& manager,
              std::function<void()> onStateChanged = nullptr) {
        m_ownerDesktop = ownerDesktop;
        m_manager = &manager;
        m_onStateChanged = std::move(onStateChanged);

        if (IsOpen()) {
            SetForegroundWindow(m_hwnd);
            InvalidateRect(m_hwnd, nullptr, FALSE);
            return true;
        }

        if (!m_classRegistered) {
            GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&OverlayWndProc), &m_hMod);
            WNDCLASSEXW wc = {};
            wc.cbSize = sizeof(wc);
            wc.style = CS_HREDRAW | CS_VREDRAW;
            wc.lpfnWndProc = OverlayWndProc;
            wc.hInstance = m_hMod ? m_hMod : GetModuleHandleW(nullptr);
            wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = kClassName;
            if (RegisterClassExW(&wc) ||
                GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
                m_classRegistered = true;
            }
        }

        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        HMONITOR mon = MonitorFromWindow(
            ownerDesktop, ownerDesktop ? MONITOR_DEFAULTTOPRIMARY
                                       : MONITOR_DEFAULTTONEAREST);
        RECT bounds = {0, 0, GetSystemMetrics(SM_CXSCREEN),
                       GetSystemMetrics(SM_CYSCREEN)};
        if (GetMonitorInfoW(mon, &mi)) {
            bounds = mi.rcMonitor;
        }

        m_lastMoveMs = GetTickCount64();
        m_controlsAlpha = 1.0f;
        m_hoveredCtrl = kCtrlNone;
        manager.m_pomodoro.SyncDigits(false, GetTickCount64());

        m_hwnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClassName, L"Focus Pomodoro",
            WS_POPUP | WS_VISIBLE, bounds.left, bounds.top,
            bounds.right - bounds.left, bounds.bottom - bounds.top,
            nullptr, nullptr, m_hMod ? m_hMod : GetModuleHandleW(nullptr),
            this);
        if (!m_hwnd) {
            return false;
        }
        SetForegroundWindow(m_hwnd);
        SetFocus(m_hwnd);
        SetTimer(m_hwnd, kPomodoroOverlayTimerId, kPomodoroFrameMs, nullptr);
        return true;
    }

    void Close() {
        if (m_hwnd && IsWindow(m_hwnd)) {
            KillTimer(m_hwnd, kPomodoroOverlayTimerId);
            HWND h = m_hwnd;
            m_hwnd = nullptr;
            DestroyWindow(h);
        } else {
            m_hwnd = nullptr;
        }
        FreeSurface();
        if (m_onStateChanged) {
            m_onStateChanged();
        }
    }

    void DestroyAndUnregister() {
        Close();
        if (m_classRegistered) {
            UnregisterClassW(kClassName,
                             m_hMod ? m_hMod : GetModuleHandleW(nullptr));
            m_classRegistered = false;
        }
    }

    // Pure self-contained split-flap frame renderer (also used by preview tests!).
    static void PaintFlipClockScene(HDC hdc,
                                    int w,
                                    int h,
                                    const FocusWidgetState& cfg,
                                    const PomodoroRuntime& rt,
                                    ULONGLONG nowMs,
                                    int hoveredCtrl,
                                    float controlsAlpha,
                                    int dpi,
                                    RECT outCtrlRects[kCtrlCount]) {
        if (w <= 0 || h <= 0) return;
        const bool light = cfg.lightMode;
        COLORREF accent = cfg.PhaseAccent(rt.phase);
        if (light) {
            if (rt.phase == PomodoroPhase::ShortBreak) accent = RGB(18, 158, 118);
            else if (rt.phase == PomodoroPhase::LongBreak) accent = RGB(124, 86, 214);
            else accent = RGB(74, 96, 224);
        }
        BYTE acR = GetRValue(accent), acG = GetGValue(accent),
             acB = GetBValue(accent);

        // 1. Canvas: warm alabaster in Light Mode, deep matte obsidian in Dark Mode.
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return;
        }
        BYTE* px = static_cast<BYTE*>(bits);
        float cx = w * 0.5f, cy = h * 0.48f;
        float invRx = 1.0f / std::max(1.0f, w * 0.58f);
        float invRy = 1.0f / std::max(1.0f, h * 0.62f);
        for (int y = 0; y < h; y++) {
            float dy = (y - cy) * invRy;
            float dy2 = dy * dy;
            BYTE* row = px + static_cast<size_t>(y) * w * 4;
            for (int x = 0; x < w; x++) {
                float dx = (x - cx) * invRx;
                float r2 = dx * dx + dy2;
                float glow = r2 < 1.0f ? (1.0f - r2) * (1.0f - r2) : 0.0f;
                BYTE* p = row + x * 4;
                if (light) {
                    float gAmt = glow * (rt.running ? 0.09f : 0.05f);
                    float invG = 1.0f - gAmt;
                    p[0] = static_cast<BYTE>(std::clamp(245.0f * invG + acB * gAmt, 0.0f, 255.0f));
                    p[1] = static_cast<BYTE>(std::clamp(241.0f * invG + acG * gAmt, 0.0f, 255.0f));
                    p[2] = static_cast<BYTE>(std::clamp(238.0f * invG + acR * gAmt, 0.0f, 255.0f));
                    p[3] = 255;
                } else {
                    float gAmt = glow * (rt.running ? 0.14f : 0.08f);
                    p[0] = static_cast<BYTE>(std::min(255.0f, 16.0f + acB * gAmt));
                    p[1] = static_cast<BYTE>(std::min(255.0f, 11.0f + acG * gAmt));
                    p[2] = static_cast<BYTE>(std::min(255.0f, 9.0f + acR * gAmt));
                    p[3] = 255;
                }
            }
        }

        HDC canvasDc = CreateCompatibleDC(hdc);
        HGDIOBJ oldCanvasBmp = SelectObject(canvasDc, dib);
        SetBkMode(canvasDc, TRANSPARENT);

        auto fillRounded = [&](int rx, int ry, int rw, int rh, int rad,
                               COLORREF col, BYTE alpha, COLORREF bdCol = 0,
                               BYTE bdAlpha = 0, int bdW = 0) {
            if (rw <= 0 || rh <= 0) return;
            BITMAPINFO sbmi = {};
            sbmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            sbmi.bmiHeader.biWidth = rw;
            sbmi.bmiHeader.biHeight = -rh;
            sbmi.bmiHeader.biPlanes = 1;
            sbmi.bmiHeader.biBitCount = 32;
            sbmi.bmiHeader.biCompression = BI_RGB;
            void* sbits = nullptr;
            HBITMAP sdib = CreateDIBSection(nullptr, &sbmi, DIB_RGB_COLORS,
                                            &sbits, nullptr, 0);
            if (!sdib || !sbits) {
                if (sdib) DeleteObject(sdib);
                return;
            }
            BYTE* spx = static_cast<BYTE*>(sbits);
            memset(spx, 0, static_cast<size_t>(rw) * rh * 4);
            float hw = rw * 0.5f, hh = rh * 0.5f;
            float r = std::min(static_cast<float>(rad), std::min(hw, hh));
            BYTE cR = GetRValue(col), cG = GetGValue(col), cB = GetBValue(col);
            BYTE bR = GetRValue(bdCol), bG = GetGValue(bdCol),
                 bB = GetBValue(bdCol);
            float aF = alpha / 255.0f, baF = bdAlpha / 255.0f;
            for (int y = 0; y < rh; y++) {
                float fy = (y + 0.5f) - hh;
                BYTE* row = spx + static_cast<size_t>(y) * rw * 4;
                for (int x = 0; x < rw; x++) {
                    float fx = (x + 0.5f) - hw;
                    float qx = fabsf(fx) - hw + r + 0.5f;
                    float qy = fabsf(fy) - hh + r + 0.5f;
                    float d = sqrtf(std::max(0.0f, qx) * std::max(0.0f, qx) +
                                    std::max(0.0f, qy) * std::max(0.0f, qy)) +
                              std::min(std::max(qx, qy), 0.0f) - r;
                    float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    if (cov <= 0.0f) continue;
                    BYTE* p = row + x * 4;
                    float fa = cov * aF;
                    p[0] = static_cast<BYTE>(cB * fa);
                    p[1] = static_cast<BYTE>(cG * fa);
                    p[2] = static_cast<BYTE>(cR * fa);
                    p[3] = static_cast<BYTE>(255.0f * fa);
                    if (bdW > 0 && bdAlpha > 0) {
                        float inD = d + bdW;
                        float edgeCov = cov * std::clamp(0.5f + inD, 0.0f, 1.0f);
                        float ea = edgeCov * baF;
                        if (ea > 0.0f) {
                            float inv = 1.0f - ea;
                            p[0] = static_cast<BYTE>(bB * ea + p[0] * inv);
                            p[1] = static_cast<BYTE>(bG * ea + p[1] * inv);
                            p[2] = static_cast<BYTE>(bR * ea + p[2] * inv);
                            p[3] = static_cast<BYTE>(255.0f * ea + p[3] * inv);
                        }
                    }
                }
            }
            HDC sm = CreateCompatibleDC(canvasDc);
            HGDIOBJ os = SelectObject(sm, sdib);
            BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            GdiAlphaBlend(canvasDc, rx, ry, rw, rh, sm, 0, 0, rw, rh, bf);
            SelectObject(sm, os);
            DeleteDC(sm);
            DeleteObject(sdib);
        };

        // Helper to render one complete split-flap digit card into a 32bpp DIB.
        auto renderDigitCard = [&](int digit, int cw, int ch, int rad,
                                   HBITMAP* outDib, void** outBits) {
            BITMAPINFO cbmi = {};
            cbmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            cbmi.bmiHeader.biWidth = cw;
            cbmi.bmiHeader.biHeight = -ch;
            cbmi.bmiHeader.biPlanes = 1;
            cbmi.bmiHeader.biBitCount = 32;
            cbmi.bmiHeader.biCompression = BI_RGB;
            void* cbits = nullptr;
            HBITMAP cdib = CreateDIBSection(nullptr, &cbmi, DIB_RGB_COLORS,
                                            &cbits, nullptr, 0);
            if (!cdib || !cbits) {
                if (cdib) DeleteObject(cdib);
                *outDib = nullptr;
                *outBits = nullptr;
                return;
            }
            BYTE* cpx = static_cast<BYTE*>(cbits);
            memset(cpx, 0, static_cast<size_t>(cw) * ch * 4);
            float hw = cw * 0.5f, hh = ch * 0.5f;
            float r = std::min(static_cast<float>(rad), std::min(hw, hh));
            // Card subtle vertical split-flap lighting gradient.
            for (int y = 0; y < ch; y++) {
                float fy = (y + 0.5f) - hh;
                float topNorm = static_cast<float>(y) / std::max(1, ch - 1);
                bool upper = (y < ch / 2);
                BYTE baseR, baseG, baseB;
                if (light) {
                    float lum = upper ? (255.0f - topNorm * 6.0f)
                                      : (242.0f + (1.0f - topNorm) * 8.0f);
                    baseR = static_cast<BYTE>(std::clamp(lum, 0.0f, 255.0f));
                    baseG = static_cast<BYTE>(std::clamp(lum + 1.0f, 0.0f, 255.0f));
                    baseB = static_cast<BYTE>(std::clamp(lum + 3.0f, 0.0f, 255.0f));
                } else {
                    float lum = upper ? (33.0f - topNorm * 14.0f)
                                      : (20.0f + (1.0f - topNorm) * 6.0f);
                    baseR = static_cast<BYTE>(lum);
                    baseG = static_cast<BYTE>(lum + 3.0f);
                    baseB = static_cast<BYTE>(lum + 10.0f);
                }
                BYTE* row = cpx + static_cast<size_t>(y) * cw * 4;
                for (int x = 0; x < cw; x++) {
                    float fx = (x + 0.5f) - hw;
                    float qx = fabsf(fx) - hw + r + 0.5f;
                    float qy = fabsf(fy) - hh + r + 0.5f;
                    float d = sqrtf(std::max(0.0f, qx) * std::max(0.0f, qx) +
                                    std::max(0.0f, qy) * std::max(0.0f, qy)) +
                              std::min(std::max(qx, qy), 0.0f) - r;
                    float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    if (cov <= 0.0f) continue;
                    BYTE* p = row + x * 4;
                    float bR = baseR, bG = baseG, bB = baseB;
                    if (light) {
                        if (d > -1.25f) { bR -= 24; bG -= 22; bB -= 18; }
                    } else if (y == 1) {
                        bR += 26; bG += 28; bB += 32;
                    }
                    p[0] = static_cast<BYTE>(std::clamp(bB, 0.0f, 255.0f) * cov);
                    p[1] = static_cast<BYTE>(std::clamp(bG, 0.0f, 255.0f) * cov);
                    p[2] = static_cast<BYTE>(std::clamp(bR, 0.0f, 255.0f) * cov);
                    p[3] = static_cast<BYTE>(255.0f * cov);
                }
            }

            // Draw digit dead-center optically across the horizontal hinge seam.
            HDC cm = CreateCompatibleDC(canvasDc);
            HGDIOBJ oc = SelectObject(cm, cdib);
            SetBkMode(cm, TRANSPARENT);
            SetTextColor(cm, light ? RGB(26, 30, 40) : RGB(240, 243, 248));
            int fontPx = -static_cast<int>(ch * 0.86f);
            HFONT df = CreateClockFont(
                fontPx, FW_BOLD,
                cfg.fontFamily.empty() ? L"Segoe UI Variable Display"
                                       : cfg.fontFamily);
            HGDIOBJ odf = df ? SelectObject(cm, df) : nullptr;
            WCHAR chBuf[2] = {static_cast<WCHAR>(L'0' + std::clamp(digit, 0, 9)),
                              L'\0'};
            // Measure exact glyph ink vertical center using a scratch DIB so
            // font descender padding never pushes digits below the hinge seam!
            int inkCenterY = ch / 2;
            {
                BITMAPINFO mbmi = {};
                mbmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                mbmi.bmiHeader.biWidth = cw;
                mbmi.bmiHeader.biHeight = -ch;
                mbmi.bmiHeader.biPlanes = 1;
                mbmi.bmiHeader.biBitCount = 32;
                mbmi.bmiHeader.biCompression = BI_RGB;
                void* mbits = nullptr;
                HBITMAP mdib = CreateDIBSection(nullptr, &mbmi, DIB_RGB_COLORS,
                                                &mbits, nullptr, 0);
                if (mdib && mbits) {
                    memset(mbits, 0, static_cast<size_t>(cw) * ch * 4);
                    HDC mm = CreateCompatibleDC(canvasDc);
                    HGDIOBJ om = SelectObject(mm, mdib);
                    HGDIOBJ omf = df ? SelectObject(mm, df) : nullptr;
                    SetBkMode(mm, TRANSPARENT);
                    SetTextColor(mm, RGB(255, 255, 255));
                    RECT mr = {0, 0, cw, ch};
                    CallRawDrawTextW(mm, chBuf, 1, &mr,
                                     DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                         DT_NOPREFIX);
                    GdiFlush();
                    const BYTE* mpx = static_cast<const BYTE*>(mbits);
                    int minY = ch, maxY = -1;
                    for (int y = 0; y < ch; y++) {
                        const BYTE* row = mpx + static_cast<size_t>(y) * cw * 4;
                        for (int x = 0; x < cw; x++) {
                            if (row[x * 4 + 2] > 60) {
                                if (y < minY) minY = y;
                                if (y > maxY) maxY = y;
                                break;
                            }
                        }
                    }
                    if (maxY >= minY) {
                        inkCenterY = (minY + maxY) / 2;
                    }
                    if (omf) SelectObject(mm, omf);
                    SelectObject(mm, om);
                    DeleteDC(mm);
                }
                if (mdib) DeleteObject(mdib);
            }
            int shiftY = (ch / 2) - inkCenterY;
            RECT dr = {0, shiftY, cw, ch + shiftY};
            CallRawDrawTextW(cm, chBuf, 1, &dr,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                 DT_NOPREFIX | DT_NOCLIP);
            if (odf) SelectObject(cm, odf);
            if (df) DeleteObject(df);
            SelectObject(cm, oc);
            DeleteDC(cm);

            // Re-stamp crisp alpha over digit pixels (GDI ClearType clears alpha!).
            for (int y = 0; y < ch; y++) {
                float fy = (y + 0.5f) - hh;
                BYTE* row = cpx + static_cast<size_t>(y) * cw * 4;
                for (int x = 0; x < cw; x++) {
                    float fx = (x + 0.5f) - hw;
                    float qx = fabsf(fx) - hw + r + 0.5f;
                    float qy = fabsf(fy) - hh + r + 0.5f;
                    float d = sqrtf(std::max(0.0f, qx) * std::max(0.0f, qx) +
                                    std::max(0.0f, qy) * std::max(0.0f, qy)) +
                              std::min(std::max(qx, qy), 0.0f) - r;
                    float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    row[x * 4 + 3] = static_cast<BYTE>(255.0f * cov);
                }
            }
            *outDib = cdib;
            *outBits = cbits;
        };

        // Blit a horizontal band of a 32bpp card DIB scaled vertically with shading.
        auto blitFlapHalf = [&](const BYTE* src,
                                int cw,
                                int ch,
                                int srcY0,
                                int srcY1,
                                int dstX,
                                int dstY0,
                                int dstY1,
                                float shade) {
            if (!src || dstY1 <= dstY0 || srcY1 <= srcY0) return;
            int yStart = std::max(0, dstY0);
            int yEnd = std::min(h, dstY1);
            float dstH = static_cast<float>(dstY1 - dstY0);
            float srcH = static_cast<float>(srcY1 - srcY0);
            for (int y = yStart; y < yEnd; y++) {
                float v = (y - dstY0 + 0.5f) / dstH;
                int sy = std::clamp(srcY0 + static_cast<int>(v * srcH), srcY0,
                                    srcY1 - 1);
                const BYTE* srow = src + static_cast<size_t>(sy) * cw * 4;
                BYTE* drow = px + static_cast<size_t>(y) * w * 4;
                for (int x = 0; x < cw; x++) {
                    int dx = dstX + x;
                    if (dx < 0 || dx >= w) continue;
                    const BYTE* sp = srow + x * 4;
                    float a = sp[3] / 255.0f;
                    if (a <= 0.0f) continue;
                    BYTE* dp = drow + dx * 4;
                    float inv = 1.0f - a;
                    dp[0] = static_cast<BYTE>(
                        std::clamp(sp[0] * shade + dp[0] * inv, 0.0f, 255.0f));
                    dp[1] = static_cast<BYTE>(
                        std::clamp(sp[1] * shade + dp[1] * inv, 0.0f, 255.0f));
                    dp[2] = static_cast<BYTE>(
                        std::clamp(sp[2] * shade + dp[2] * inv, 0.0f, 255.0f));
                    dp[3] = 255;
                }
            }
        };

        // 2. Geometry for 4 flip cards (MM : SS).
        int cardH = std::clamp(static_cast<int>(h * 0.44f), ScaleDpi(150, dpi),
                               ScaleDpi(380, dpi));
        int cardW = static_cast<int>(cardH * 0.66f);
        int digitGap = std::max(8, cardW / 12);
        int colonW = std::max(26, cardW / 4);
        int totalW = cardW * 4 + digitGap * 2 + colonW;
        if (totalW > w - ScaleDpi(80, dpi)) {
            float scale = static_cast<float>(w - ScaleDpi(80, dpi)) / totalW;
            cardW = static_cast<int>(cardW * scale);
            cardH = static_cast<int>(cardH * scale);
            digitGap = std::max(6, cardW / 12);
            colonW = std::max(18, cardW / 4);
            totalW = cardW * 4 + digitGap * 2 + colonW;
        }
        int rad = std::max(14, cardW / 10);
        int startX = (w - totalW) / 2;
        int cardY = (h - cardH) / 2 - static_cast<int>(h * 0.02f);
        int halfH = cardH / 2;
        int xs[4] = {startX, startX + cardW + digitGap,
                     startX + cardW * 2 + digitGap + colonW,
                     startX + cardW * 3 + digitGap * 2 + colonW};

        // 3. Draw ambient shadows behind all 4 cards + flip animation!
        for (int i = 0; i < 4; i++) {
            fillRounded(xs[i] - (light ? 8 : 6), cardY + (light ? 14 : 12),
                        cardW + (light ? 16 : 12), cardH + (light ? 8 : 6),
                        rad + 8, light ? RGB(30, 42, 64) : RGB(0, 0, 0),
                        light ? 30 : 120);
            if (light) {
                fillRounded(xs[i] - 2, cardY + 5, cardW + 4, cardH + 2, rad + 2,
                            RGB(24, 34, 52), 20);
            }
        }
        for (int i = 0; i < 4; i++) {
            const PomodoroDigitFlip& df = rt.digits[i];
            int oldD = df.oldVal, newD = df.newVal;
            float t = 1.0f;
            if (df.flipping && nowMs >= df.startMs) {
                t = std::clamp(
                    static_cast<float>(nowMs - df.startMs) / kFlipDurationMs,
                    0.0f, 1.0f);
            }
            bool isFlipping = df.flipping && t < 1.0f && (oldD != newD);

            HBITMAP oldDib = nullptr, newDib = nullptr;
            void *oldBits = nullptr, *newBits = nullptr;
            renderDigitCard(newD, cardW, cardH, rad, &newDib, &newBits);
            if (isFlipping) {
                renderDigitCard(oldD, cardW, cardH, rad, &oldDib, &oldBits);
            }

            if (!isFlipping) {
                blitFlapHalf(static_cast<const BYTE*>(newBits), cardW, cardH, 0,
                             halfH, xs[i], cardY, cardY + halfH, 1.0f);
                blitFlapHalf(static_cast<const BYTE*>(newBits), cardW, cardH,
                             halfH, cardH, xs[i], cardY + halfH, cardY + cardH,
                             0.96f);
            } else if (t < 0.5f) {
                // First half: NEW top revealed behind, OLD bottom stays, OLD top folds down.
                float p = t * 2.0f;  // 0..1
                float eased = p * p;  // Accelerates gently into hinge!
                float foldH = std::max(1.0f, halfH * (1.0f - eased));
                float shadeTop = 1.0f - 0.52f * eased;
                blitFlapHalf(static_cast<const BYTE*>(newBits), cardW, cardH, 0,
                             halfH, xs[i], cardY, cardY + halfH, 0.90f);
                blitFlapHalf(static_cast<const BYTE*>(oldBits), cardW, cardH,
                             halfH, cardH, xs[i], cardY + halfH, cardY + cardH,
                             0.95f);
                blitFlapHalf(static_cast<const BYTE*>(oldBits), cardW, cardH, 0,
                             halfH, xs[i],
                             cardY + halfH - static_cast<int>(foldH + 0.5f),
                             cardY + halfH, shadeTop);
            } else {
                // Second half: NEW top static, OLD bottom behind (shadowed), NEW bottom unfolds down.
                float p = (t - 0.5f) * 2.0f;  // 0..1
                float eased = 1.0f - (1.0f - p) * (1.0f - p);  // Smooth settle!
                float foldH = std::max(1.0f, halfH * eased);
                float shadeBot = 0.58f + 0.38f * eased;
                blitFlapHalf(static_cast<const BYTE*>(newBits), cardW, cardH, 0,
                             halfH, xs[i], cardY, cardY + halfH, 1.0f);
                blitFlapHalf(static_cast<const BYTE*>(oldBits), cardW, cardH,
                             halfH, cardH, xs[i], cardY + halfH, cardY + cardH,
                             0.68f);
                blitFlapHalf(static_cast<const BYTE*>(newBits), cardW, cardH,
                             halfH, cardH, xs[i], cardY + halfH,
                             cardY + halfH + static_cast<int>(foldH + 0.5f),
                             shadeBot);
            }

            // Top phase-tinted ambient bevel glow along the flip card top edge.
            fillRounded(xs[i] + rad / 2, cardY, cardW - rad, 2, 1, accent, 55);

            // Crisp split-flap hairline hinge seam + realistic dynamic shadow
            // cast on the lower half while the top flap folds downward.
            int seamY = cardY + halfH;
            if (isFlipping && t < 0.5f) {
                float p = t * 2.0f;
                int castH = static_cast<int>(halfH * 0.45f * p);
                for (int sy = seamY; sy < std::min(h, seamY + castH); sy++) {
                    float f = 1.0f - static_cast<float>(sy - seamY) /
                                         std::max(1, castH);
                    float dim = 1.0f - 0.36f * p * f;
                    BYTE* drow = px + static_cast<size_t>(sy) * w * 4;
                    for (int x = xs[i]; x < xs[i] + cardW; x++) {
                        if (x < 0 || x >= w) continue;
                        BYTE* dp = drow + x * 4;
                        dp[0] = static_cast<BYTE>(dp[0] * dim);
                        dp[1] = static_cast<BYTE>(dp[1] * dim);
                        dp[2] = static_cast<BYTE>(dp[2] * dim);
                    }
                }
            }
            for (int sy = seamY - 1; sy <= seamY + 1; sy++) {
                if (sy < 0 || sy >= h) continue;
                BYTE* drow = px + static_cast<size_t>(sy) * w * 4;
                for (int x = xs[i]; x < xs[i] + cardW; x++) {
                    if (x < 0 || x >= w) continue;
                    BYTE* dp = drow + x * 4;
                    if (light) {
                        if (sy == seamY) {
                            dp[0] = 212; dp[1] = 206; dp[2] = 202;
                        } else {
                            dp[0] = static_cast<BYTE>(dp[0] * 0.94f);
                            dp[1] = static_cast<BYTE>(dp[1] * 0.94f);
                            dp[2] = static_cast<BYTE>(dp[2] * 0.94f);
                        }
                    } else {
                        BYTE col = (sy == seamY) ? 5 : 10;
                        dp[0] = (sy == seamY) ? col : static_cast<BYTE>(dp[0] * 0.62f);
                        dp[1] = (sy == seamY) ? col : static_cast<BYTE>(dp[1] * 0.62f);
                        dp[2] = (sy == seamY) ? col : static_cast<BYTE>(dp[2] * 0.62f);
                    }
                }
            }
            COLORREF notchCol = light ? RGB(206, 212, 224) : RGB(7, 9, 13);
            fillRounded(xs[i] - 2, seamY - 7, 5, 14, 2, notchCol, 255);
            fillRounded(xs[i] + cardW - 3, seamY - 7, 5, 14, 2, notchCol, 255);

            if (oldDib) DeleteObject(oldDib);
            if (newDib) DeleteObject(newDib);
        }

        // Pulsing center colon dots.
        int colonCx = xs[1] + cardW + colonW / 2;
        int dotR = std::max(5, cardH / 26);
        BYTE colonA = (!rt.running || ((nowMs / 500) % 2 == 0)) ? 220 : 85;
        fillRounded(colonCx - dotR, cardY + cardH / 3 - dotR, dotR * 2,
                    dotR * 2, dotR, accent, colonA);
        fillRounded(colonCx - dotR, cardY + (cardH * 2) / 3 - dotR, dotR * 2,
                    dotR * 2, dotR, accent, colonA);

        // 4. Thin sleek progress hairline below cards.
        int barTop = cardY + cardH + ScaleDpi(28, dpi);
        int barH = std::max(3, ScaleDpi(4, dpi));
        fillRounded(startX, barTop, totalW, barH, barH / 2,
                    light ? RGB(0, 0, 0) : RGB(255, 255, 255),
                    light ? 24 : 24);
        if (rt.totalSec > 0) {
            float prog = std::clamp(
                1.0f - static_cast<float>(rt.remainingSec) / rt.totalSec, 0.0f,
                1.0f);
            int fillW = static_cast<int>(totalW * prog + 0.5f);
            if (fillW >= 3) {
                fillRounded(startX, barTop, fillW, barH, barH / 2, accent, 235);
            }
        }

        // 5. Top mode switcher pill + 4 session cycle dots.
        COLORREF pillBg = light ? RGB(255, 255, 255) : RGB(20, 24, 34);
        COLORREF pillBd = light ? RGB(0, 0, 0) : RGB(255, 255, 255);
        BYTE pillBdA = static_cast<BYTE>((light ? 20 : 34) * controlsAlpha);
        COLORREF inactiveFg = light ? RGB(52, 58, 72) : RGB(220, 226, 238);
        COLORREF heroFg = light ? RGB(255, 255, 255) : RGB(10, 14, 22);
        COLORREF hovFill = light ? RGB(0, 0, 0) : RGB(255, 255, 255);

        BYTE cAlpha = static_cast<BYTE>(
            std::clamp(controlsAlpha * 255.0f + 0.5f, 0.0f, 255.0f));
        const WCHAR* tabLabels[3] = {L"Focus", L"Short Break", L"Long Break"};
        int tabW = ScaleDpi(108, dpi);
        int tabH = ScaleDpi(34, dpi);
        int tabGap = ScaleDpi(6, dpi);
        int tabsTotalW = tabW * 3 + tabGap * 2 + ScaleDpi(12, dpi);
        int tabsX = (w - tabsTotalW) / 2;
        int tabsY = std::max(ScaleDpi(20, dpi), cardY - ScaleDpi(108, dpi));
        fillRounded(tabsX, tabsY, tabsTotalW, tabH + ScaleDpi(10, dpi),
                    (tabH + ScaleDpi(10, dpi)) / 2, pillBg,
                    static_cast<BYTE>((light ? 225 : 190) * controlsAlpha),
                    pillBd, pillBdA, 1);

        HFONT tabFont = CreateCustomFont(-MulDiv(11, dpi, 72), FW_BOLD,
                                         cfg.fontFamily, false, false);
        HGDIOBJ oldTf = tabFont ? SelectObject(canvasDc, tabFont) : nullptr;
        for (int i = 0; i < 3; i++) {
            RECT tr = {tabsX + ScaleDpi(6, dpi) + i * (tabW + tabGap),
                       tabsY + ScaleDpi(5, dpi),
                       tabsX + ScaleDpi(6, dpi) + i * (tabW + tabGap) + tabW,
                       tabsY + ScaleDpi(5, dpi) + tabH};
            if (outCtrlRects) outCtrlRects[i] = tr;
            bool active = (static_cast<int>(rt.phase) == i);
            bool hov = (hoveredCtrl == i);
            if (active) {
                fillRounded(tr.left, tr.top, tr.right - tr.left,
                            tr.bottom - tr.top, tabH / 2, accent,
                            static_cast<BYTE>(std::max(140, static_cast<int>(cAlpha))));
            } else if (hov) {
                fillRounded(tr.left, tr.top, tr.right - tr.left,
                            tr.bottom - tr.top, tabH / 2, hovFill,
                            static_cast<BYTE>((light ? 18 : 28) * controlsAlpha));
            }
            SetTextColor(canvasDc, active ? heroFg : inactiveFg);
            CallRawDrawTextW(canvasDc, tabLabels[i], -1, &tr,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                 DT_NOPREFIX);
        }

        // Session cycle dots (● ● ○ ○) + subtle tracked phase caption.
        int dotsY = tabsY + tabH + ScaleDpi(24, dpi);
        int dotGap = ScaleDpi(16, dpi);
        int dotSz = ScaleDpi(8, dpi);
        int dotsStartX = w / 2 - (3 * dotGap) / 2;
        for (int i = 0; i < 4; i++) {
            bool filled = (i < rt.completedFocus);
            fillRounded(dotsStartX + i * dotGap - dotSz / 2, dotsY - dotSz / 2,
                        dotSz, dotSz, dotSz / 2,
                        filled ? accent : (light ? RGB(0, 0, 0) : RGB(255, 255, 255)),
                        filled ? 235 : (light ? 34 : 42));
        }
        {
            WCHAR capBuf[64] = {};
            if (rt.phase == PomodoroPhase::Focus) {
                swprintf_s(capBuf, L"FOCUS SESSION · %d OF 4",
                           (rt.completedFocus % 4) + 1);
            } else if (rt.phase == PomodoroPhase::ShortBreak) {
                wcscpy_s(capBuf, L"SHORT BREAK · BREATHE & RESET");
            } else {
                wcscpy_s(capBuf, L"LONG BREAK · RECHARGE");
            }
            HFONT cf = CreateCustomFont(-MulDiv(9, dpi, 72), FW_BOLD,
                                        cfg.fontFamily, false, false);
            HGDIOBJ ocf = cf ? SelectObject(canvasDc, cf) : nullptr;
            RECT cr = {0, dotsY + ScaleDpi(10, dpi), w,
                       dotsY + ScaleDpi(28, dpi)};
            SetTextColor(canvasDc, light ? RGB(104, 114, 132)
                                         : RGB(144, 152, 170));
            DrawTrackedTextW(canvasDc, capBuf, -1, cr,
                             std::max(1, ScaleDpi(2, dpi)), DT_CENTER);
            if (ocf) SelectObject(canvasDc, ocf);
            if (cf) DeleteObject(cf);
            if (tabFont) SelectObject(canvasDc, tabFont);
        }

        // 6. Bottom frosted control dock (-5m | Reset | Start/Pause | Skip | +5m | Exit).
        struct BtnDef { int id; const wchar_t* label; int width; bool hero; };
        BtnDef btns[6] = {
            {kCtrlMinus5, L"-5m", 62, false},
            {kCtrlReset, L"Reset", 76, false},
            {kCtrlToggleRun, rt.running ? L"Pause" : L"Start", 118, true},
            {kCtrlSkip, L"Skip", 72, false},
            {kCtrlPlus5, L"+5m", 62, false},
            {kCtrlExit, L"Exit", 72, false},
        };
        int btnH = ScaleDpi(42, dpi);
        int bGap = ScaleDpi(8, dpi);
        int dockInnerW = 0;
        for (int i = 0; i < 6; i++) {
            dockInnerW += ScaleDpi(btns[i].width, dpi) + (i > 0 ? bGap : 0);
        }
        int dockPad = ScaleDpi(8, dpi);
        int dockW = dockInnerW + dockPad * 2;
        int dockH = btnH + dockPad * 2;
        int dockX = (w - dockW) / 2;
        int dockY = std::min(h - dockH - ScaleDpi(30, dpi),
                             barTop + ScaleDpi(44, dpi));
        fillRounded(dockX, dockY, dockW, dockH, dockH / 2, pillBg,
                    static_cast<BYTE>((light ? 232 : 205) * controlsAlpha),
                    pillBd, pillBdA, 1);

        int bx = dockX + dockPad;
        for (int i = 0; i < 6; i++) {
            int bw = ScaleDpi(btns[i].width, dpi);
            RECT br = {bx, dockY + dockPad, bx + bw, dockY + dockPad + btnH};
            if (outCtrlRects) outCtrlRects[btns[i].id] = br;
            bool hov = (hoveredCtrl == btns[i].id);
            if (btns[i].hero) {
                fillRounded(br.left, br.top, bw, btnH, btnH / 2, accent,
                            static_cast<BYTE>(
                                (hov ? 255 : 230) * controlsAlpha));
                SetTextColor(canvasDc, heroFg);
            } else {
                if (hov) {
                    fillRounded(br.left, br.top, bw, btnH, btnH / 2, hovFill,
                                static_cast<BYTE>((light ? 18 : 38) * controlsAlpha));
                }
                SetTextColor(canvasDc, inactiveFg);
            }
            CallRawDrawTextW(canvasDc, btns[i].label, -1, &br,
                             DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                                 DT_NOPREFIX);
            bx += bw + bGap;
        }

        // Subtle keyboard hint footer.
        HFONT hf = CreateCustomFont(-MulDiv(8, dpi, 72), FW_NORMAL,
                                    cfg.fontFamily, false, false);
        if (hf) SelectObject(canvasDc, hf);
        RECT hr = {0, h - ScaleDpi(26, dpi), w, h - ScaleDpi(6, dpi)};
        SetTextColor(canvasDc, light ? RGB(118, 126, 142)
                                     : RGB(112, 120, 138));
        CallRawDrawTextW(
            canvasDc,
            L"Space: Start/Pause  ·  R: Reset  ·  S: Skip  ·  L: Light/Dark  ·  Right-Click: Font  ·  Esc: Exit",
            -1, &hr, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);

        if (oldTf) SelectObject(canvasDc, oldTf);
        if (tabFont) DeleteObject(tabFont);
        if (hf) DeleteObject(hf);

        BitBlt(hdc, 0, 0, w, h, canvasDc, 0, 0, SRCCOPY);
        SelectObject(canvasDc, oldCanvasBmp);
        DeleteDC(canvasDc);
        DeleteObject(dib);
    }

private:
    static constexpr LPCWSTR kClassName = L"DSC_PomodoroFlipOverlay_v1";

    void FreeSurface() {
        m_hoveredCtrl = kCtrlNone;
        memset(m_ctrlRects, 0, sizeof(m_ctrlRects));
    }

    int HitCtrl(POINT pt) const {
        for (int i = 0; i < kCtrlCount; i++) {
            if (PtInRect(&m_ctrlRects[i], pt)) {
                return i;
            }
        }
        return kCtrlNone;
    }

    void ExecuteControl(int ctrl) {
        if (!m_manager) return;
        ULONGLONG now = GetTickCount64();
        PomodoroRuntime& rt = m_manager->m_pomodoro;
        const FocusWidgetState& cfg = m_manager->m_focus;
        switch (ctrl) {
            case kCtrlTabFocus:
                rt.SetPhase(PomodoroPhase::Focus, cfg, true, now);
                break;
            case kCtrlTabShort:
                rt.SetPhase(PomodoroPhase::ShortBreak, cfg, true, now);
                break;
            case kCtrlTabLong:
                rt.SetPhase(PomodoroPhase::LongBreak, cfg, true, now);
                break;
            case kCtrlMinus5:
                rt.AdjustMinutes(-5, now);
                break;
            case kCtrlPlus5:
                rt.AdjustMinutes(5, now);
                break;
            case kCtrlReset:
                rt.Reset(cfg, now);
                break;
            case kCtrlToggleRun:
                rt.ToggleRun(now);
                break;
            case kCtrlSkip:
                rt.AdvancePhase(cfg, now, false);
                break;
            case kCtrlExit:
                Close();
                return;
            default:
                return;
        }
        if (m_onStateChanged) m_onStateChanged();
        if (m_hwnd) InvalidateRect(m_hwnd, nullptr, FALSE);
    }

    LRESULT HandleMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps = {};
                HDC hdc = BeginPaint(hWnd, &ps);
                RECT rc = {};
                GetClientRect(hWnd, &rc);
                if (m_manager) {
                    int dpi = GetWindowDpiSafe(hWnd);
                    PaintFlipClockScene(hdc, rc.right - rc.left,
                                        rc.bottom - rc.top, m_manager->m_focus,
                                        m_manager->m_pomodoro, GetTickCount64(),
                                        m_hoveredCtrl, m_controlsAlpha, dpi,
                                        m_ctrlRects);
                }
                EndPaint(hWnd, &ps);
                return 0;
            }
            case WM_MOUSEMOVE: {
                m_lastMoveMs = GetTickCount64();
                m_controlsAlpha = 1.0f;
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hov = HitCtrl(pt);
                if (hov != m_hoveredCtrl) {
                    m_hoveredCtrl = hov;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                SetCursor(LoadCursorW(nullptr,
                                      hov != kCtrlNone ? IDC_HAND : IDC_ARROW));
                return 0;
            }
            case WM_SETCURSOR:
                if (LOWORD(lParam) == HTCLIENT) {
                    POINT pt = {};
                    GetCursorPos(&pt);
                    ScreenToClient(hWnd, &pt);
                    SetCursor(LoadCursorW(
                        nullptr,
                        HitCtrl(pt) != kCtrlNone ? IDC_HAND : IDC_ARROW));
                    return TRUE;
                }
                break;
            case WM_RBUTTONDOWN: {
                if (!m_manager) break;
                m_lastMoveMs = GetTickCount64();
                m_controlsAlpha = 1.0f;
                HMENU menu = CreatePopupMenu();
                if (!menu) break;
                AppendMenuW(
                    menu,
                    MF_STRING |
                        (m_manager->m_focus.lightMode ? MF_CHECKED : 0),
                    5000, L"Light mode");
                AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
                static constexpr PCWSTR kFlipFonts[] = {
                    L"Segoe UI Variable Display",
                    L"Bahnschrift",
                    L"Georgia",
                    L"Cascadia Mono",
                    L"Consolas",
                    L"Impact",
                    L"Trebuchet MS",
                };
                for (UINT i = 0; i < ARRAYSIZE(kFlipFonts); i++) {
                    AppendMenuW(
                        menu,
                        MF_STRING |
                            (EqualsIgnoreCase(m_manager->m_focus.fontFamily,
                                              kFlipFonts[i])
                                 ? MF_CHECKED
                                 : 0),
                        5001 + i, kFlipFonts[i]);
                }
                AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
                AppendMenuW(menu, MF_STRING, 5020,
                            L"Choose any installed font...");
                POINT sp = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hWnd, &sp);
                UINT cmd = TrackPopupMenuEx(
                    menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, sp.x, sp.y, hWnd,
                    nullptr);
                DestroyMenu(menu);
                if (cmd == 5000) {
                    m_manager->m_focus.lightMode =
                        !m_manager->m_focus.lightMode;
                    m_manager->SaveNow();
                    InvalidateRect(hWnd, nullptr, FALSE);
                } else if (cmd >= 5001 && cmd < 5001 + ARRAYSIZE(kFlipFonts)) {
                    m_manager->m_focus.fontFamily = kFlipFonts[cmd - 5001];
                    m_manager->SaveNow();
                    InvalidateRect(hWnd, nullptr, FALSE);
                } else if (cmd == 5020) {
                    LOGFONTW lf = {};
                    lf.lfHeight = -32;
                    lf.lfWeight = FW_BOLD;
                    wcsncpy_s(lf.lfFaceName, ARRAYSIZE(lf.lfFaceName),
                              m_manager->m_focus.fontFamily.c_str(), _TRUNCATE);
                    CHOOSEFONTW cf = {};
                    cf.lStructSize = sizeof(cf);
                    cf.hwndOwner = hWnd;
                    cf.lpLogFont = &lf;
                    cf.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT |
                               CF_NOVERTFONTS;
                    if (ChooseFontW(&cf) && lf.lfFaceName[0]) {
                        m_manager->m_focus.fontFamily = lf.lfFaceName;
                        m_manager->SaveNow();
                        InvalidateRect(hWnd, nullptr, FALSE);
                    }
                }
                return 0;
            }
            case WM_LBUTTONDOWN: {
                m_lastMoveMs = GetTickCount64();
                m_controlsAlpha = 1.0f;
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hit = HitCtrl(pt);
                if (hit != kCtrlNone) {
                    ExecuteControl(hit);
                    return 0;
                }
                break;
            }
            case WM_KEYDOWN: {
                m_lastMoveMs = GetTickCount64();
                m_controlsAlpha = 1.0f;
                bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                switch (wParam) {
                    case VK_ESCAPE:
                    case VK_F11:
                        Close();
                        return 0;
                    case VK_SPACE:
                        ExecuteControl(kCtrlToggleRun);
                        return 0;
                    case 'R':
                        ExecuteControl(kCtrlReset);
                        return 0;
                    case 'S':
                        ExecuteControl(kCtrlSkip);
                        return 0;
                    case 'L':
                        if (m_manager) {
                            m_manager->m_focus.lightMode =
                                !m_manager->m_focus.lightMode;
                            m_manager->SaveNow();
                            InvalidateRect(hWnd, nullptr, FALSE);
                        }
                        return 0;
                    case '1':
                        ExecuteControl(kCtrlTabFocus);
                        return 0;
                    case '2':
                        ExecuteControl(kCtrlTabShort);
                        return 0;
                    case '3':
                        ExecuteControl(kCtrlTabLong);
                        return 0;
                    case VK_LEFT:
                    case VK_OEM_MINUS:
                    case VK_SUBTRACT:
                        if (m_manager) {
                            m_manager->m_pomodoro.AdjustMinutes(
                                shift ? -5 : -1, GetTickCount64());
                            if (m_onStateChanged) m_onStateChanged();
                            InvalidateRect(hWnd, nullptr, FALSE);
                        }
                        return 0;
                    case VK_RIGHT:
                    case VK_OEM_PLUS:
                    case VK_ADD:
                        if (m_manager) {
                            m_manager->m_pomodoro.AdjustMinutes(
                                shift ? 5 : 1, GetTickCount64());
                            if (m_onStateChanged) m_onStateChanged();
                            InvalidateRect(hWnd, nullptr, FALSE);
                        }
                        return 0;
                    default:
                        break;
                }
                break;
            }
            case WM_TIMER: {
                if (wParam == kPomodoroOverlayTimerId && m_manager) {
                    ULONGLONG now = GetTickCount64();
                    bool completed = false;
                    bool ticked = m_manager->m_pomodoro.Tick(
                        now, m_manager->m_focus, &completed);
                    bool flipping = m_manager->m_pomodoro.IsAnyFlipping(now);
                    float targetA = (m_manager->m_pomodoro.running &&
                                     now > m_lastMoveMs + 3200)
                                        ? 0.35f
                                        : 1.0f;
                    bool fading = fabsf(targetA - m_controlsAlpha) > 0.01f;
                    if (fading) {
                        m_controlsAlpha += (targetA - m_controlsAlpha) * 0.14f;
                        if (fabsf(targetA - m_controlsAlpha) <= 0.01f) {
                            m_controlsAlpha = targetA;
                        }
                    }
                    if (ticked || flipping || fading) {
                        InvalidateRect(hWnd, nullptr, FALSE);
                    }
                    if ((ticked || completed) && m_onStateChanged) {
                        m_onStateChanged();
                    }
                    return 0;
                }
                break;
            }
            case WM_DESTROY:
                KillTimer(hWnd, kPomodoroOverlayTimerId);
                m_hwnd = nullptr;
                break;
            default:
                break;
        }
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    static LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                           UINT msg,
                                           WPARAM wParam,
                                           LPARAM lParam) {
        PomodoroFullscreenOverlay* self = nullptr;
        if (msg == WM_NCCREATE) {
            CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<PomodoroFullscreenOverlay*>(cs->lpCreateParams);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
            if (self) self->m_hwnd = hWnd;
        } else {
            self = reinterpret_cast<PomodoroFullscreenOverlay*>(
                GetWindowLongPtrW(hWnd, GWLP_USERDATA));
        }
        if (self) {
            return self->HandleMessage(hWnd, msg, wParam, lParam);
        }
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    HMODULE m_hMod = nullptr;
    bool m_classRegistered = false;
    HWND m_hwnd = nullptr;
    HWND m_ownerDesktop = nullptr;
    DesktopGroupManager* m_manager = nullptr;
    std::function<void()> m_onStateChanged;
    int m_hoveredCtrl = kCtrlNone;
    RECT m_ctrlRects[kCtrlCount] = {};
    ULONGLONG m_lastMoveMs = 0;
    float m_controlsAlpha = 1.0f;
};

// ---------------------------------------------------------------------------
// DesktopTaskbarAutoHider (hides taskbar on pure desktop; reveals on hover)
// ---------------------------------------------------------------------------

class DesktopTaskbarAutoHider {
public:
    static bool IsIgnoredClass(const wchar_t* cls) {
        if (!cls || !cls[0]) return true;
        static constexpr PCWSTR kIgnored[] = {
            L"Progman",
            L"WorkerW",
            L"Shell_TrayWnd",
            L"Shell_SecondaryTrayWnd",
            L"NotifyIconOverflowWindow",
            L"TopLevelWindowForOverflowXamlIsland",
            L"Windows.UI.Core.CoreWindow",
            L"XamlExplorerHostIslandWindow",
            L"MSCTFIME UI",
            L"IME",
            L"EdgeUiInputTopWndClass",
            L"EdgeUiInputWndClass",
            L"DummyDWMListenerWindow",
            L"MultitaskingViewFrame",
            L"ForegroundStaging",
            L"DSC_PomodoroFlipOverlay_v1",
            L"DSC_ClearMacDock_v1",
            L"DSC_ClearMacDockBlur_v1",
            L"DSC_ClearMacDockPreview_v1",
            L"DSC_ClearMacDockTray_v1",
            L"Chrome_StatusTrayWindow",
            L"CEF-OSC-WIDGET",
            L"Electron_NotifyWindow",
            L"NativeHWNDHost",
            L"TaskListThumbnailWnd",
            L"TaskListOverlayWnd",
            L"SysShadow",
            L"tooltips_class32",
            L"#32768",
            L"Windows.UI.Input.InputSite.WindowClass",
            L"Microsoft.UI.Content.DesktopChildSiteBridge",
            L"Shell_InputSwitchTopLevelWindow",
            L"ApplicationManager_DesktopShellWindow",
            L"PseudoConsoleWindow",
            L"NarratorHelperWindow",
        };
        for (PCWSTR ign : kIgnored) {
            if (_wcsicmp(cls, ign) == 0) return true;
        }
        return false;
    }

    static bool IsShellFlyoutWindow(HWND hwnd) {
        if (!hwnd || !IsWindow(hwnd)) return false;
        WCHAR cls[128] = {};
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
            _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0 ||
            _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
            _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
            _wcsicmp(cls, L"MultitaskingViewFrame") == 0) {
            return true;
        }
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != 0) {
            HANDLE hProc =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (hProc) {
                WCHAR path[MAX_PATH] = {};
                DWORD sz = ARRAYSIZE(path);
                bool match = false;
                if (QueryFullProcessImageNameW(hProc, 0, path, &sz)) {
                    const wchar_t* exe = PathFindFileNameW(path);
                    if (exe &&
                        (_wcsicmp(exe, L"StartMenuExperienceHost.exe") == 0 ||
                         _wcsicmp(exe, L"SearchHost.exe") == 0 ||
                         _wcsicmp(exe, L"SearchApp.exe") == 0 ||
                         _wcsicmp(exe, L"ShellExperienceHost.exe") == 0 ||
                         _wcsicmp(exe, L"TextInputHost.exe") == 0)) {
                        match = true;
                    }
                }
                CloseHandle(hProc);
                if (match) return true;
            }
        }
        return false;
    }

    static bool IsWindowCloaked(HWND hwnd) {
        using Fn = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
        static Fn s_fn = []() -> Fn {
            HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
            return dwm ? reinterpret_cast<Fn>(
                             GetProcAddress(dwm, "DwmGetWindowAttribute"))
                       : nullptr;
        }();
        if (!s_fn) return false;
        DWORD cloaked = 0;
        // DWMWA_CLOAKED == 14
        if (SUCCEEDED(s_fn(hwnd, 14, &cloaked, sizeof(cloaked)))) {
            return cloaked != 0;
        }
        return false;
    }

    static bool HasAnyVisibleAppWindow(HWND* outBlocker = nullptr,
                                       bool ignoreShellFlyouts = false) {
        if (outBlocker) *outBlocker = nullptr;
        HWND fg = GetForegroundWindow();
        if (!ignoreShellFlyouts && IsShellFlyoutWindow(fg)) {
            if (outBlocker) *outBlocker = fg;
            return true;
        }
        struct FindCtx {
            bool found = false;
            HWND blocker = nullptr;
        } ctx;
        EnumWindows(
            [](HWND hwnd, LPARAM lp) -> BOOL {
                if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
                    return TRUE;
                }
                LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
                if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) {
                    return TRUE;
                }
                if ((ex & WS_EX_NOACTIVATE) && !(ex & WS_EX_APPWINDOW)) {
                    return TRUE;
                }
                if (GetWindow(hwnd, GW_OWNER) && !(ex & WS_EX_APPWINDOW)) {
                    return TRUE;
                }
                // Click-through layered overlays (HUDs/FPS/RGB/ambient overlays)
                // should not count as open user app windows.
                if ((ex & (WS_EX_LAYERED | WS_EX_TRANSPARENT)) ==
                        (WS_EX_LAYERED | WS_EX_TRANSPARENT) &&
                    !(ex & WS_EX_APPWINDOW)) {
                    return TRUE;
                }
                RECT rc = {};
                if (!GetWindowRect(hwnd, &rc) ||
                    (rc.right - rc.left) < 80 ||
                    (rc.bottom - rc.top) < 80) {
                    return TRUE;
                }
                WCHAR cls[128] = {};
                GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
                if (IsIgnoredClass(cls)) {
                    return TRUE;
                }
                if (IsWindowCloaked(hwnd)) {
                    return TRUE;
                }
                if (GetWindowTextLengthW(hwnd) == 0 &&
                    (_wcsicmp(cls, L"ApplicationFrameWindow") == 0 ||
                     _wcsicmp(cls, L"Static") == 0)) {
                    return TRUE;
                }
                // Ignore background Windows shell host processes unless active foreground.
                DWORD pid = 0;
                GetWindowThreadProcessId(hwnd, &pid);
                if (pid != 0) {
                    HANDLE hProc = OpenProcess(
                        PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                    if (hProc) {
                        WCHAR path[MAX_PATH] = {};
                        DWORD sz = ARRAYSIZE(path);
                        bool skipHost = false;
                        if (QueryFullProcessImageNameW(hProc, 0, path, &sz)) {
                            const wchar_t* exe = PathFindFileNameW(path);
                            if (exe &&
                                (_wcsicmp(exe, L"TextInputHost.exe") == 0 ||
                                 _wcsicmp(exe, L"StartMenuExperienceHost.exe") == 0 ||
                                 _wcsicmp(exe, L"SearchHost.exe") == 0 ||
                                 _wcsicmp(exe, L"SearchApp.exe") == 0 ||
                                 _wcsicmp(exe, L"ShellExperienceHost.exe") == 0 ||
                                 _wcsicmp(exe, L"LockApp.exe") == 0)) {
                                skipHost = true;
                            }
                        }
                        CloseHandle(hProc);
                        if (skipHost) return TRUE;
                    }
                }
                auto* c = reinterpret_cast<FindCtx*>(lp);
                c->found = true;
                c->blocker = hwnd;
                return FALSE;
            },
            reinterpret_cast<LPARAM>(&ctx));
        if (outBlocker) *outBlocker = ctx.blocker;
        return ctx.found;
    }

    // Pure slide position helper for all 4 taskbar edges (also unit-tested!).
    static POINT ComputeSlidePos(const RECT& dockedRc,
                                 const RECT& monRc,
                                 float progress) {
        float t = std::clamp(progress, 0.0f, 1.0f);
        int w = dockedRc.right - dockedRc.left;
        int h = dockedRc.bottom - dockedRc.top;
        int x = dockedRc.left;
        int y = dockedRc.top;
        if (w >= h) {
            bool isTop =
                (dockedRc.top + dockedRc.bottom) < (monRc.top + monRc.bottom);
            int hiddenY = isTop ? (monRc.top - h) : monRc.bottom;
            y = hiddenY +
                static_cast<int>(llround((dockedRc.top - hiddenY) *
                                         static_cast<double>(t)));
        } else {
            bool isLeft =
                (dockedRc.left + dockedRc.right) < (monRc.left + monRc.right);
            int hiddenX = isLeft ? (monRc.left - w) : monRc.right;
            x = hiddenX +
                static_cast<int>(llround((dockedRc.left - hiddenX) *
                                         static_cast<double>(t)));
        }
        return {x, y};
    }

    // Compute target docked rect on desktop for style:
    // 0 = Normal, 1 = Floating Dock, 2 = Translucent Glass, 3 = Floating Glass.
    // widthMode: 0 = Mini macOS (38%), 1 = Compact (50%), 2 = Medium (66%), 3 = Wide.
    static RECT ComputeDesktopDockedRect(const RECT& savedRc,
                                         const RECT& monRc,
                                         int style,
                                         int dpi,
                                         int widthMode = 0,
                                         int lift96 = 18) {
        if (style != 1 && style != 3) {
            return savedRc;
        }
        int w = savedRc.right - savedRc.left;
        int h = savedRc.bottom - savedRc.top;
        int lift = ScaleDpi(std::clamp(lift96, 0, 64), dpi);
        auto computeSpan = [&](int fullSpan) -> int {
            switch (std::clamp(widthMode, 0, 3)) {
                case 0:
                    return std::min(
                        fullSpan,
                        std::clamp(fullSpan * 38 / 100, ScaleDpi(380, dpi),
                                   ScaleDpi(680, dpi)));
                case 1:
                    return std::min(
                        fullSpan,
                        std::clamp(fullSpan * 50 / 100, ScaleDpi(480, dpi),
                                   ScaleDpi(920, dpi)));
                case 2:
                    return std::min(
                        fullSpan,
                        std::clamp(fullSpan * 66 / 100, ScaleDpi(640, dpi),
                                   ScaleDpi(1200, dpi)));
                case 3:
                default:
                    return std::max(ScaleDpi(200, dpi),
                                    fullSpan - ScaleDpi(28, dpi));
            }
        };

        if (w >= h) {
            int dockW = computeSpan(w);
            int left = savedRc.left + (w - dockW) / 2;
            bool isTop =
                (savedRc.top + savedRc.bottom) < (monRc.top + monRc.bottom);
            int dy = isTop ? lift : -lift;
            return {left, savedRc.top + dy, left + dockW, savedRc.bottom + dy};
        } else {
            int dockH = computeSpan(h);
            int top = savedRc.top + (h - dockH) / 2;
            bool isLeft =
                (savedRc.left + savedRc.right) < (monRc.left + monRc.right);
            int dx = isLeft ? lift : -lift;
            return {savedRc.left + dx, top, savedRc.right + dx, top + dockH};
        }
    }

    static bool SystemUsesLightTaskbar() {
        DWORD val = 0, cb = sizeof(val);
        if (RegGetValueW(
                HKEY_CURRENT_USER,
                L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
                &cb) == ERROR_SUCCESS) {
            return val != 0;
        }
        return false;
    }

    static void ApplyTaskbarGlassAccent(HWND tb, bool enable) {
        struct AccentPolicy {
            int accentState;
            int accentFlags;
            DWORD gradientColor;  // AABBGGRR
            int animationId;
        };
        struct WinCompAttrData {
            int attribute;
            void* data;
            SIZE_T sizeOfData;
        };
        using Fn = BOOL(WINAPI*)(HWND, WinCompAttrData*);
        static Fn s_fn = []() -> Fn {
            HMODULE u32 = GetModuleHandleW(L"user32.dll");
            return u32 ? reinterpret_cast<Fn>(GetProcAddress(
                             u32, "SetWindowCompositionAttribute"))
                       : nullptr;
        }();
        if (!s_fn) return;
        AccentPolicy pol = {};
        if (enable) {
            bool light = SystemUsesLightTaskbar();
            pol.accentState = 4;  // ACCENT_ENABLE_ACRYLICBLURBEHIND
            pol.accentFlags = 2;
            pol.gradientColor = light ? 0x66F4F6FAu : 0x70161A24u;
        } else {
            pol.accentState = 0;  // ACCENT_DISABLED (native Win11 backdrop)
        }
        WinCompAttrData data = {19 /* WCA_ACCENT_POLICY */, &pol, sizeof(pol)};
        s_fn(tb, &data);
    }

    static void SetDwmCorners(HWND tb, bool roundCorners) {
        using Fn = HRESULT(WINAPI*)(HWND, DWORD, const void*, DWORD);
        static Fn s_fn = []() -> Fn {
            HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
            return dwm ? reinterpret_cast<Fn>(
                             GetProcAddress(dwm, "DwmSetWindowAttribute"))
                       : nullptr;
        }();
        if (!s_fn) return;
        // DWMWA_WINDOW_CORNER_PREFERENCE == 33; DWMWCP_ROUND == 2, DEFAULT == 0
        DWORD pref = roundCorners ? 2u : 0u;
        s_fn(tb, 33, &pref, sizeof(pref));
    }

    struct BarState {
        RECT savedRc = {};
        RECT monRc = {};
        bool hasSaved = false;
        int appliedStyle = 0;
        int appliedWidthMode = -1;
        int appliedLiftPx = -1;
        int appliedDpi = 0;
        float progress = 1.0f;
        bool targetVisible = true;
        bool animActive = false;
        float animFrom = 1.0f;
        float animTo = 1.0f;
        ULONGLONG animStartMs = 0;
        DWORD animDurationMs = 220;
        bool hiddenWindow = false;
        bool hiddenRgn = false;
        ULONGLONG leaveTick = 0;
    };

    static void ForceHideNativeBar(HWND tb, BarState& bs) {
        if (!tb || !IsWindow(tb)) return;
        EnableWindow(tb, FALSE);
        ShowWindow(tb, SW_HIDE);
        if (bs.hasSaved) {
            int offY = bs.monRc.bottom + 240;
            int offX = bs.savedRc.left;
            if ((bs.savedRc.right - bs.savedRc.left) <
                (bs.savedRc.bottom - bs.savedRc.top)) {
                offX = bs.monRc.right + 240;
                offY = bs.savedRc.top;
            }
            SetWindowPos(tb, nullptr, offX, offY, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_HIDEWINDOW);
        }
        if (!bs.hiddenRgn) {
            HRGN empty = CreateRectRgn(0, 0, 0, 0);
            if (empty) {
                if (SetWindowRgn(tb, empty, TRUE)) {
                    bs.hiddenRgn = true;
                } else {
                    DeleteObject(empty);
                }
            }
        }
        bs.hiddenWindow = true;
    }

    static void ForceShowNativeBar(HWND tb, BarState& bs) {
        if (!tb || !IsWindow(tb)) return;
        EnableWindow(tb, TRUE);
        if (bs.hiddenRgn) {
            SetWindowRgn(tb, nullptr, TRUE);
            bs.hiddenRgn = false;
        }
        if (bs.hasSaved) {
            SetWindowPos(tb, nullptr, bs.savedRc.left, bs.savedRc.top,
                         bs.savedRc.right - bs.savedRc.left,
                         bs.savedRc.bottom - bs.savedRc.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        ShowWindow(tb, SW_SHOWNA);
        bs.hiddenWindow = false;
    }

    static bool IsTrayWindowClass(HWND hwnd) {
        if (!hwnd) return false;
        WCHAR cls[64] = {};
        if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
        return _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
               _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
    }

    static inline std::atomic<bool> s_suppressNativeShow{false};

    static bool ShouldSuppressNativeShow(HWND hwnd) {
        return s_suppressNativeShow.load(std::memory_order_relaxed) &&
               IsTrayWindowClass(hwnd);
    }

    static void ApplyDesktopStyle(HWND tb,
                                  BarState& bs,
                                  int style,
                                  int widthMode,
                                  int liftPx,
                                  int dpi) {
        bool wantFloat = (style == 1 || style == 3);
        bool wantGlass = (style == 2 || style == 3);
        if (bs.appliedStyle == style && bs.appliedWidthMode == widthMode &&
            bs.appliedLiftPx == liftPx && bs.appliedDpi == dpi) {
            return;
        }
        bs.appliedStyle = style;
        bs.appliedWidthMode = widthMode;
        bs.appliedLiftPx = liftPx;
        bs.appliedDpi = dpi;

        if (style == 0) {
            SetWindowRgn(tb, nullptr, TRUE);
            SetDwmCorners(tb, false);
            ApplyTaskbarGlassAccent(tb, false);
            if (bs.hasSaved) {
                POINT curPt =
                    ComputeSlidePos(bs.savedRc, bs.monRc, bs.progress);
                SetWindowPos(tb, nullptr, curPt.x, curPt.y,
                             bs.savedRc.right - bs.savedRc.left,
                             bs.savedRc.bottom - bs.savedRc.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return;
        }

        if (wantGlass) {
            ApplyTaskbarGlassAccent(tb, true);
        } else {
            ApplyTaskbarGlassAccent(tb, false);
        }

        if (wantFloat) {
            RECT target = ComputeDesktopDockedRect(bs.savedRc, bs.monRc, style,
                                                   dpi, widthMode, liftPx);
            int tw = target.right - target.left;
            int th = target.bottom - target.top;
            POINT curPt = ComputeSlidePos(target, bs.monRc, bs.progress);
            SetWindowPos(tb, nullptr, curPt.x, curPt.y, tw, th,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            RECT actual = {};
            GetWindowRect(tb, &actual);
            int aw = actual.right - actual.left;
            int ah = actual.bottom - actual.top;
            int fullW = bs.savedRc.right - bs.savedRc.left;
            int fullH = bs.savedRc.bottom - bs.savedRc.top;
            // Only apply rounded pill region if Windows actually allowed
            // shrinking Shell_TrayWnd (prevents Win11 DWM full-width ghost
            // blur behind a clipped XAML pill and keeps Start/icons intact).
            if (aw < fullW - 20 || ah < fullH - 20) {
                int dia = std::min(std::min(aw, ah), ScaleDpi(36, dpi));
                SetDwmCorners(tb, true);
                HRGN rgn = CreateRoundRectRgn(0, 0, aw + 1, ah + 1, dia, dia);
                if (rgn && !SetWindowRgn(tb, rgn, TRUE)) {
                    DeleteObject(rgn);
                }
            } else {
                SetWindowRgn(tb, nullptr, TRUE);
                SetDwmCorners(tb, false);
            }
        } else {
            SetWindowRgn(tb, nullptr, TRUE);
            SetDwmCorners(tb, false);
            if (bs.hasSaved) {
                POINT curPt =
                    ComputeSlidePos(bs.savedRc, bs.monRc, bs.progress);
                SetWindowPos(tb, nullptr, curPt.x, curPt.y,
                             bs.savedRc.right - bs.savedRc.left,
                             bs.savedRc.bottom - bs.savedRc.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
    }

    // Returns true while any taskbar is actively animating (caller uses 16ms timer).
    bool Update(bool autoHideEnabled,
                int desktopStyle,
                int widthMode,
                int liftPx,
                bool overlayOpen,
                bool* outWantClearDock = nullptr,
                bool forceRevealNative = false,
                bool fullWidthCustomInApps = false,
                bool* outHasApps = nullptr) {
        if (outWantClearDock) {
            *outWantClearDock = false;
        }
        bool clearDockMode = (desktopStyle == 4);
        if ((!autoHideEnabled && desktopStyle == 0) || overlayOpen) {
            RestoreAll();
            return false;
        }
        bool mouseDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        HWND blocker = nullptr;
        // In Clear MacDock mode, Start/Search/Quick Settings/Notification flyouts
        // open right above our Dock WITHOUT revealing the default Windows taskbar.
        bool hasApps = HasAnyVisibleAppWindow(&blocker, clearDockMode);
        if (outHasApps) {
            *outHasApps = hasApps;
        }
        // Set global hook guard before touching Shell_TrayWnd so Explorer cannot
        // resurrect it while our OS26 taskbar/dock owns the screen.
        bool suppressNow = clearDockMode && (!hasApps || fullWidthCustomInApps) &&
                           !forceRevealNative;
        s_suppressNativeShow.store(suppressNow, std::memory_order_release);

        // Prune any destroyed taskbar HWNDs (e.g. monitor disconnect).
        for (auto it = m_bars.begin(); it != m_bars.end();) {
            if (!it->first || !IsWindow(it->first)) {
                it = m_bars.erase(it);
            } else {
                ++it;
            }
        }

        std::vector<HWND> bars;
        if (HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr)) {
            bars.push_back(primary);
        }
        HWND sec = nullptr;
        while ((sec = FindWindowExW(nullptr, sec, L"Shell_SecondaryTrayWnd",
                                    nullptr)) != nullptr) {
            bars.push_back(sec);
        }
        if (bars.empty()) return false;

        POINT cur = {};
        bool gotCursor = GetCursorPos(&cur) != FALSE;
        ULONGLONG now = GetTickCount64();
        bool anyAnimating = false;
        bool primaryWantsClearDock = false;

        auto startAnim = [&](BarState& bs, bool show, DWORD durMs) {
            bs.targetVisible = show;
            bs.animFrom = bs.progress;
            bs.animTo = show ? 1.0f : 0.0f;
            bs.animStartMs = now;
            bs.animDurationMs = durMs;
            bs.animActive = true;
        };

        for (HWND tb : bars) {
            BarState& bs = m_bars[tb];
            int dpi = GetWindowDpiSafe(tb);
            if (!bs.animActive && bs.appliedStyle == 0 &&
                bs.progress >= 0.999f && !bs.hiddenWindow &&
                IsWindowVisible(tb)) {
                RECT r = {};
                if (GetWindowRect(tb, &r) && r.right > r.left &&
                    r.bottom > r.top) {
                    bs.savedRc = r;
                    MONITORINFO mi = {};
                    mi.cbSize = sizeof(mi);
                    HMONITOR mon =
                        MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST);
                    if (GetMonitorInfoW(mon, &mi)) {
                        bs.monRc = mi.rcMonitor;
                    } else {
                        bs.monRc = {0, 0, GetSystemMetrics(SM_CXSCREEN),
                                    GetSystemMetrics(SM_CYSCREEN)};
                    }
                    bs.hasSaved = true;
                }
            }
            if (!bs.hasSaved) {
                continue;
            }

            // Apply desktop style when pure desktop; restore native when apps open!
            // Style 4 (OS26 Clear MacDock) ALWAYS keeps native Shell_TrayWnd
            // 100% untouched (no SetWindowRgn / no DWM corner clipping / no ghost bar).
            int desiredStyle = (hasApps || clearDockMode)
                                   ? 0
                                   : std::clamp(desktopStyle, 0, 3);
            RECT dockedRc = ComputeDesktopDockedRect(bs.savedRc, bs.monRc,
                                                     desiredStyle, dpi,
                                                     widthMode, liftPx);

            if (bs.appliedStyle != desiredStyle ||
                bs.appliedWidthMode != widthMode ||
                bs.appliedLiftPx != liftPx || bs.appliedDpi != dpi) {
                ApplyDesktopStyle(tb, bs, desiredStyle, widthMode, liftPx, dpi);
            }

            RECT triggerRc = {dockedRc.left - 12,
                              std::min(dockedRc.top, bs.savedRc.top) - 8,
                              dockedRc.right + 12,
                              std::max(dockedRc.bottom, bs.savedRc.bottom) + 8};
            bool hovering = gotCursor && PtInRect(&triggerRc, cur) != FALSE;
            bool taskbarFg = (GetForegroundWindow() == tb);
            bool wantShow = false;
            if (clearDockMode) {
                // In OS26 Clear MacDock mode, suppress the default Windows taskbar
                // on pure desktop (and in apps when fullWidthCustomInApps is on).
                wantShow = forceRevealNative ||
                           (hasApps && !fullWidthCustomInApps);
            } else {
                wantShow =
                    hasApps || !autoHideEnabled || hovering || taskbarFg;
            }

            if (wantShow) {
                bs.leaveTick = 0;
                if (clearDockMode) {
                    if (bs.hiddenWindow || bs.hiddenRgn || !bs.targetVisible ||
                        !IsWindowVisible(tb)) {
                        ForceShowNativeBar(tb, bs);
                    }
                    bs.progress = 1.0f;
                    bs.targetVisible = true;
                    bs.animActive = false;
                } else if (!bs.targetVisible ||
                           (bs.hiddenWindow && !bs.animActive) ||
                           bs.hiddenRgn) {
                    if (bs.hiddenWindow || bs.hiddenRgn) {
                        POINT startPt =
                            ComputeSlidePos(dockedRc, bs.monRc, bs.progress);
                        SetWindowPos(tb, nullptr, startPt.x, startPt.y, 0, 0,
                                     SWP_NOSIZE | SWP_NOZORDER |
                                         SWP_NOACTIVATE);
                        ForceShowNativeBar(tb, bs);
                    }
                    startAnim(bs, true, 190);
                }
            } else if (clearDockMode) {
                // Instant complete disable on pure desktop (blocks Win11 XAML bar
                // completely so only Clear MacDock is ever visible).
                bs.leaveTick = 0;
                bs.targetVisible = false;
                bs.animActive = false;
                bs.progress = 0.0f;
                if (IsWindowVisible(tb) || !bs.hiddenRgn || !bs.hiddenWindow ||
                    IsWindowEnabled(tb)) {
                    ForceHideNativeBar(tb, bs);
                }
            } else if (!mouseDown) {
                if (bs.targetVisible) {
                    if (bs.leaveTick == 0) {
                        bs.leaveTick = now;
                    } else if (now - bs.leaveTick >= 220) {
                        startAnim(bs, false, 150);
                    }
                } else if (!bs.animActive) {
                    if (IsWindowVisible(tb) || !bs.hiddenRgn ||
                        !bs.hiddenWindow) {
                        ForceHideNativeBar(tb, bs);
                    }
                }
            }
            if (clearDockMode && tb == bars[0] && !forceRevealNative &&
                (!hasApps || fullWidthCustomInApps) && bs.hiddenWindow) {
                primaryWantsClearDock = true;
            }

            if (bs.animActive) {
                float rawT =
                    bs.animDurationMs > 0
                        ? static_cast<float>(now - bs.animStartMs) /
                              static_cast<float>(bs.animDurationMs)
                        : 1.0f;
                if (rawT >= 1.0f) {
                    bs.progress = bs.animTo;
                    bs.animActive = false;
                    POINT endPt =
                        ComputeSlidePos(dockedRc, bs.monRc, bs.progress);
                    SetWindowPos(tb, nullptr, endPt.x, endPt.y, 0, 0,
                                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                    if (!bs.targetVisible && bs.progress <= 0.001f) {
                        ForceHideNativeBar(tb, bs);
                    }
                } else {
                    float eased = EaseOutCubic(std::clamp(rawT, 0.0f, 1.0f));
                    bs.progress =
                        bs.animFrom + (bs.animTo - bs.animFrom) * eased;
                    POINT p = ComputeSlidePos(dockedRc, bs.monRc, bs.progress);
                    SetWindowPos(tb, nullptr, p.x, p.y, 0, 0,
                                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                    if (!bs.targetVisible && bs.progress <= 0.05f &&
                        clearDockMode) {
                        ForceHideNativeBar(tb, bs);
                    }
                    anyAnimating = true;
                }
            }
        }
        if (outWantClearDock) {
            *outWantClearDock = clearDockMode && primaryWantsClearDock;
        }
        // State-change-only diagnostic log (visible in Windhawk Mod Log).
        bool wantDockNow = clearDockMode && primaryWantsClearDock;
        if (desktopStyle != m_logStyle || hasApps != m_logHasApps ||
            wantDockNow != m_logWantDock || blocker != m_logBlocker) {
            m_logStyle = desktopStyle;
            m_logHasApps = hasApps;
            m_logWantDock = wantDockNow;
            m_logBlocker = blocker;
            WCHAR bCls[96] = {};
            WCHAR bTitle[96] = {};
            if (blocker && IsWindow(blocker)) {
                GetClassNameW(blocker, bCls, ARRAYSIZE(bCls));
                GetWindowTextW(blocker, bTitle, ARRAYSIZE(bTitle));
            }
            Wh_Log(L"Taskbar: style=%d autoHide=%d hasApps=%d wantDock=%d blocker=%p cls=\"%ls\" title=\"%ls\"",
                   desktopStyle, autoHideEnabled ? 1 : 0, hasApps ? 1 : 0,
                   wantDockNow ? 1 : 0, blocker, bCls, bTitle);
        }
        return anyAnimating;
    }

    void RestoreAll() {
        s_suppressNativeShow.store(false, std::memory_order_release);
        for (auto& kv : m_bars) {
            HWND tb = kv.first;
            BarState& bs = kv.second;
            if (!tb || !IsWindow(tb)) continue;
            EnableWindow(tb, TRUE);
            if (bs.appliedStyle != 0) {
                SetWindowRgn(tb, nullptr, TRUE);
                SetDwmCorners(tb, false);
                ApplyTaskbarGlassAccent(tb, false);
                bs.appliedStyle = 0;
                bs.appliedWidthMode = -1;
                bs.appliedLiftPx = -1;
                bs.appliedDpi = 0;
            }
            if (bs.hiddenRgn) {
                SetWindowRgn(tb, nullptr, TRUE);
                bs.hiddenRgn = false;
            }
            if (bs.hasSaved) {
                SetWindowPos(tb, nullptr, bs.savedRc.left, bs.savedRc.top,
                             bs.savedRc.right - bs.savedRc.left,
                             bs.savedRc.bottom - bs.savedRc.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
            if (!IsWindowVisible(tb) || bs.hiddenWindow) {
                ShowWindow(tb, SW_SHOWNA);
            }
            bs.progress = 1.0f;
            bs.targetVisible = true;
            bs.animActive = false;
            bs.hiddenWindow = false;
            bs.leaveTick = 0;
        }
    }

private:
    std::unordered_map<HWND, BarState> m_bars;
    int m_logStyle = -1;
    bool m_logHasApps = false;
    bool m_logWantDock = false;
    HWND m_logBlocker = nullptr;
};

// ---------------------------------------------------------------------------
// DesktopClearMacDock (OS26 Liquid Glass — Clear MacDock, desktop-only)
// Self-contained layered pill + exact-capsule acrylic blur backdrop.
// Never touches Shell_TrayWnd region/DWM or InitializeXamlDiagnosticsEx, so
// it has zero conflict with Windows 11 Taskbar Styler and zero ghost wings.
// ---------------------------------------------------------------------------

class DesktopClearMacDock {
public:
    enum class ItemKind {
        Start,
        Search,
        Separator,
        PinnedApp,
        RunningApp,
        RecycleBin,
    };

    struct DockItem {
        ItemKind kind = ItemKind::PinnedApp;
        std::wstring name;
        std::wstring launchPath;
        std::wstring matchKey;
        std::vector<HWND> windows;
        std::vector<uint32_t> iconPixels;  // Premultiplied 32-bit BGRA.
        int iconW = 0;
        int iconH = 0;
        bool isActive = false;
        float scale = 1.0f;
        float bounceY = 0.0f;
    };

    struct StatusInfo {
        std::wstring langLabel = L"EN";
        bool hasBattery = false;
        int batteryPct = 100;
        bool charging = false;
    };

    enum class StatusZone {
        None = -1,
        Lang = 0,
        Controls = 1,
        Notify = 2,
        Chevron = 3,
        Clock = 4,
    };

    struct DockLayout {
        int canvasW = 0;
        int canvasH = 0;
        bool fullWidth = false;
        RECT dockPill = {};
        RECT clockPill = {};  // Detached Status & Control pill (desktop floating dock only).
        RECT chevronRect = {};
        RECT langRect = {};
        RECT controlsRect = {};
        RECT notifyRect = {};
        RECT clockTextRect = {};  // Compact live time/date on full-width app taskbar.
        int dockCornerR = 0;
        int clockCornerR = 0;
        std::vector<RECT> itemRects;
        int shadowPadX = 0;
        int shadowPadTop = 0;
        int shadowPadBottom = 0;
    };

    static inline constexpr PCWSTR kDockWndClass = L"DSC_ClearMacDock_v1";
    static inline constexpr PCWSTR kBlurWndClass = L"DSC_ClearMacDockBlur_v1";
    static inline constexpr PCWSTR kPreviewWndClass =
        L"DSC_ClearMacDockPreview_v1";
    static inline constexpr PCWSTR kTrayWndClass = L"DSC_ClearMacDockTray_v1";
    static inline constexpr UINT_PTR kAnimTimerId = 0x57484C11;
    static inline constexpr UINT_PTR kPreviewShowTimerId = 0x57484C12;
    static inline constexpr UINT_PTR kPreviewHideTimerId = 0x57484C13;
    static inline constexpr UINT_PTR kPreviewRefreshTimerId = 0x57484C14;

    struct PreviewCardLayout {
        RECT cardRect = {};
        RECT iconRect = {};
        RECT titleRect = {};
        RECT closeRect = {};
        RECT thumbRect = {};
    };

    struct PreviewLayout {
        int winW = 0;
        int winH = 0;
        int winLeft = 0;
        int winTop = 0;
        std::vector<PreviewCardLayout> cards;
    };

    static PreviewLayout ComputePreviewLayout(int cardCount,
                                              const RECT& anchorScreen,
                                              int dockTopScreen,
                                              const RECT& monRc,
                                              int dpi) {
        PreviewLayout pl;
        int n = std::clamp(cardCount, 0, 4);
        if (n <= 0) return pl;
        int outerPad = ScaleDpi(10, dpi);
        int cardGap = ScaleDpi(8, dpi);
        int cardW = ScaleDpi(216, dpi);
        int headerH = ScaleDpi(30, dpi);
        int thumbH = ScaleDpi(124, dpi);
        int cardPad = ScaleDpi(6, dpi);
        int cardH = headerH + thumbH + cardPad;
        pl.winW = outerPad * 2 + n * cardW + (n - 1) * cardGap;
        pl.winH = outerPad * 2 + cardH;

        int anchorCx = (anchorScreen.left + anchorScreen.right) / 2;
        int left = anchorCx - pl.winW / 2;
        if (monRc.right > monRc.left) {
            left = std::clamp(left, static_cast<int>(monRc.left) + 8,
                              std::max(static_cast<int>(monRc.left) + 8,
                                       static_cast<int>(monRc.right) -
                                           pl.winW - 8));
        }
        int top = dockTopScreen - ScaleDpi(10, dpi) - pl.winH;
        if (monRc.bottom > monRc.top) {
            top = std::max(static_cast<int>(monRc.top) + 8, top);
        }
        pl.winLeft = left;
        pl.winTop = top;
        pl.cards.resize(static_cast<size_t>(n));
        for (int i = 0; i < n; i++) {
            int cx = outerPad + i * (cardW + cardGap);
            int cy = outerPad;
            PreviewCardLayout& c = pl.cards[static_cast<size_t>(i)];
            c.cardRect = {cx, cy, cx + cardW, cy + cardH};
            int iconSz = ScaleDpi(16, dpi);
            c.iconRect = {cx + ScaleDpi(8, dpi), cy + (headerH - iconSz) / 2,
                          cx + ScaleDpi(8, dpi) + iconSz,
                          cy + (headerH - iconSz) / 2 + iconSz};
            int clsSz = ScaleDpi(20, dpi);
            c.closeRect = {cx + cardW - ScaleDpi(6, dpi) - clsSz,
                           cy + (headerH - clsSz) / 2,
                           cx + cardW - ScaleDpi(6, dpi),
                           cy + (headerH - clsSz) / 2 + clsSz};
            c.titleRect = {c.iconRect.right + ScaleDpi(6, dpi), cy,
                           c.closeRect.left - ScaleDpi(4, dpi), cy + headerH};
            c.thumbRect = {cx + cardPad, cy + headerH, cx + cardW - cardPad,
                           cy + headerH + thumbH};
        }
        return pl;
    }

    static bool IsExcludedExe(const std::wstring& exeLower) {
        static constexpr PCWSTR kSkip[] = {
            L"applicationframehost.exe",
            L"dllhost.exe",
            L"conhost.exe",
            L"rundll32.exe",
            L"werfault.exe",
            L"systemsettingsadminflows.exe",
            L"msedgewebview2.exe",
            L"searchhost.exe",
            L"searchapp.exe",
            L"startmenuexperiencehost.exe",
            L"shellexperiencehost.exe",
            L"textinputhost.exe",
            L"lockapp.exe",
            L"widgetservice.exe",
            L"widgets.exe",
            L"nvcontainer.exe",
            L"nvidia overlay.exe",
            L"nvidia share.exe",
            L"codiumhelper.exe",
            L"crashpad_handler.exe",
        };
        for (PCWSTR s : kSkip) {
            if (exeLower == s) return true;
        }
        return false;
    }

    static bool IsRealTaskbarWindow(HWND hwnd) {
        if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) return false;
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        if (style & WS_CHILD) return false;
        LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) return false;
        if ((ex & WS_EX_NOACTIVATE) && !(ex & WS_EX_APPWINDOW)) return false;
        if (((ex & (WS_EX_LAYERED | WS_EX_TRANSPARENT)) ==
             (WS_EX_LAYERED | WS_EX_TRANSPARENT)) &&
            !(ex & WS_EX_APPWINDOW)) {
            return false;
        }
        if (GetWindow(hwnd, GW_OWNER) && !(ex & WS_EX_APPWINDOW)) return false;
        HWND rootOwner = GetAncestor(hwnd, GA_ROOTOWNER);
        if (rootOwner && rootOwner != hwnd && !(ex & WS_EX_APPWINDOW)) {
            return false;
        }
        WCHAR cls[128] = {};
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (DesktopTaskbarAutoHider::IsIgnoredClass(cls)) return false;
        if (DesktopTaskbarAutoHider::IsWindowCloaked(hwnd)) return false;
        // Explorer hosts shell internals; only real folder windows belong on the dock.
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId()) {
            if (_wcsicmp(cls, L"CabinetWClass") != 0 &&
                _wcsicmp(cls, L"ExploreWClass") != 0) {
                return false;
            }
        }
        if (GetWindowTextLengthW(hwnd) <= 0) return false;
        if (!IsIconic(hwnd)) {
            RECT rc = {};
            if (!GetWindowRect(hwnd, &rc)) return false;
            if ((rc.right - rc.left) < 100 || (rc.bottom - rc.top) < 60) {
                return false;
            }
            if (rc.right <= -10000 || rc.bottom <= -10000 ||
                rc.left >= 30000 || rc.top >= 30000) {
                return false;
            }
            if ((style & WS_POPUP) && !(ex & WS_EX_APPWINDOW) &&
                !(style & (WS_CAPTION | WS_THICKFRAME | WS_SYSMENU))) {
                return false;
            }
        }
        return true;
    }

    static bool IsShortcutTargetValid(const std::wstring& target) {
        if (target.empty()) return true;
        if (target.find(L'%') != std::wstring::npos) return true;
        if (target.size() >= 3 && iswalpha(target[0]) && target[1] == L':' &&
            target[2] == L'\\') {
            return GetFileAttributesW(target.c_str()) !=
                   INVALID_FILE_ATTRIBUTES;
        }
        return true;
    }

    static void PaintPreviewChrome(
        uint32_t* bits,
        const PreviewLayout& pl,
        const std::vector<std::wstring>& titles,
        const std::vector<bool>& activeFlags,
        const std::vector<uint32_t>& iconPx,
        int iconW,
        int iconH,
        const std::vector<bool>& hasLiveThumb,
        const ClearMacDockState& state,
        int hoverCard,
        bool hoverClose,
        int dpi) {
        int w = pl.winW;
        int h = pl.winH;
        if (!bits || w <= 0 || h <= 0) return;
        float dpiScale = dpi / 96.0f;
        // Solid translucent-feeling base matching active OS26 theme (DWM adds real acrylic + rounded corners).
        uint32_t bgRgb = (state.theme == 0)
                             ? 0xFFF4F6FCu
                             : (state.theme == 1 ? 0xFF282D3Eu : 0xFF161922u);
        std::fill_n(bits, static_cast<size_t>(w) * h, bgRgb);

        COLORREF titleCol =
            (state.theme == 0) ? RGB(24, 30, 44) : RGB(244, 246, 252);
        COLORREF closeCol =
            (state.theme == 0) ? RGB(72, 82, 102) : RGB(204, 212, 228);
        HFONT titleFont = CreateCustomFont(-MulDiv(9, dpi, 72), FW_SEMIBOLD,
                                           state.fontFamily, false, false);

        for (size_t i = 0; i < pl.cards.size(); i++) {
            const PreviewCardLayout& c = pl.cards[i];
            bool hov = (static_cast<int>(i) == hoverCard);
            bool act = (i < activeFlags.size() && activeFlags[i]);
            float cr = static_cast<float>(ScaleDpi(10, dpi));
            float ccx = (c.cardRect.left + c.cardRect.right) * 0.5f;
            float ccy = (c.cardRect.top + c.cardRect.bottom) * 0.5f;
            float chw = (c.cardRect.right - c.cardRect.left) * 0.5f;
            float chh = (c.cardRect.bottom - c.cardRect.top) * 0.5f;
            for (int y = std::max(0, static_cast<int>(c.cardRect.top));
                 y < std::min(h, static_cast<int>(c.cardRect.bottom)); y++) {
                uint32_t* row = bits + static_cast<size_t>(y) * w;
                for (int x = std::max(0, static_cast<int>(c.cardRect.left));
                     x < std::min(w, static_cast<int>(c.cardRect.right)); x++) {
                    float d = SdRoundedBoxDock(x + 0.5f - ccx, y + 0.5f - ccy,
                                               chw, chh, cr);
                    float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    if (cov <= 0.001f) continue;
                    if (state.theme == 0) {
                        BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                    (hov ? 0.88f : (act ? 0.72f : 0.56f)) * cov);
                    } else {
                        BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                    (hov ? 0.14f : (act ? 0.10f : 0.06f)) * cov);
                    }
                    float rim = 1.0f - std::clamp(
                                           fabsf(d + 0.6f * dpiScale) /
                                               (0.9f * dpiScale),
                                           0.0f, 1.0f);
                    if (rim > 0.01f) {
                        if (hov || act) {
                            BlendPremul(row[x], 59.0f, 130.0f, 246.0f,
                                        (hov ? 0.78f : 0.42f) * rim * cov);
                        } else if (state.theme == 0) {
                            BlendPremul(row[x], 180.0f, 192.0f, 214.0f,
                                        0.55f * rim * cov);
                        } else {
                            BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                        0.18f * rim * cov);
                        }
                    }
                }
            }

            // Inner viewport frame for thumbnail / fallback icon.
            {
                float tr = static_cast<float>(ScaleDpi(7, dpi));
                float tcx = (c.thumbRect.left + c.thumbRect.right) * 0.5f;
                float tcy = (c.thumbRect.top + c.thumbRect.bottom) * 0.5f;
                float thw = (c.thumbRect.right - c.thumbRect.left) * 0.5f;
                float thh = (c.thumbRect.bottom - c.thumbRect.top) * 0.5f;
                for (int y = std::max(0, static_cast<int>(c.thumbRect.top));
                     y < std::min(h, static_cast<int>(c.thumbRect.bottom));
                     y++) {
                    uint32_t* row = bits + static_cast<size_t>(y) * w;
                    for (int x = std::max(0, static_cast<int>(c.thumbRect.left));
                         x < std::min(w, static_cast<int>(c.thumbRect.right));
                         x++) {
                        float d = SdRoundedBoxDock(x + 0.5f - tcx,
                                                   y + 0.5f - tcy, thw, thh, tr);
                        float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                        if (cov <= 0.001f) continue;
                        if (state.theme == 0) {
                            BlendPremul(row[x], 224.0f, 230.0f, 242.0f,
                                        0.72f * cov);
                        } else {
                            BlendPremul(row[x], 10.0f, 12.0f, 18.0f,
                                        0.52f * cov);
                        }
                    }
                }
            }

            // Small header app icon.
            if (!iconPx.empty() && iconW > 0 && iconH > 0) {
                BlitIconBilinear(bits, w, h, iconPx, iconW, iconH,
                                 static_cast<float>(c.iconRect.left),
                                 static_cast<float>(c.iconRect.top),
                                 static_cast<float>(c.iconRect.right -
                                                    c.iconRect.left),
                                 1.0f);
                // Fallback big centered icon if live DWM thumbnail isn't available.
                bool live = (i < hasLiveThumb.size() && hasLiveThumb[i]);
                if (!live) {
                    float fSz = static_cast<float>(ScaleDpi(44, dpi));
                    float fx = (c.thumbRect.left + c.thumbRect.right - fSz) * 0.5f;
                    float fy = (c.thumbRect.top + c.thumbRect.bottom - fSz) * 0.5f;
                    BlitIconBilinear(bits, w, h, iconPx, iconW, iconH,
                                     fx, fy, fSz, 0.96f);
                }
            }

            // Title text.
            if (titleFont && i < titles.size() && !titles[i].empty()) {
                DrawTextAlphaMasked(
                    bits, w, h, c.titleRect, titles[i], titleFont, titleCol,
                    DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS,
                    false, 1.0f);
            }

            // Close button ("×") with sleek red hover badge.
            bool clsHov = hov && hoverClose;
            float bcx = (c.closeRect.left + c.closeRect.right) * 0.5f;
            float bcy = (c.closeRect.top + c.closeRect.bottom) * 0.5f;
            float bhr = (c.closeRect.right - c.closeRect.left) * 0.5f;
            if (clsHov) {
                for (int y = std::max(0, static_cast<int>(c.closeRect.top) - 1);
                     y < std::min(h, static_cast<int>(c.closeRect.bottom) + 1);
                     y++) {
                    uint32_t* row = bits + static_cast<size_t>(y) * w;
                    for (int x =
                             std::max(0, static_cast<int>(c.closeRect.left) - 1);
                         x <
                         std::min(w, static_cast<int>(c.closeRect.right) + 1);
                         x++) {
                        float d = SdRoundedBoxDock(x + 0.5f - bcx,
                                                   y + 0.5f - bcy, bhr, bhr,
                                                   static_cast<float>(ScaleDpi(5, dpi)));
                        float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                        if (cov > 0.001f) {
                            BlendPremul(row[x], 225.0f, 29.0f, 72.0f,
                                        0.94f * cov);
                        }
                    }
                }
            }
            if (hov || act || clsHov) {
                float arm = 3.6f * dpiScale;
                float stroke = 1.35f * dpiScale;
                BYTE xr = clsHov ? 255 : GetRValue(closeCol);
                BYTE xg = clsHov ? 255 : GetGValue(closeCol);
                BYTE xb = clsHov ? 255 : GetBValue(closeCol);
                float xa = clsHov ? 1.0f : (hov ? 0.90f : 0.45f);
                auto segDist = [](float px, float py, float ax, float ay,
                                  float bx, float by) -> float {
                    float abx = bx - ax, aby = by - ay;
                    float len2 = abx * abx + aby * aby;
                    float t = len2 > 0.0001f
                                  ? std::clamp(((px - ax) * abx +
                                                (py - ay) * aby) /
                                                   len2,
                                               0.0f, 1.0f)
                                  : 0.0f;
                    return hypotf(px - (ax + abx * t), py - (ay + aby * t));
                };
                for (int y = std::max(0, static_cast<int>(bcy - arm - 3));
                     y < std::min(h, static_cast<int>(bcy + arm + 3)); y++) {
                    uint32_t* row = bits + static_cast<size_t>(y) * w;
                    for (int x = std::max(0, static_cast<int>(bcx - arm - 3));
                         x < std::min(w, static_cast<int>(bcx + arm + 3));
                         x++) {
                        float d1 = segDist(x + 0.5f, y + 0.5f, bcx - arm,
                                           bcy - arm, bcx + arm, bcy + arm);
                        float d2 = segDist(x + 0.5f, y + 0.5f, bcx + arm,
                                           bcy - arm, bcx - arm, bcy + arm);
                        float d = std::min(d1, d2) - stroke * 0.5f;
                        float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                        if (cov > 0.001f) {
                            BlendPremul(row[x], xr, xg, xb, cov * xa);
                        }
                    }
                }
            }
        }
        if (titleFont) DeleteObject(titleFont);
    }

    // ---- Background Tray Overflow Popup ("^" chevron) ----

    struct TrayEntry {
        std::wstring name;
        std::wstring exePath;
        std::wstring exeLower;
        std::vector<uint32_t> iconPixels;
        int iconW = 0;
        int iconH = 0;
        bool isRealWin32Tray = false;
        HWND cbHwnd = nullptr;
        UINT cbUid = 0;
        UINT cbMsg = 0;
    };

    struct TrayPopupLayout {
        int winW = 0;
        int winH = 0;
        int winLeft = 0;
        int winTop = 0;
        int cols = 4;
        RECT headerRect = {};
        RECT countPillRect = {};
        RECT footerRect = {};
        RECT nativeBtnRect = {};
        std::vector<RECT> cellRects;
    };

    static std::wstring ExpandKnownFolderPrefix(const std::wstring& raw) {
        if (raw.empty()) return {};
        std::wstring s = raw;
        if (s.size() >= 38 && s[0] == L'{' && s[37] == L'}') {
            std::wstring guidStr = s.substr(0, 38);
            CLSID fid = {};
            if (SUCCEEDED(CLSIDFromString(guidStr.c_str(), &fid))) {
                PWSTR resolved = nullptr;
                if (SUCCEEDED(SHGetKnownFolderPath(fid, 0, nullptr, &resolved)) &&
                    resolved) {
                    s = std::wstring(resolved) + s.substr(38);
                    CoTaskMemFree(resolved);
                }
            }
        }
        WCHAR expBuf[MAX_PATH * 2] = {};
        DWORD n = ExpandEnvironmentStringsW(s.c_str(), expBuf, ARRAYSIZE(expBuf));
        if (n > 0 && n < ARRAYSIZE(expBuf)) {
            s = expBuf;
        }
        return s;
    }

    static TrayPopupLayout ComputeTrayPopupLayout(int itemCount,
                                                  const RECT& anchorScreen,
                                                  int dockTopScreen,
                                                  const RECT& monRc,
                                                  int dpi) {
        TrayPopupLayout tl;
        int pad = ScaleDpi(12, dpi);
        int cellSz = ScaleDpi(44, dpi);
        int cellGap = ScaleDpi(6, dpi);
        int cols = (itemCount <= 0) ? 4 : std::min(5, std::max(3, itemCount <= 4 ? itemCount : 4));
        int rows = (itemCount <= 0) ? 1 : std::min(4, (itemCount + cols - 1) / cols);
        tl.cols = cols;

        int gridW = cols * cellSz + (cols - 1) * cellGap;
        int minW = ScaleDpi(214, dpi);
        int contentW = std::max(minW, gridW);
        int headerH = ScaleDpi(26, dpi);
        int footerH = ScaleDpi(30, dpi);
        int gridH = rows * cellSz + (rows - 1) * cellGap;

        tl.winW = pad * 2 + contentW;
        tl.winH = pad + headerH + ScaleDpi(8, dpi) + gridH +
                  ScaleDpi(10, dpi) + footerH + pad;

        int anchorCx = (anchorScreen.left + anchorScreen.right) / 2;
        int left = anchorCx - tl.winW / 2;
        if (monRc.right > monRc.left) {
            left = std::clamp(left, static_cast<int>(monRc.left) + 8,
                              std::max(static_cast<int>(monRc.left) + 8,
                                       static_cast<int>(monRc.right) -
                                           tl.winW - 8));
        }
        int top = dockTopScreen - ScaleDpi(10, dpi) - tl.winH;
        if (monRc.bottom > monRc.top) {
            top = std::max(static_cast<int>(monRc.top) + 8, top);
        }
        tl.winLeft = left;
        tl.winTop = top;
        tl.headerRect = {pad, pad, tl.winW - pad, pad + headerH};
        int cpW = ScaleDpi(26, dpi);
        int cpH = ScaleDpi(18, dpi);
        tl.countPillRect = {tl.winW - pad - cpW,
                            pad + (headerH - cpH) / 2,
                            tl.winW - pad,
                            pad + (headerH - cpH) / 2 + cpH};

        int gridTop = pad + headerH + ScaleDpi(8, dpi);
        int gridLeft = pad + (contentW - gridW) / 2;
        int shown = std::min(itemCount, rows * cols);
        tl.cellRects.resize(static_cast<size_t>(std::max(0, shown)));
        for (int i = 0; i < shown; i++) {
            int r = i / cols;
            int c = i % cols;
            int x0 = gridLeft + c * (cellSz + cellGap);
            int y0 = gridTop + r * (cellSz + cellGap);
            tl.cellRects[static_cast<size_t>(i)] = {x0, y0, x0 + cellSz,
                                                    y0 + cellSz};
        }

        int footTop = gridTop + gridH + ScaleDpi(10, dpi);
        int btnW = ScaleDpi(76, dpi);
        int btnH = ScaleDpi(22, dpi);
        tl.nativeBtnRect = {tl.winW - pad - btnW,
                            footTop + (footerH - btnH) / 2,
                            tl.winW - pad,
                            footTop + (footerH - btnH) / 2 + btnH};
        tl.footerRect = {pad, footTop, tl.nativeBtnRect.left - ScaleDpi(6, dpi),
                         footTop + footerH};
        return tl;
    }

    static void PaintTrayPopupSurface(uint32_t* bits,
                                      const TrayPopupLayout& tl,
                                      const std::vector<TrayEntry>& entries,
                                      const ClearMacDockState& state,
                                      int hoverIdx,
                                      bool hoverNativeBtn,
                                      int dpi) {
        int w = tl.winW;
        int h = tl.winH;
        if (!bits || w <= 0 || h <= 0) return;
        float dpiScale = dpi / 96.0f;
        bool light = (state.theme == 0);
        uint32_t bgRgb = light ? 0xFFF4F6FCu
                               : (state.theme == 1 ? 0xFF282D3Eu : 0xFF161922u);
        std::fill_n(bits, static_cast<size_t>(w) * h, bgRgb);

        COLORREF fg = light ? RGB(24, 30, 44) : RGB(244, 246, 252);
        COLORREF muted = light ? RGB(92, 102, 122) : RGB(164, 174, 194);
        COLORREF accent = RGB(59, 130, 246);

        HFONT hdrFont = CreateCustomFont(-MulDiv(10, dpi, 72), FW_BOLD,
                                         state.fontFamily, false, false);
        HFONT smFont = CreateCustomFont(-MulDiv(8, dpi, 72), FW_SEMIBOLD,
                                        state.fontFamily, false, false);
        HFONT capFont = CreateCustomFont(-MulDiv(9, dpi, 72), FW_MEDIUM,
                                         state.fontFamily, false, false);

        if (hdrFont) {
            DrawTextAlphaMasked(bits, w, h, tl.headerRect, L"Background apps",
                                hdrFont, fg,
                                DT_LEFT | DT_VCENTER | DT_SINGLELINE, false,
                                1.0f);
        }

        // Count pill.
        {
            float cx = (tl.countPillRect.left + tl.countPillRect.right) * 0.5f;
            float cy = (tl.countPillRect.top + tl.countPillRect.bottom) * 0.5f;
            float hw = (tl.countPillRect.right - tl.countPillRect.left) * 0.5f;
            float hh = (tl.countPillRect.bottom - tl.countPillRect.top) * 0.5f;
            for (int y = std::max(0, static_cast<int>(tl.countPillRect.top));
                 y < std::min(h, static_cast<int>(tl.countPillRect.bottom));
                 y++) {
                uint32_t* row = bits + static_cast<size_t>(y) * w;
                for (int x =
                         std::max(0, static_cast<int>(tl.countPillRect.left));
                     x < std::min(w, static_cast<int>(tl.countPillRect.right));
                     x++) {
                    float d = SdRoundedBoxDock(x + 0.5f - cx, y + 0.5f - cy,
                                               hw, hh, hh);
                    float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    if (cov > 0.001f) {
                        BlendPremul(row[x], 59.0f, 130.0f, 246.0f,
                                    (light ? 0.16f : 0.28f) * cov);
                    }
                }
            }
            if (smFont) {
                DrawTextAlphaMasked(bits, w, h, tl.countPillRect,
                                    std::to_wstring(entries.size()), smFont,
                                    light ? RGB(29, 78, 216) : RGB(147, 197, 253),
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                    false, 1.0f);
            }
        }

        // Icon grid or empty hint.
        if (entries.empty()) {
            if (capFont && !tl.cellRects.empty()) {
                RECT er = {tl.headerRect.left, tl.cellRects[0].top,
                           tl.headerRect.right, tl.cellRects[0].bottom};
                DrawTextAlphaMasked(bits, w, h, er,
                                    L"No hidden tray apps detected", capFont,
                                    muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                    false, 1.0f);
            } else if (capFont) {
                RECT er = {tl.headerRect.left, tl.headerRect.bottom + 8,
                           tl.headerRect.right, tl.footerRect.top - 8};
                DrawTextAlphaMasked(bits, w, h, er,
                                    L"No hidden tray apps detected", capFont,
                                    muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                    false, 1.0f);
            }
        } else {
            for (size_t i = 0; i < tl.cellRects.size() && i < entries.size();
                 i++) {
                const RECT& cr = tl.cellRects[i];
                bool hov = (static_cast<int>(i) == hoverIdx);
                float cx = (cr.left + cr.right) * 0.5f;
                float cy = (cr.top + cr.bottom) * 0.5f;
                float hw = (cr.right - cr.left) * 0.5f;
                float hh = (cr.bottom - cr.top) * 0.5f;
                float rad = static_cast<float>(ScaleDpi(10, dpi));
                for (int y = std::max(0, static_cast<int>(cr.top));
                     y < std::min(h, static_cast<int>(cr.bottom)); y++) {
                    uint32_t* row = bits + static_cast<size_t>(y) * w;
                    for (int x = std::max(0, static_cast<int>(cr.left));
                         x < std::min(w, static_cast<int>(cr.right)); x++) {
                        float d = SdRoundedBoxDock(x + 0.5f - cx, y + 0.5f - cy,
                                                   hw, hh, rad);
                        float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                        if (cov <= 0.001f) continue;
                        if (hov) {
                            BlendPremul(row[x],
                                        light ? 255.0f : 255.0f,
                                        light ? 255.0f : 255.0f,
                                        light ? 255.0f : 255.0f,
                                        (light ? 0.92f : 0.16f) * cov);
                        } else {
                            BlendPremul(row[x], light ? 255.0f : 255.0f,
                                        light ? 255.0f : 255.0f,
                                        light ? 255.0f : 255.0f,
                                        (light ? 0.52f : 0.06f) * cov);
                        }
                        float rim = 1.0f - std::clamp(
                                               fabsf(d + 0.6f * dpiScale) /
                                                   (0.85f * dpiScale),
                                               0.0f, 1.0f);
                        if (rim > 0.01f) {
                            if (hov) {
                                BlendPremul(row[x], 59.0f, 130.0f, 246.0f,
                                            0.72f * rim * cov);
                            } else {
                                BlendPremul(row[x],
                                            light ? 170.0f : 255.0f,
                                            light ? 182.0f : 255.0f,
                                            light ? 204.0f : 255.0f,
                                            (light ? 0.45f : 0.12f) * rim * cov);
                            }
                        }
                    }
                }
                const TrayEntry& te = entries[i];
                if (!te.iconPixels.empty() && te.iconW > 0 && te.iconH > 0) {
                    float iSz = static_cast<float>(ScaleDpi(24, dpi));
                    BlitIconBilinear(bits, w, h, te.iconPixels, te.iconW,
                                     te.iconH, cx - iSz * 0.5f,
                                     cy - iSz * 0.5f, iSz, 1.0f);
                } else if (hdrFont) {
                    std::wstring init =
                        te.name.empty() ? L"•" : te.name.substr(0, 1);
                    DrawTextAlphaMasked(bits, w, h, cr, init, hdrFont, accent,
                                        DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                        false, 1.0f);
                }
            }
        }

        // Hairline divider above footer.
        {
            int dy = tl.footerRect.top - ScaleDpi(5, dpi);
            if (dy >= 0 && dy < h) {
                uint32_t* row = bits + static_cast<size_t>(dy) * w;
                for (int x = tl.headerRect.left; x < tl.headerRect.right; x++) {
                    BlendPremul(row[x], light ? 150.0f : 255.0f,
                                light ? 160.0f : 255.0f,
                                light ? 182.0f : 255.0f, light ? 0.25f : 0.14f);
                }
            }
        }

        // Footer caption (shows hovered app name) + "Native tray" pill button.
        std::wstring footTxt =
            (hoverIdx >= 0 && hoverIdx < static_cast<int>(entries.size()))
                ? entries[hoverIdx].name
                : L"Right-click for options";
        if (capFont) {
            DrawTextAlphaMasked(
                bits, w, h, tl.footerRect, footTxt, capFont,
                (hoverIdx >= 0) ? fg : muted,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS, false,
                1.0f);
        }
        {
            const RECT& br = tl.nativeBtnRect;
            float cx = (br.left + br.right) * 0.5f;
            float cy = (br.top + br.bottom) * 0.5f;
            float hw = (br.right - br.left) * 0.5f;
            float hh = (br.bottom - br.top) * 0.5f;
            for (int y = std::max(0, static_cast<int>(br.top));
                 y < std::min(h, static_cast<int>(br.bottom)); y++) {
                uint32_t* row = bits + static_cast<size_t>(y) * w;
                for (int x = std::max(0, static_cast<int>(br.left));
                     x < std::min(w, static_cast<int>(br.right)); x++) {
                    float d = SdRoundedBoxDock(x + 0.5f - cx, y + 0.5f - cy,
                                               hw, hh, hh);
                    float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                    if (cov > 0.001f) {
                        if (hoverNativeBtn) {
                            BlendPremul(row[x], 59.0f, 130.0f, 246.0f,
                                        0.88f * cov);
                        } else {
                            BlendPremul(row[x], light ? 0.0f : 255.0f,
                                        light ? 0.0f : 255.0f,
                                        light ? 0.0f : 255.0f,
                                        (light ? 0.07f : 0.12f) * cov);
                        }
                    }
                }
            }
            if (smFont) {
                DrawTextAlphaMasked(bits, w, h, br, L"Native tray", smFont,
                                    hoverNativeBtn ? RGB(255, 255, 255) : fg,
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                    false, 1.0f);
            }
        }

        if (hdrFont) DeleteObject(hdrFont);
        if (smFont) DeleteObject(smFont);
        if (capFont) DeleteObject(capFont);
    }

    static void DrawVectorChevronIcon(uint32_t* bits,
                                      int w,
                                      int h,
                                      float cx,
                                      float cy,
                                      float sz,
                                      bool flippedDown,
                                      int theme,
                                      float dpiScale,
                                      float masterAlpha) {
        float inkR = (theme == 0) ? 40.0f : 246.0f;
        float inkG = (theme == 0) ? 48.0f : 248.0f;
        float inkB = (theme == 0) ? 68.0f : 255.0f;
        float halfW = sz * 0.30f;
        float halfH = sz * 0.16f;
        float stroke = std::max(1.5f, 1.75f * dpiScale);
        float tipY = flippedDown ? (cy + halfH) : (cy - halfH);
        float wingY = flippedDown ? (cy - halfH) : (cy + halfH);

        auto segD = [](float px, float py, float ax, float ay, float bx,
                       float by) -> float {
            float abx = bx - ax, aby = by - ay;
            float l2 = abx * abx + aby * aby;
            float t = l2 > 0.0001f
                          ? std::clamp(((px - ax) * abx + (py - ay) * aby) / l2,
                                       0.0f, 1.0f)
                          : 0.0f;
            return hypotf(px - (ax + abx * t), py - (ay + aby * t));
        };
        int x0 = std::max(0, static_cast<int>(cx - halfW - 4));
        int x1 = std::min(w, static_cast<int>(cx + halfW + 5));
        int y0 = std::max(0, static_cast<int>(cy - halfH - 4));
        int y1 = std::min(h, static_cast<int>(cy + halfH + 5));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float fx = x + 0.5f, fy = y + 0.5f;
                float d1 = segD(fx, fy, cx - halfW, wingY, cx, tipY);
                float d2 = segD(fx, fy, cx, tipY, cx + halfW, wingY);
                float d = std::min(d1, d2) - stroke * 0.5f;
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.90f * cov * masterAlpha);
                }
            }
        }
    }

    static bool IsForegroundFullscreenApp(const RECT& monRc) {
        HWND fg = GetForegroundWindow();
        if (!fg || !IsWindow(fg) || !IsWindowVisible(fg) || IsIconic(fg)) {
            return false;
        }
        WCHAR cls[128] = {};
        GetClassNameW(fg, cls, ARRAYSIZE(cls));
        if (DesktopTaskbarAutoHider::IsIgnoredClass(cls) ||
            DesktopTaskbarAutoHider::IsShellFlyoutWindow(fg)) {
            return false;
        }
        // Normal maximized windows keep WS_CAPTION; F11 videos & games do not.
        LONG_PTR style = GetWindowLongPtrW(fg, GWL_STYLE);
        if (style & WS_CAPTION) return false;
        RECT rc = {};
        if (!GetWindowRect(fg, &rc)) return false;
        return rc.left <= monRc.left + 1 && rc.top <= monRc.top + 1 &&
               rc.right >= monRc.right - 1 && rc.bottom >= monRc.bottom - 1;
    }

    // Full-width edge-to-edge OS26 Liquid Glass taskbar for app windows.
    static DockLayout ComputeFullWidthLayout(
        const std::vector<DockItem>& items,
        const ClearMacDockState& state,
        int dpi,
        int screenW,
        bool showBattery = false,
        int overrideBarH = 0) {
        DockLayout lay;
        lay.fullWidth = true;
        int defaultBarH =
            ScaleDpi(state.sizeMode == 0 ? 44 : (state.sizeMode == 2 ? 54 : 48), dpi);
        int barH = (overrideBarH >= 28 && overrideBarH <= 96) ? overrideBarH
                                                              : defaultBarH;
        int iconPx = ScaleDpi(state.sizeMode == 0 ? 28 : (state.sizeMode == 2 ? 34 : 30), dpi);
        int gap = ScaleDpi(state.sizeMode == 0 ? 12 : (state.sizeMode == 2 ? 18 : 15), dpi);
        int sepW = std::max(1, ScaleDpi(1, dpi));
        int sepSlotW = sepW + ScaleDpi(14, dpi);

        lay.shadowPadX = 0;
        lay.shadowPadBottom = 0;
        // Transparent top headroom solely for hover tooltips & gentle icon lift.
        lay.shadowPadTop = ScaleDpi(54, dpi);
        lay.canvasW = std::max(ScaleDpi(480, dpi), screenW);
        lay.canvasH = lay.shadowPadTop + barH;
        lay.dockPill = {0, lay.shadowPadTop, lay.canvasW,
                        lay.shadowPadTop + barH};
        lay.dockCornerR = 0;
        lay.clockPill = {0, 0, 0, 0};

        // Right-aligned tray + language + controls + bell + compact live clock.
        int rx = lay.canvasW - ScaleDpi(12, dpi);
        int vPad = ScaleDpi(8, dpi);
        int chipH = ScaleDpi(24, dpi);
        int chipTop = lay.dockPill.top + (barH - chipH) / 2;
        int sGap = ScaleDpi(5, dpi);

        int clockW = ScaleDpi(88, dpi);
        lay.clockTextRect = {rx - clockW, lay.dockPill.top + ScaleDpi(2, dpi),
                             rx, lay.dockPill.bottom - ScaleDpi(2, dpi)};
        rx = lay.clockTextRect.left - ScaleDpi(6, dpi);

        int bellW = ScaleDpi(28, dpi);
        lay.notifyRect = {rx - bellW, lay.dockPill.top + vPad, rx,
                          lay.dockPill.bottom - vPad};
        rx = lay.notifyRect.left - sGap;

        int ctrlW = ScaleDpi(showBattery ? 78 : 50, dpi);
        lay.controlsRect = {rx - ctrlW, lay.dockPill.top + vPad, rx,
                            lay.dockPill.bottom - vPad};
        rx = lay.controlsRect.left - sGap;

        int langW = ScaleDpi(34, dpi);
        lay.langRect = {rx - langW, chipTop, rx, chipTop + chipH};
        rx = lay.langRect.left - sGap;

        if (state.showTrayChevron) {
            int chevW = ScaleDpi(24, dpi);
            lay.chevronRect = {rx - chevW, lay.dockPill.top + vPad, rx,
                               lay.dockPill.bottom - vPad};
            rx = lay.chevronRect.left - ScaleDpi(10, dpi);
        }

        // Center app icons across screen width, avoiding overlap with right tray.
        int contentW = 0;
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) contentW += gap;
            contentW += (items[i].kind == ItemKind::Separator) ? sepSlotW
                                                               : iconPx;
        }
        int startX = (lay.canvasW - contentW) / 2;
        if (startX + contentW > rx - ScaleDpi(8, dpi)) {
            startX = std::max(ScaleDpi(10, dpi),
                              rx - ScaleDpi(8, dpi) - contentW);
        }
        int iconTop = lay.dockPill.top + (barH - iconPx) / 2;
        lay.itemRects.resize(items.size());
        int ix = startX;
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) ix += gap;
            if (items[i].kind == ItemKind::Separator) {
                lay.itemRects[i] = {ix, iconTop + ScaleDpi(4, dpi),
                                    ix + sepSlotW,
                                    iconTop + iconPx - ScaleDpi(4, dpi)};
                ix += sepSlotW;
            } else {
                lay.itemRects[i] = {ix, iconTop, ix + iconPx, iconTop + iconPx};
                ix += iconPx;
            }
        }
        return lay;
    }

    static void DrawFullWidthGlassBar(uint32_t* dst,
                                      int w,
                                      int h,
                                      const RECT& rc,
                                      int theme,
                                      float dpiScale,
                                      float masterAlpha,
                                      const uint32_t* blurBg) {
        int y0 = std::max(0, static_cast<int>(rc.top));
        int y1 = std::min(h, static_cast<int>(rc.bottom));
        int x0 = std::max(0, static_cast<int>(rc.left));
        int x1 = std::min(w, static_cast<int>(rc.right));
        int bh = std::max(1, y1 - y0);
        (void)blurBg;
        for (int y = y0; y < y1; y++) {
            float ny = static_cast<float>(y - y0) / static_cast<float>(bh);
            uint32_t* row = dst + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                if (theme == 0) {
                    // OS26 Light Liquid Glass full-width band.
                    float sheen = (1.0f - ny) * 0.05f;
                    BlendPremul(row[x], 244.0f, 246.0f, 253.0f,
                                (0.86f + sheen) * masterAlpha);
                } else if (theme == 1) {
                    // OS26 Smoked Crystal full-width band.
                    float sheen = (1.0f - ny) * 0.06f;
                    BlendPremul(row[x], 46.0f, 52.0f, 72.0f,
                                (0.82f + sheen) * masterAlpha);
                } else {
                    // OS26 Dark Obsidian full-width band.
                    float sheen = (1.0f - ny) * 0.04f;
                    BlendPremul(row[x], 18.0f, 21.0f, 30.0f,
                                (0.89f + sheen) * masterAlpha);
                }
            }
            // Subtle crisp 1px top specular glass hairline.
            float edgeD = static_cast<float>(y - y0);
            if (edgeD < std::max(1.0f, 1.0f * dpiScale)) {
                for (int x = x0; x < x1; x++) {
                    if (theme == 0) {
                        BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                    0.85f * masterAlpha);
                    } else {
                        BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                    0.22f * masterAlpha);
                    }
                }
            }
        }
    }

    // Pure geometry calculator (also unit-tested!).
    static DockLayout ComputeLayout(const std::vector<DockItem>& items,
                                    const ClearMacDockState& state,
                                    int dpi,
                                    bool showBattery = false) {
        DockLayout lay;
        int iconPx = state.IconPx(dpi);
        int padX = state.PadXPx(dpi);
        int padY = state.PadYPx(dpi);
        int gap = state.GapPx(dpi);
        int pillH = iconPx + padY * 2;
        int sepW = std::max(1, ScaleDpi(1, dpi));
        int sepSlotW = sepW + ScaleDpi(10, dpi);

        lay.shadowPadX = ScaleDpi(26, dpi);
        // Generous top headroom for magnified icons + floating glass tooltip.
        lay.shadowPadTop = ScaleDpi(64, dpi);
        lay.shadowPadBottom = ScaleDpi(24, dpi);

        int contentW = 0;
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) contentW += gap;
            contentW += (items[i].kind == ItemKind::Separator) ? sepSlotW
                                                               : iconPx;
        }
        int dockW = std::max(ScaleDpi(120, dpi), contentW + padX * 2);

        lay.dockPill = {lay.shadowPadX, lay.shadowPadTop,
                        lay.shadowPadX + dockW, lay.shadowPadTop + pillH};
        // Full smooth capsule radius matching macOS/OS26 sleek pill proportions.
        lay.dockCornerR = pillH / 2;

        int totalPillRight = lay.dockPill.right;
        if (state.showClock) {
            int pillGap = ScaleDpi(10, dpi);
            int sPadX = ScaleDpi(state.sizeMode == 0 ? 11 : state.sizeMode == 2 ? 15 : 13, dpi);
            int chevW = state.showTrayChevron
                            ? ScaleDpi(state.sizeMode == 0 ? 22 : state.sizeMode == 2 ? 26 : 24, dpi)
                            : 0;
            int chevGap = state.showTrayChevron ? ScaleDpi(6, dpi) : 0;
            int langW = ScaleDpi(state.sizeMode == 0 ? 34 : state.sizeMode == 2 ? 42 : 38, dpi);
            int ctrlW = ScaleDpi((showBattery ? 82 : 52) +
                                     (state.sizeMode == 0 ? -4 : state.sizeMode == 2 ? 12 : 4),
                                 dpi);
            int bellW = ScaleDpi(state.sizeMode == 0 ? 28 : state.sizeMode == 2 ? 34 : 30, dpi);
            int sGap = ScaleDpi(5, dpi);
            int pillW = sPadX * 2 + chevW + chevGap + langW + sGap + ctrlW + sGap + bellW;

            lay.clockPill = {lay.dockPill.right + pillGap, lay.dockPill.top,
                             lay.dockPill.right + pillGap + pillW,
                             lay.dockPill.bottom};
            lay.clockCornerR = lay.dockCornerR;
            int chipH = ScaleDpi(state.sizeMode == 0 ? 23 : state.sizeMode == 2 ? 29 : 26, dpi);
            int chipTop = (lay.clockPill.top + lay.clockPill.bottom - chipH) / 2;
            int vPad = ScaleDpi(9, dpi);
            int x0 = lay.clockPill.left + sPadX;
            if (state.showTrayChevron) {
                lay.chevronRect = {x0, lay.clockPill.top + vPad,
                                   x0 + chevW, lay.clockPill.bottom - vPad};
                x0 += chevW + chevGap;
            }
            lay.langRect = {x0, chipTop, x0 + langW, chipTop + chipH};
            x0 += langW + sGap;
            lay.controlsRect = {x0, lay.clockPill.top + vPad,
                                x0 + ctrlW, lay.clockPill.bottom - vPad};
            x0 += ctrlW + sGap;
            lay.notifyRect = {x0, lay.clockPill.top + vPad,
                              x0 + bellW, lay.clockPill.bottom - vPad};
            totalPillRight = lay.clockPill.right;
        }

        lay.canvasW = totalPillRight + lay.shadowPadX;
        lay.canvasH = lay.dockPill.bottom + lay.shadowPadBottom;

        lay.itemRects.resize(items.size());
        int curX = lay.dockPill.left + padX;
        int iconTop = lay.dockPill.top + padY - std::max(1, ScaleDpi(1, dpi));
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) curX += gap;
            if (items[i].kind == ItemKind::Separator) {
                lay.itemRects[i] = {curX, iconTop + ScaleDpi(6, dpi),
                                    curX + sepSlotW,
                                    iconTop + iconPx - ScaleDpi(6, dpi)};
                curX += sepSlotW;
            } else {
                lay.itemRects[i] = {curX, iconTop, curX + iconPx,
                                    iconTop + iconPx};
                curX += iconPx;
            }
        }
        return lay;
    }

    static void BlendPremul(uint32_t& dst,
                            float r,
                            float g,
                            float b,
                            float a) {
        if (a <= 0.001f) return;
        a = std::clamp(a, 0.0f, 1.0f);
        float invA = 1.0f - a;
        float db = static_cast<float>(dst & 0xFFu);
        float dg = static_cast<float>((dst >> 8) & 0xFFu);
        float dr = static_cast<float>((dst >> 16) & 0xFFu);
        float da = static_cast<float>((dst >> 24) & 0xFFu);

        float ob = b * a + db * invA;
        float og = g * a + dg * invA;
        float or_ = r * a + dr * invA;
        float oa = a * 255.0f + da * invA;
        dst = (static_cast<uint32_t>(std::clamp(ob + 0.5f, 0.0f, 255.0f))) |
              (static_cast<uint32_t>(std::clamp(og + 0.5f, 0.0f, 255.0f))
               << 8) |
              (static_cast<uint32_t>(std::clamp(or_ + 0.5f, 0.0f, 255.0f))
               << 16) |
              (static_cast<uint32_t>(std::clamp(oa + 0.5f, 0.0f, 255.0f))
               << 24);
    }

    static void BlendPremulSrc(uint32_t& dst,
                               float pr,
                               float pg,
                               float pb,
                               float pa,
                               float masterAlpha) {
        if (masterAlpha <= 0.001f || pa <= 0.001f) return;
        float sa = std::clamp(pa * masterAlpha, 0.0f, 1.0f);
        float sr = pr * masterAlpha;
        float sg = pg * masterAlpha;
        float sb = pb * masterAlpha;
        float invA = 1.0f - sa;
        float db = static_cast<float>(dst & 0xFFu);
        float dg = static_cast<float>((dst >> 8) & 0xFFu);
        float dr = static_cast<float>((dst >> 16) & 0xFFu);
        float da = static_cast<float>((dst >> 24) & 0xFFu);
        dst = (static_cast<uint32_t>(std::clamp(sb + db * invA + 0.5f, 0.0f, 255.0f))) |
              (static_cast<uint32_t>(std::clamp(sg + dg * invA + 0.5f, 0.0f, 255.0f)) << 8) |
              (static_cast<uint32_t>(std::clamp(sr + dr * invA + 0.5f, 0.0f, 255.0f)) << 16) |
              (static_cast<uint32_t>(std::clamp(sa * 255.0f + da * invA + 0.5f, 0.0f, 255.0f)) << 24);
    }

    static float SdRoundedBoxDock(float px,
                                  float py,
                                  float hw,
                                  float hh,
                                  float r) {
        float qx = fabsf(px) - hw + r;
        float qy = fabsf(py) - hh + r;
        float ox = qx > 0.0f ? qx : 0.0f;
        float oy = qy > 0.0f ? qy : 0.0f;
        float outD = sqrtf(ox * ox + oy * oy);
        float inD = std::min(std::max(qx, qy), 0.0f);
        return outD + inD - r;
    }

    static float SdSegment(float px,
                           float py,
                           float ax,
                           float ay,
                           float bx,
                           float by) {
        float pax = px - ax, pay = py - ay;
        float bax = bx - ax, bay = by - ay;
        float denom = bax * bax + bay * bay;
        float h = denom > 0.0f ? (pax * bax + pay * bay) / denom : 0.0f;
        h = std::clamp(h, 0.0f, 1.0f);
        float dx = pax - bax * h;
        float dy = pay - bay * h;
        return sqrtf(dx * dx + dy * dy);
    }

    static void BlurBox2Pass(const uint32_t* src,
                             std::vector<uint32_t>& dst,
                             int w,
                             int h,
                             int radius) {
        if (!src || w <= 0 || h <= 0 || radius <= 0) return;
        std::vector<uint32_t> tmp(static_cast<size_t>(w) * h);
        dst.assign(static_cast<size_t>(w) * h, 0);
        const uint32_t* cur = src;
        uint32_t* out = tmp.data();
        for (int pass = 0; pass < 2; pass++) {
            // Horizontal pass.
            for (int y = 0; y < h; y++) {
                int rSum = 0, gSum = 0, bSum = 0, cnt = 0;
                const uint32_t* row = cur + static_cast<size_t>(y) * w;
                int xEnd = std::min(w - 1, radius);
                for (int x = 0; x <= xEnd; x++) {
                    uint32_t p = row[x];
                    bSum += static_cast<int>(p & 0xFFu);
                    gSum += static_cast<int>((p >> 8) & 0xFFu);
                    rSum += static_cast<int>((p >> 16) & 0xFFu);
                    cnt++;
                }
                for (int x = 0; x < w; x++) {
                    out[static_cast<size_t>(y) * w + x] =
                        0xFF000000u |
                        (static_cast<uint32_t>(rSum / cnt) << 16) |
                        (static_cast<uint32_t>(gSum / cnt) << 8) |
                        static_cast<uint32_t>(bSum / cnt);
                    int removeX = x - radius;
                    int addX = x + radius + 1;
                    if (removeX >= 0) {
                        uint32_t p = row[removeX];
                        bSum -= static_cast<int>(p & 0xFFu);
                        gSum -= static_cast<int>((p >> 8) & 0xFFu);
                        rSum -= static_cast<int>((p >> 16) & 0xFFu);
                        cnt--;
                    }
                    if (addX < w) {
                        uint32_t p = row[addX];
                        bSum += static_cast<int>(p & 0xFFu);
                        gSum += static_cast<int>((p >> 8) & 0xFFu);
                        rSum += static_cast<int>((p >> 16) & 0xFFu);
                        cnt++;
                    }
                }
            }
            // Vertical pass (always reads from tmp, writes to dst).
            uint32_t* vOut = dst.data();
            const uint32_t* vIn = out;
            for (int x = 0; x < w; x++) {
                int rSum = 0, gSum = 0, bSum = 0, cnt = 0;
                int yEnd = std::min(h - 1, radius);
                for (int y = 0; y <= yEnd; y++) {
                    uint32_t p = vIn[static_cast<size_t>(y) * w + x];
                    bSum += static_cast<int>(p & 0xFFu);
                    gSum += static_cast<int>((p >> 8) & 0xFFu);
                    rSum += static_cast<int>((p >> 16) & 0xFFu);
                    cnt++;
                }
                for (int y = 0; y < h; y++) {
                    vOut[static_cast<size_t>(y) * w + x] =
                        0xFF000000u |
                        (static_cast<uint32_t>(rSum / cnt) << 16) |
                        (static_cast<uint32_t>(gSum / cnt) << 8) |
                        static_cast<uint32_t>(bSum / cnt);
                    int removeY = y - radius;
                    int addY = y + radius + 1;
                    if (removeY >= 0) {
                        uint32_t p = vIn[static_cast<size_t>(removeY) * w + x];
                        bSum -= static_cast<int>(p & 0xFFu);
                        gSum -= static_cast<int>((p >> 8) & 0xFFu);
                        rSum -= static_cast<int>((p >> 16) & 0xFFu);
                        cnt--;
                    }
                    if (addY < h) {
                        uint32_t p = vIn[static_cast<size_t>(addY) * w + x];
                        bSum += static_cast<int>(p & 0xFFu);
                        gSum += static_cast<int>((p >> 8) & 0xFFu);
                        rSum += static_cast<int>((p >> 16) & 0xFFu);
                        cnt++;
                    }
                }
            }
            cur = dst.data();
            out = tmp.data();
        }
    }

    static void DrawGlassPill(uint32_t* bits,
                              int w,
                              int h,
                              const RECT& pill,
                              int cornerR,
                              int theme,
                              float dpiScale,
                              float masterAlpha,
                              const uint32_t* blurredBg) {
        if (!bits || pill.right <= pill.left || pill.bottom <= pill.top) return;
        float cx = (pill.left + pill.right) * 0.5f;
        float cy = (pill.top + pill.bottom) * 0.5f;
        float hw = (pill.right - pill.left) * 0.5f;
        float hh = (pill.bottom - pill.top) * 0.5f;
        float r = std::min(static_cast<float>(cornerR), std::min(hw, hh));

        int pad = static_cast<int>(26.0f * dpiScale) + 2;
        int x0 = std::max(0, static_cast<int>(pill.left) - pad);
        int y0 = std::max(0, static_cast<int>(pill.top) - pad);
        int x1 = std::min(w, static_cast<int>(pill.right) + pad);
        int y1 = std::min(h, static_cast<int>(pill.bottom) + pad);

        float shOff1 = 2.5f * dpiScale;
        float shBlur1 = 5.5f * dpiScale;
        float shOff2 = 9.0f * dpiScale;
        float shBlur2 = 17.0f * dpiScale;
        float outerBorderW = 1.0f * dpiScale;

        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float fx = x + 0.5f;
                float fy = y + 0.5f;
                float px = fx - cx;
                float py = fy - cy;
                float d = SdRoundedBoxDock(px, py, hw, hh, r);

                // Dual-layer floating drop shadow outside capsule (refined airy lift).
                if (d > -0.5f) {
                    float d1 = SdRoundedBoxDock(px, py - shOff1, hw, hh, r);
                    if (d1 > 0.0f && d1 < shBlur1 * 2.2f) {
                        float t = std::clamp(1.0f - d1 / (shBlur1 * 2.2f), 0.0f, 1.0f);
                        float a = t * t * (theme == 0 ? 0.11f : 0.22f) * masterAlpha;
                        BlendPremul(row[x], 18.0f, 22.0f, 38.0f, a);
                    }
                    float d2 = SdRoundedBoxDock(px, py - shOff2, hw, hh, r);
                    if (d2 > 0.0f && d2 < shBlur2 * 1.9f) {
                        float t = std::clamp(1.0f - d2 / (shBlur2 * 1.9f), 0.0f, 1.0f);
                        float a = t * t * (theme == 0 ? 0.11f : 0.20f) * masterAlpha;
                        BlendPremul(row[x], 22.0f, 20.0f, 44.0f, a);
                    }
                }

                // Inside capsule body.
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov <= 0.001f) continue;

                // Optional real/offline blurred wallpaper refraction pass.
                if (blurredBg) {
                    uint32_t bp = blurredBg[static_cast<size_t>(y) * w + x];
                    float br = static_cast<float>((bp >> 16) & 0xFFu);
                    float bg = static_cast<float>((bp >> 8) & 0xFFu);
                    float bb = static_cast<float>(bp & 0xFFu);
                    float lum = br * 0.299f + bg * 0.587f + bb * 0.114f;
                    float sat = (theme == 0) ? 1.24f : (theme == 1 ? 1.20f : 1.12f);
                    float lift = (theme == 0) ? 1.13f : (theme == 1 ? 1.00f : 0.82f);
                    br = std::clamp((lum + (br - lum) * sat) * lift, 0.0f, 255.0f);
                    bg = std::clamp((lum + (bg - lum) * sat) * lift, 0.0f, 255.0f);
                    bb = std::clamp((lum + (bb - lum) * sat) * lift, 0.0f, 255.0f);
                    BlendPremul(row[x], br, bg, bb, cov * masterAlpha);
                }

                // Vertical normalized coordinate inside pill: 0=top, 1=bottom.
                float ny = std::clamp((py + hh) / (hh * 2.0f), 0.0f, 1.0f);

                // Liquid Glass interior wash (true translucent OS26 refraction — never flat opaque plastic!).
                if (theme == 0) {
                    float topGlint = powf(std::clamp(1.0f - ny * 2.1f, 0.0f, 1.0f), 1.8f);
                    float botCool = powf(std::clamp((ny - 0.58f) / 0.42f, 0.0f, 1.0f), 1.6f);
                    float washA = ((blurredBg ? 0.26f : 0.62f) +
                                   (blurredBg ? 0.22f : 0.14f) * topGlint +
                                   (blurredBg ? 0.06f : 0.0f) * botCool) *
                                  cov * masterAlpha;
                    float wr = 248.0f + 7.0f * topGlint - 12.0f * botCool;
                    float wg = 250.0f + 5.0f * topGlint - 8.0f * botCool;
                    float wb = 255.0f;
                    BlendPremul(row[x], wr, wg, wb, washA);
                } else if (theme == 1) {
                    // Smoked Crystal Glass.
                    float topGlint = powf(std::clamp(1.0f - ny * 2.4f, 0.0f, 1.0f), 2.0f);
                    float botRefract = powf(std::clamp((ny - 0.62f) / 0.38f, 0.0f, 1.0f), 1.8f);
                    float washA = ((blurredBg ? 0.34f : 0.54f) + 0.08f * topGlint) *
                                  cov * masterAlpha;
                    float wr = 28.0f + 46.0f * topGlint + 12.0f * botRefract;
                    float wg = 32.0f + 48.0f * topGlint + 16.0f * botRefract;
                    float wb = 46.0f + 58.0f * topGlint + 24.0f * botRefract;
                    BlendPremul(row[x], wr, wg, wb, washA);
                } else {
                    // Dark Obsidian Tahoe smoked glass.
                    float topGlint = powf(std::clamp(1.0f - ny * 2.2f, 0.0f, 1.0f), 1.8f);
                    float washA = ((blurredBg ? 0.54f : 0.72f) - 0.06f * topGlint) *
                                  cov * masterAlpha;
                    BlendPremul(row[x], 16.0f + 22.0f * topGlint,
                                18.0f + 24.0f * topGlint,
                                28.0f + 30.0f * topGlint, washA);
                }

                // Hair-thin silk outer Fresnel glass rim (1.0px).
                float rimMask = 1.0f - std::clamp(fabsf(d + outerBorderW * 0.45f) /
                                                      (0.70f * dpiScale),
                                                  0.0f, 1.0f);
                if (rimMask > 0.01f) {
                    float topLit = std::clamp(1.0f - ny * 1.55f, 0.0f, 1.0f);
                    float botLit = std::clamp((ny - 0.58f) / 0.42f, 0.0f, 1.0f);
                    if (theme == 0) {
                        // Subtle light glass definition: crisp white crest, faint cool edge on sides.
                        float side = 1.0f - std::max(topLit, botLit);
                        float rr = 255.0f - 58.0f * side;
                        float rg = 255.0f - 48.0f * side;
                        float rb = 255.0f - 28.0f * side;
                        float rimA = rimMask *
                                     std::clamp(0.46f + 0.40f * topLit + 0.22f * botLit,
                                                0.0f, 0.88f) *
                                     cov * masterAlpha;
                        BlendPremul(row[x], rr, rg, rb, rimA);
                    } else {
                        float rimA = rimMask *
                                     std::clamp(0.18f + 0.34f * topLit + 0.16f * botLit,
                                                0.0f, 0.72f) *
                                     cov * masterAlpha;
                        BlendPremul(row[x], 255.0f, 255.0f, 255.0f, rimA);
                    }
                }

                // Whisper-thin inner top specular crest.
                if (d < -0.7f * dpiScale && d > -2.4f * dpiScale) {
                    float topArc = powf(std::clamp(1.0f - ny * 3.4f, 0.0f, 1.0f), 1.7f);
                    if (topArc > 0.02f) {
                        float tMask = 1.0f - std::clamp(fabsf(d + 1.4f * dpiScale) / (0.7f * dpiScale), 0.0f, 1.0f);
                        BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                    tMask * topArc * (theme == 0 ? 0.56f : 0.18f) *
                                        cov * masterAlpha);
                    }
                }
            }
        }
    }

    static void DrawHoverSquircle(uint32_t* bits,
                                  int w,
                                  int h,
                                  const RECT& rc,
                                  int theme,
                                  float dpiScale,
                                  float strength) {
        if (strength <= 0.01f) return;
        float cx = (rc.left + rc.right) * 0.5f;
        float cy = (rc.top + rc.bottom) * 0.5f;
        float hw = (rc.right - rc.left) * 0.5f;
        float hh = (rc.bottom - rc.top) * 0.5f;
        float r = std::min(hw, hh) * 0.36f;
        int x0 = std::max(0, static_cast<int>(rc.left) - 2);
        int y0 = std::max(0, static_cast<int>(rc.top) - 2);
        int x1 = std::min(w, static_cast<int>(rc.right) + 2);
        int y1 = std::min(h, static_cast<int>(rc.bottom) + 2);
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float d = SdRoundedBoxDock(x + 0.5f - cx, y + 0.5f - cy, hw, hh, r);
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov <= 0.001f) continue;
                float ny = std::clamp((y + 0.5f - rc.top) / (hh * 2.0f), 0.0f, 1.0f);
                float baseA = (theme == 1 ? 0.24f : 0.16f) + 0.10f * (1.0f - ny);
                BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                            baseA * cov * strength);
                float rim = 1.0f - std::clamp(fabsf(d + 0.6f * dpiScale) / (0.8f * dpiScale), 0.0f, 1.0f);
                if (rim > 0.01f) {
                    BlendPremul(row[x], 255.0f, 255.0f, 255.0f,
                                0.38f * rim * cov * strength);
                }
            }
        }
    }

    static void DrawVectorStartIcon(uint32_t* bits,
                                    int w,
                                    int h,
                                    float cx,
                                    float cy,
                                    float sz,
                                    int theme,
                                    float masterAlpha) {
        // Sleek minimal 4-pane rounded Windows 11 emblem (no chunky backing box).
        float paneHalf = sz * 0.165f;
        float gap = sz * 0.036f;
        float corner = sz * 0.044f;
        float bound = sz * 0.42f;
        int x0 = std::max(0, static_cast<int>(cx - bound));
        int y0 = std::max(0, static_cast<int>(cy - bound));
        int x1 = std::min(w, static_cast<int>(cx + bound + 1));
        int y1 = std::min(h, static_cast<int>(cy + bound + 1));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float px = x + 0.5f - cx;
                float py = y + 0.5f - cy;
                float d0 = SdRoundedBoxDock(px + paneHalf + gap, py + paneHalf + gap, paneHalf, paneHalf, corner);
                float d1 = SdRoundedBoxDock(px - paneHalf - gap, py + paneHalf + gap, paneHalf, paneHalf, corner);
                float d2 = SdRoundedBoxDock(px + paneHalf + gap, py - paneHalf - gap, paneHalf, paneHalf, corner);
                float d3 = SdRoundedBoxDock(px - paneHalf - gap, py - paneHalf - gap, paneHalf, paneHalf, corner);
                float dPane = std::min(std::min(d0, d1), std::min(d2, d3));
                float pcov = std::clamp(0.5f - dPane, 0.0f, 1.0f);
                if (pcov > 0.001f) {
                    float gx = std::clamp((px + sz * 0.36f) / (sz * 0.72f), 0.0f, 1.0f);
                    float gy = std::clamp((py + sz * 0.36f) / (sz * 0.72f), 0.0f, 1.0f);
                    float r = theme == 0 ? (22.0f + 26.0f * (1.0f - gy))
                                         : (92.0f - 48.0f * gy + 18.0f * (1.0f - gx));
                    float g = theme == 0 ? (116.0f + 54.0f * (1.0f - gy))
                                         : (196.0f - 52.0f * gy + 24.0f * (1.0f - gx));
                    float b = theme == 0 ? 242.0f : 255.0f;
                    BlendPremul(row[x], std::clamp(r, 0.0f, 255.0f),
                                std::clamp(g, 0.0f, 255.0f), b,
                                0.96f * pcov * masterAlpha);
                }
            }
        }
    }

    static void DrawVectorSearchIcon(uint32_t* bits,
                                     int w,
                                     int h,
                                     float cx,
                                     float cy,
                                     float sz,
                                     int theme,
                                     float dpiScale,
                                     float masterAlpha) {
        // Sleek minimal magnifying glass matching real taskbar icon visual weight (no backing box).
        float glassR = sz * 0.195f;
        float lx = cx - sz * 0.045f;
        float ly = cy - sz * 0.045f;
        float stroke = std::max(1.6f, 1.9f * dpiScale);
        float ax = lx + glassR * 0.72f;
        float ay = ly + glassR * 0.72f;
        float bx = cx + sz * 0.24f;
        float by = cy + sz * 0.24f;
        float inkR = (theme == 0) ? 34.0f : 244.0f;
        float inkG = (theme == 0) ? 40.0f : 248.0f;
        float inkB = (theme == 0) ? 56.0f : 255.0f;

        float bound = sz * 0.44f;
        int x0 = std::max(0, static_cast<int>(cx - bound));
        int y0 = std::max(0, static_cast<int>(cy - bound));
        int x1 = std::min(w, static_cast<int>(cx + bound + 1));
        int y1 = std::min(h, static_cast<int>(cy + bound + 1));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float dc = fabsf(hypotf(x + 0.5f - lx, y + 0.5f - ly) - glassR) - stroke * 0.5f;
                float dh = SdSegment(x + 0.5f, y + 0.5f, ax, ay, bx, by) - stroke * 0.5f;
                float d = std::min(dc, dh);
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB, 0.92f * cov * masterAlpha);
                }
            }
        }
    }

    static void DrawVectorTrashIcon(uint32_t* bits,
                                    int w,
                                    int h,
                                    float cx,
                                    float cy,
                                    float sz,
                                    int theme,
                                    float dpiScale,
                                    float masterAlpha) {
        float bodyHw = sz * 0.24f;
        float bodyHh = sz * 0.28f;
        float lidHw = sz * 0.30f;
        float lidY = cy - bodyHh - sz * 0.04f;
        float inkR = (theme == 0) ? 42.0f : 244.0f;
        float inkG = (theme == 0) ? 50.0f : 248.0f;
        float inkB = (theme == 0) ? 68.0f : 255.0f;
        float stroke = std::max(1.4f, 1.7f * dpiScale);

        int x0 = std::max(0, static_cast<int>(cx - sz * 0.45f));
        int y0 = std::max(0, static_cast<int>(cy - sz * 0.48f));
        int x1 = std::min(w, static_cast<int>(cx + sz * 0.45f + 1));
        int y1 = std::min(h, static_cast<int>(cy + sz * 0.48f + 1));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float fx = x + 0.5f;
                float fy = y + 0.5f;
                float db = SdRoundedBoxDock(fx - cx, fy - (cy + sz * 0.04f),
                                            bodyHw, bodyHh, sz * 0.07f);
                float bodyFill = std::clamp(0.5f - db, 0.0f, 1.0f);
                if (bodyFill > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.18f * bodyFill * masterAlpha);
                }
                float dBodyStroke = fabsf(db + stroke * 0.5f) - stroke * 0.5f;
                float dLid = SdSegment(fx, fy, cx - lidHw, lidY, cx + lidHw, lidY) - stroke * 0.55f;
                float dHandle = SdSegment(fx, fy, cx - sz * 0.09f, lidY - sz * 0.07f,
                                          cx + sz * 0.09f, lidY - sz * 0.07f) - stroke * 0.48f;
                float dRib1 = SdSegment(fx, fy, cx - sz * 0.09f, cy - sz * 0.10f,
                                        cx - sz * 0.09f, cy + sz * 0.19f) - stroke * 0.36f;
                float dRib2 = SdSegment(fx, fy, cx + sz * 0.09f, cy - sz * 0.10f,
                                        cx + sz * 0.09f, cy + sz * 0.19f) - stroke * 0.36f;
                float d = std::min(std::min(dBodyStroke, dLid),
                                   std::min(dHandle, std::min(dRib1, dRib2)));
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.88f * cov * masterAlpha);
                }
            }
        }
    }

    static void DrawSeparator(uint32_t* bits,
                              int w,
                              int h,
                              const RECT& rc,
                              int theme,
                              float dpiScale,
                              float masterAlpha) {
        float cx = (rc.left + rc.right) * 0.5f;
        float top = static_cast<float>(rc.top);
        float bot = static_cast<float>(rc.bottom);
        float hh = std::max(1.0f, (bot - top) * 0.5f);
        float cy = (top + bot) * 0.5f;
        float sepHalfW = std::max(0.55f, 0.65f * dpiScale);
        int x0 = std::max(0, static_cast<int>(cx - 3));
        int x1 = std::min(w, static_cast<int>(cx + 4));
        int y0 = std::max(0, static_cast<int>(top));
        int y1 = std::min(h, static_cast<int>(bot));
        for (int y = y0; y < y1; y++) {
            float vy = 1.0f - fabsf((y + 0.5f - cy) / hh);
            float taper = std::clamp(vy * 1.8f, 0.0f, 1.0f);
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float d = fabsf(x + 0.5f - cx) - sepHalfW;
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    float c = theme == 0 ? 36.0f : 255.0f;
                    float a = (theme == 0 ? 0.16f : 0.30f) * taper * cov * masterAlpha;
                    BlendPremul(row[x], c, c, c, a);
                }
            }
        }
    }

    static void BlitIconBilinear(uint32_t* dst,
                                 int dw,
                                 int dh,
                                 const std::vector<uint32_t>& src,
                                 int sw,
                                 int sh,
                                 float dstLeft,
                                 float dstTop,
                                 float dstSize,
                                 float masterAlpha) {
        if (src.empty() || sw <= 0 || sh <= 0 || dstSize <= 1.0f) return;
        int x0 = std::max(0, static_cast<int>(floorf(dstLeft)));
        int y0 = std::max(0, static_cast<int>(floorf(dstTop)));
        int x1 = std::min(dw, static_cast<int>(ceilf(dstLeft + dstSize)));
        int y1 = std::min(dh, static_cast<int>(ceilf(dstTop + dstSize)));
        float invSize = 1.0f / dstSize;

        for (int y = y0; y < y1; y++) {
            float v = (y + 0.5f - dstTop) * invSize * static_cast<float>(sh) - 0.5f;
            int iy = static_cast<int>(floorf(v));
            float fy = v - iy;
            int iy0 = std::clamp(iy, 0, sh - 1);
            int iy1 = std::clamp(iy + 1, 0, sh - 1);
            uint32_t* dRow = dst + static_cast<size_t>(y) * dw;
            for (int x = x0; x < x1; x++) {
                float u = (x + 0.5f - dstLeft) * invSize * static_cast<float>(sw) - 0.5f;
                int ix = static_cast<int>(floorf(u));
                float fx = u - ix;
                int ix0 = std::clamp(ix, 0, sw - 1);
                int ix1 = std::clamp(ix + 1, 0, sw - 1);

                auto sample = [&](int sx, int sy, int shift) -> float {
                    return static_cast<float>(
                        (src[static_cast<size_t>(sy) * sw + sx] >> shift) & 0xFFu);
                };
                auto bilerp = [&](int shift) -> float {
                    float c00 = sample(ix0, iy0, shift);
                    float c10 = sample(ix1, iy0, shift);
                    float c01 = sample(ix0, iy1, shift);
                    float c11 = sample(ix1, iy1, shift);
                    float top = c00 + (c10 - c00) * fx;
                    float bot = c01 + (c11 - c01) * fx;
                    return top + (bot - top) * fy;
                };
                float pb = bilerp(0);
                float pg = bilerp(8);
                float pr = bilerp(16);
                float pa = bilerp(24) / 255.0f;
                BlendPremulSrc(dRow[x], pr, pg, pb, pa, masterAlpha);
            }
        }
    }

    static void DrawRunningDot(uint32_t* bits,
                               int w,
                               int h,
                               float cx,
                               float cy,
                               bool active,
                               int theme,
                               float dpiScale,
                               float masterAlpha) {
        float hw = (active ? 5.2f : 1.9f) * dpiScale;
        float hh = 1.9f * dpiScale;
        float r = hh;
        int x0 = std::max(0, static_cast<int>(cx - hw - 6 * dpiScale));
        int y0 = std::max(0, static_cast<int>(cy - hh - 6 * dpiScale));
        int x1 = std::min(w, static_cast<int>(cx + hw + 6 * dpiScale + 1));
        int y1 = std::min(h, static_cast<int>(cy + hh + 6 * dpiScale + 1));
        float dotR = (theme == 0) ? (active ? 37.0f : 56.0f) : 255.0f;
        float dotG = (theme == 0) ? (active ? 99.0f : 65.0f) : 255.0f;
        float dotB = (theme == 0) ? (active ? 235.0f : 86.0f) : 255.0f;
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float d = SdRoundedBoxDock(x + 0.5f - cx, y + 0.5f - cy, hw, hh, r);
                if (active && d > 0.0f && d < 4.5f * dpiScale) {
                    float t = 1.0f - d / (4.5f * dpiScale);
                    if (theme == 0) {
                        BlendPremul(row[x], 37.0f, 99.0f, 235.0f,
                                    t * t * 0.24f * masterAlpha);
                    } else {
                        BlendPremul(row[x], 220.0f, 236.0f, 255.0f,
                                    t * t * 0.34f * masterAlpha);
                    }
                }
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], dotR, dotG, dotB,
                                (active ? 0.96f : 0.68f) * cov * masterAlpha);
                }
            }
        }
    }

    static void DrawVectorWifiIcon(uint32_t* bits,
                                   int w,
                                   int h,
                                   float cx,
                                   float cy,
                                   float sz,
                                   int theme,
                                   float dpiScale,
                                   float masterAlpha) {
        float inkR = (theme == 0) ? 36.0f : 244.0f;
        float inkG = (theme == 0) ? 43.0f : 248.0f;
        float inkB = (theme == 0) ? 60.0f : 255.0f;
        float ox = cx;
        float oy = cy + sz * 0.30f;
        float stroke = std::max(1.35f, 1.45f * dpiScale);
        float radii[3] = {sz * 0.24f, sz * 0.44f, sz * 0.64f};
        int x0 = std::max(0, static_cast<int>(cx - sz * 0.65f));
        int y0 = std::max(0, static_cast<int>(cy - sz * 0.55f));
        int x1 = std::min(w, static_cast<int>(cx + sz * 0.65f + 1));
        int y1 = std::min(h, static_cast<int>(cy + sz * 0.55f + 1));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float dx = x + 0.5f - ox;
                float dy = y + 0.5f - oy;
                float dist = hypotf(dx, dy);
                float d = dist - sz * 0.085f;  // Base dot.
                if (dy < 0.0f) {
                    float cosUp = -dy / std::max(dist, 0.001f);
                    if (cosUp > 0.66f) {
                        for (float rr : radii) {
                            float da = fabsf(dist - rr) - stroke * 0.5f;
                            if (da < d) d = da;
                        }
                    }
                }
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.90f * cov * masterAlpha);
                }
            }
        }
    }

    static void DrawVectorVolumeIcon(uint32_t* bits,
                                     int w,
                                     int h,
                                     float cx,
                                     float cy,
                                     float sz,
                                     int theme,
                                     float dpiScale,
                                     float masterAlpha) {
        float inkR = (theme == 0) ? 36.0f : 244.0f;
        float inkG = (theme == 0) ? 43.0f : 248.0f;
        float inkB = (theme == 0) ? 60.0f : 255.0f;
        float stroke = std::max(1.25f, 1.35f * dpiScale);
        float sx = cx - sz * 0.14f;
        int x0 = std::max(0, static_cast<int>(cx - sz * 0.62f));
        int y0 = std::max(0, static_cast<int>(cy - sz * 0.55f));
        int x1 = std::min(w, static_cast<int>(cx + sz * 0.62f + 1));
        int y1 = std::min(h, static_cast<int>(cy + sz * 0.55f + 1));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float fx = x + 0.5f;
                float fy = y + 0.5f;
                float px = fx - sx;
                float py = fy - cy;
                // Speaker body box.
                float dBody = SdRoundedBoxDock(px + sz * 0.22f, py,
                                               sz * 0.13f, sz * 0.14f,
                                               sz * 0.04f);
                // Speaker cone wedge between x = -0.14..+0.04*sz.
                float dCone = 100.0f;
                if (px >= -sz * 0.14f && px <= sz * 0.04f) {
                    float t = (px + sz * 0.14f) / (sz * 0.18f);
                    float maxY = sz * (0.14f + 0.18f * t);
                    dCone = std::max(fabsf(py) - maxY,
                                     std::max(-px - sz * 0.14f, px - sz * 0.04f));
                }
                float d = std::min(dBody, dCone);
                // Two clean sound waves to the right.
                float wx = fx - (sx + sz * 0.03f);
                if (wx > sz * 0.06f) {
                    float dist = hypotf(wx, py);
                    float cosR = wx / std::max(dist, 0.001f);
                    if (cosR > 0.60f) {
                        float w1 = fabsf(dist - sz * 0.20f) - stroke * 0.48f;
                        float w2 = fabsf(dist - sz * 0.36f) - stroke * 0.48f;
                        d = std::min(d, std::min(w1, w2));
                    }
                }
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.90f * cov * masterAlpha);
                }
            }
        }
    }

    static void DrawVectorBatteryIcon(uint32_t* bits,
                                      int w,
                                      int h,
                                      float cx,
                                      float cy,
                                      float sz,
                                      int pct,
                                      bool charging,
                                      int theme,
                                      float dpiScale,
                                      float masterAlpha) {
        float hw = sz * 0.56f;
        float hh = sz * 0.31f;
        float stroke = std::max(1.15f, 1.25f * dpiScale);
        float inkR = (theme == 0) ? 38.0f : 242.0f;
        float inkG = (theme == 0) ? 45.0f : 246.0f;
        float inkB = (theme == 0) ? 62.0f : 255.0f;
        float fillFrac = std::clamp(pct / 100.0f, 0.08f, 1.0f);
        float fR = charging ? 22.0f : (pct <= 20 ? 235.0f : inkR);
        float fG = charging ? 163.0f : (pct <= 20 ? 64.0f : inkG);
        float fB = charging ? 74.0f : (pct <= 20 ? 52.0f : inkB);
        int x0 = std::max(0, static_cast<int>(cx - hw - 4));
        int y0 = std::max(0, static_cast<int>(cy - hh - 4));
        int x1 = std::min(w, static_cast<int>(cx + hw + 6));
        int y1 = std::min(h, static_cast<int>(cy + hh + 4));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float px = x + 0.5f - (cx - 1.0f);
                float py = y + 0.5f - cy;
                float dOuter = SdRoundedBoxDock(px, py, hw, hh, hh * 0.38f);
                float dRing = fabsf(dOuter + stroke * 0.5f) - stroke * 0.5f;
                float dNub = SdRoundedBoxDock(px - (hw + 2.0f * dpiScale), py,
                                              1.1f * dpiScale, hh * 0.36f,
                                              0.9f * dpiScale);
                float d = std::min(dRing, dNub);
                float oCov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (oCov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.78f * oCov * masterAlpha);
                }
                // Inner live charge fill bar.
                float pad = stroke + 1.0f * dpiScale;
                float innerW = (hw - pad) * 2.0f * fillFrac;
                float innerLeft = -hw + pad;
                float innerH = hh - pad;
                float dFill = SdRoundedBoxDock(px - (innerLeft + innerW * 0.5f),
                                               py, innerW * 0.5f, innerH,
                                               innerH * 0.38f);
                float fCov = std::clamp(0.5f - dFill, 0.0f, 1.0f);
                if (fCov > 0.001f) {
                    BlendPremul(row[x], fR, fG, fB,
                                0.92f * fCov * masterAlpha);
                }
            }
        }
    }

    static void DrawVectorBellIcon(uint32_t* bits,
                                   int w,
                                   int h,
                                   float cx,
                                   float cy,
                                   float sz,
                                   int theme,
                                   float dpiScale,
                                   float masterAlpha) {
        float inkR = (theme == 0) ? 36.0f : 244.0f;
        float inkG = (theme == 0) ? 43.0f : 248.0f;
        float inkB = (theme == 0) ? 60.0f : 255.0f;
        float stroke = std::max(1.3f, 1.4f * dpiScale);
        int x0 = std::max(0, static_cast<int>(cx - sz * 0.62f));
        int y0 = std::max(0, static_cast<int>(cy - sz * 0.62f));
        int x1 = std::min(w, static_cast<int>(cx + sz * 0.62f + 1));
        int y1 = std::min(h, static_cast<int>(cy + sz * 0.62f + 1));
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float px = x + 0.5f - cx;
                float py = y + 0.5f - cy;
                // Sleek bell dome + flared rim + bottom clapper.
                float dDome = SdRoundedBoxDock(px, py + sz * 0.06f,
                                               sz * 0.25f, sz * 0.29f,
                                               sz * 0.22f);
                float dBell = std::min(
                    fabsf(dDome + stroke * 0.45f) - stroke * 0.45f,
                    SdSegment(px, py, -sz * 0.34f, sz * 0.20f,
                              sz * 0.34f, sz * 0.20f) - stroke * 0.48f);
                float dClap = hypotf(px, py - sz * 0.33f) - sz * 0.085f;
                float d = std::min(dBell, dClap);
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov > 0.001f) {
                    BlendPremul(row[x], inkR, inkG, inkB,
                                0.90f * cov * masterAlpha);
                }
                // Crisp subtle accent notification dot top-right.
                float dDot = hypotf(px - sz * 0.26f, py + sz * 0.28f) -
                             sz * 0.11f;
                float dotCov = std::clamp(0.5f - dDot, 0.0f, 1.0f);
                if (dotCov > 0.001f) {
                    BlendPremul(row[x], 37.0f, 99.0f, 235.0f,
                                0.98f * dotCov * masterAlpha);
                }
            }
        }
    }

    static void DrawChipHighlight(uint32_t* bits,
                                  int w,
                                  int h,
                                  const RECT& rc,
                                  int theme,
                                  float strength,
                                  bool subtleResting) {
        if (strength <= 0.01f && !subtleResting) return;
        float cx = (rc.left + rc.right) * 0.5f;
        float cy = (rc.top + rc.bottom) * 0.5f;
        float hw = (rc.right - rc.left) * 0.5f;
        float hh = (rc.bottom - rc.top) * 0.5f;
        float r = hh;
        int x0 = std::max(0, static_cast<int>(rc.left) - 1);
        int y0 = std::max(0, static_cast<int>(rc.top) - 1);
        int x1 = std::min(w, static_cast<int>(rc.right) + 1);
        int y1 = std::min(h, static_cast<int>(rc.bottom) + 1);
        for (int y = y0; y < y1; y++) {
            uint32_t* row = bits + static_cast<size_t>(y) * w;
            for (int x = x0; x < x1; x++) {
                float d = SdRoundedBoxDock(x + 0.5f - cx, y + 0.5f - cy, hw, hh, r);
                float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                if (cov <= 0.001f) continue;
                if (theme == 0) {
                    float a = (subtleResting ? 0.06f : 0.0f) + 0.09f * strength;
                    BlendPremul(row[x], 24.0f, 34.0f, 58.0f, a * cov);
                } else {
                    float a = (subtleResting ? 0.10f : 0.0f) + 0.14f * strength;
                    BlendPremul(row[x], 255.0f, 255.0f, 255.0f, a * cov);
                }
            }
        }
    }

    static void DrawTextAlphaMasked(uint32_t* dst,
                                    int dw,
                                    int dh,
                                    const RECT& box,
                                    const std::wstring& text,
                                    HFONT font,
                                    COLORREF color,
                                    UINT dtFlags,
                                    bool withShadow,
                                    float masterAlpha) {
        if (!dst || !font || text.empty()) return;
        int bw = box.right - box.left;
        int bh = box.bottom - box.top;
        if (bw <= 0 || bh <= 0) return;

        HDC mdc = CreateCompatibleDC(nullptr);
        if (!mdc) return;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = bw;
        bmi.bmiHeader.biHeight = -bh;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* tmpBits = nullptr;
        HBITMAP bmp =
            CreateDIBSection(mdc, &bmi, DIB_RGB_COLORS, &tmpBits, nullptr, 0);
        if (!bmp || !tmpBits) {
            if (bmp) DeleteObject(bmp);
            DeleteDC(mdc);
            return;
        }
        HGDIOBJ oldBmp = SelectObject(mdc, bmp);
        HGDIOBJ oldFont = SelectObject(mdc, font);
        memset(tmpBits, 0, static_cast<size_t>(bw) * bh * 4);
        SetBkMode(mdc, TRANSPARENT);
        SetTextColor(mdc, RGB(255, 255, 255));
        RECT lr = {0, 0, bw, bh};
        DrawTextW(mdc, text.c_str(), static_cast<int>(text.size()), &lr,
                  dtFlags | DT_NOPREFIX);
        GdiFlush();

        const uint32_t* mpx = static_cast<const uint32_t*>(tmpBits);
        float cr = static_cast<float>(GetRValue(color));
        float cg = static_cast<float>(GetGValue(color));
        float cb = static_cast<float>(GetBValue(color));

        if (withShadow) {
            for (int y = 0; y < bh; y++) {
                int dy = box.top + y + 1;
                if (dy < 0 || dy >= dh) continue;
                for (int x = 0; x < bw; x++) {
                    int dx = box.left + x;
                    if (dx < 0 || dx >= dw) continue;
                    uint32_t p = mpx[static_cast<size_t>(y) * bw + x];
                    float a = static_cast<float>(std::max(
                                  {p & 0xFFu, (p >> 8) & 0xFFu,
                                   (p >> 16) & 0xFFu})) /
                              255.0f;
                    if (a > 0.02f) {
                        BlendPremul(dst[static_cast<size_t>(dy) * dw + dx],
                                    8.0f, 10.0f, 20.0f,
                                    a * 0.34f * masterAlpha);
                    }
                }
            }
        }
        for (int y = 0; y < bh; y++) {
            int dy = box.top + y;
            if (dy < 0 || dy >= dh) continue;
            for (int x = 0; x < bw; x++) {
                int dx = box.left + x;
                if (dx < 0 || dx >= dw) continue;
                uint32_t p = mpx[static_cast<size_t>(y) * bw + x];
                float a = static_cast<float>(std::max(
                              {p & 0xFFu, (p >> 8) & 0xFFu,
                               (p >> 16) & 0xFFu})) /
                          255.0f;
                if (a > 0.01f) {
                    BlendPremul(dst[static_cast<size_t>(dy) * dw + dx], cr, cg,
                                cb, a * masterAlpha);
                }
            }
        }
        SelectObject(mdc, oldFont);
        SelectObject(mdc, oldBmp);
        DeleteObject(bmp);
        DeleteDC(mdc);
    }

    static void RenderDockSurface(uint32_t* dstBits,
                                  const DockLayout& lay,
                                  const std::vector<DockItem>& items,
                                  const ClearMacDockState& state,
                                  int dpi,
                                  int hoveredIdx,
                                  float hoverAmount,
                                  const SYSTEMTIME& st,
                                  bool is24h,
                                  float masterAlpha,
                                  const uint32_t* previewWallpaperBg = nullptr,
                                  const StatusInfo* statusInfo = nullptr,
                                  StatusZone hoveredStatus = StatusZone::None,
                                  const uint32_t* preBlurredGlassBg = nullptr,
                                  bool suppressItemTooltip = false,
                                  bool trayPopupOpen = false) {
        (void)st;
        (void)is24h;
        StatusInfo defStatus;
        const StatusInfo& si = statusInfo ? *statusInfo : defStatus;
        int w = lay.canvasW;
        int h = lay.canvasH;
        if (!dstBits || w <= 0 || h <= 0) return;

        float dpiScale = dpi / 96.0f;
        std::vector<uint32_t> blurredBg;
        const uint32_t* blurPtr = nullptr;
        if (previewWallpaperBg) {
            memcpy(dstBits, previewWallpaperBg,
                   static_cast<size_t>(w) * h * 4);
            BlurBox2Pass(previewWallpaperBg, blurredBg, w, h,
                         std::max(6, ScaleDpi(15, dpi)));
            blurPtr = blurredBg.empty() ? nullptr : blurredBg.data();
        } else {
            // Transparent outer canvas for UpdateLayeredWindow; only inside
            // the rounded glass capsules do we sample preBlurredGlassBg!
            memset(dstBits, 0, static_cast<size_t>(w) * h * 4);
            blurPtr = preBlurredGlassBg;
        }

        // Main dock capsule (or full-width edge-to-edge OS26 bar inside apps).
        if (lay.fullWidth) {
            DrawFullWidthGlassBar(dstBits, w, h, lay.dockPill, state.theme,
                                  dpiScale, masterAlpha, blurPtr);
        } else {
            DrawGlassPill(dstBits, w, h, lay.dockPill, lay.dockCornerR,
                          state.theme, dpiScale, masterAlpha, blurPtr);
            if (state.showClock && lay.clockPill.right > lay.clockPill.left) {
                DrawGlassPill(dstBits, w, h, lay.clockPill, lay.clockCornerR,
                              state.theme, dpiScale, masterAlpha, blurPtr);
            }
        }

        // Draw dock items inside & gracefully floating upward on hover.
        for (size_t i = 0; i < items.size(); i++) {
            const DockItem& it = items[i];
            const RECT& ir = lay.itemRects[i];
            if (it.kind == ItemKind::Separator) {
                DrawSeparator(dstBits, w, h, ir, state.theme, dpiScale,
                              masterAlpha);
                continue;
            }
            float baseSz = static_cast<float>(ir.right - ir.left);
            float maxSc = lay.fullWidth ? 1.10f : 1.24f;
            float sc = state.magnify ? std::clamp(it.scale, 1.0f, maxSc) : 1.0f;
            float drawSz = baseSz * sc;
            float lift = (sc - 1.0f) * baseSz * (lay.fullWidth ? 0.36f : 0.66f) +
                         it.bounceY * dpiScale;
            float cx = (ir.left + ir.right) * 0.5f;
            float cy = (ir.top + ir.bottom) * 0.5f - lift;

            // Subtle active/hover tile inside full-width taskbar mode (Windows 11 polish).
            if (lay.fullWidth && (it.isActive || static_cast<int>(i) == hoveredIdx)) {
                RECT tile = ir;
                InflateRect(&tile, ScaleDpi(5, dpi), ScaleDpi(4, dpi));
                float tcx = (tile.left + tile.right) * 0.5f;
                float tcy = (tile.top + tile.bottom) * 0.5f;
                float thw = (tile.right - tile.left) * 0.5f;
                float thh = (tile.bottom - tile.top) * 0.5f;
                float tr = static_cast<float>(ScaleDpi(7, dpi));
                for (int gy = std::max(0, static_cast<int>(tile.top));
                     gy < std::min(h, static_cast<int>(tile.bottom)); gy++) {
                    uint32_t* row = dstBits + static_cast<size_t>(gy) * w;
                    for (int gx = std::max(0, static_cast<int>(tile.left));
                         gx < std::min(w, static_cast<int>(tile.right)); gx++) {
                        float d = SdRoundedBoxDock(gx + 0.5f - tcx,
                                                   gy + 0.5f - tcy, thw, thh, tr);
                        float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                        if (cov <= 0.001f) continue;
                        if (state.theme == 0) {
                            BlendPremul(row[gx], 76.0f, 94.0f, 138.0f,
                                        (it.isActive ? 0.14f : 0.08f) * cov *
                                            masterAlpha);
                        } else {
                            BlendPremul(row[gx], 255.0f, 255.0f, 255.0f,
                                        (it.isActive ? 0.14f : 0.09f) * cov *
                                            masterAlpha);
                        }
                    }
                }
            }

            if (static_cast<int>(i) == hoveredIdx && hoverAmount > 0.02f) {
                float rad = drawSz * 0.70f;
                int gx0 = std::max(0, static_cast<int>(cx - rad));
                int gy0 = std::max(0, static_cast<int>(cy - rad));
                int gx1 = std::min(w, static_cast<int>(cx + rad + 1));
                int gy1 = std::min(h, static_cast<int>(cy + rad + 1));
                for (int gy = gy0; gy < gy1; gy++) {
                    uint32_t* row = dstBits + static_cast<size_t>(gy) * w;
                    for (int gx = gx0; gx < gx1; gx++) {
                        float dist = hypotf(gx + 0.5f - cx, gy + 0.5f - cy) / rad;
                        if (dist < 1.0f) {
                            float t = 1.0f - dist;
                            float ga = t * t * (state.theme == 0 ? 0.30f : 0.28f) *
                                       hoverAmount * masterAlpha;
                            BlendPremul(row[gx], 255.0f, 255.0f, 255.0f, ga);
                        }
                    }
                }
            }

            if (it.kind == ItemKind::Start) {
                DrawVectorStartIcon(dstBits, w, h, cx, cy, drawSz, state.theme,
                                    masterAlpha);
            } else if (it.kind == ItemKind::Search) {
                DrawVectorSearchIcon(dstBits, w, h, cx, cy, drawSz, state.theme,
                                     dpiScale, masterAlpha);
            } else if (!it.iconPixels.empty() && it.iconW > 0 && it.iconH > 0) {
                BlitIconBilinear(dstBits, w, h, it.iconPixels, it.iconW,
                                 it.iconH, cx - drawSz * 0.5f,
                                 cy - drawSz * 0.5f, drawSz, masterAlpha);
            } else if (it.kind == ItemKind::RecycleBin) {
                DrawVectorTrashIcon(dstBits, w, h, cx, cy, drawSz, state.theme,
                                    dpiScale, masterAlpha);
            }

            if (!it.windows.empty() || it.kind == ItemKind::RunningApp) {
                float dotY = static_cast<float>(lay.dockPill.bottom) -
                             std::max(3.5f, 4.5f * dpiScale);
                DrawRunningDot(dstBits, w, h, cx, dotY, it.isActive,
                               state.theme, dpiScale, masterAlpha);
            }
        }

        // Status & Control Cluster (detached pill on desktop OR right-aligned inside full-width bar).
        if ((lay.fullWidth || state.showClock) &&
            (lay.fullWidth || lay.clockPill.right > lay.clockPill.left)) {
            const RECT& barRc = lay.fullWidth ? lay.dockPill : lay.clockPill;
            COLORREF inkCol =
                (state.theme == 0) ? RGB(30, 36, 52) : RGB(246, 248, 255);
            bool textShadow = (state.theme != 0);

            // 0. Background / hidden tray overflow chevron ("^").
            if (state.showTrayChevron &&
                lay.chevronRect.right > lay.chevronRect.left) {
                float cHov = (hoveredStatus == StatusZone::Chevron ||
                              trayPopupOpen)
                                 ? 1.0f
                                 : 0.0f;
                DrawChipHighlight(dstBits, w, h, lay.chevronRect, state.theme,
                                  cHov, false);
                float chCx = (lay.chevronRect.left + lay.chevronRect.right) * 0.5f;
                float chCy = (lay.chevronRect.top + lay.chevronRect.bottom) * 0.5f;
                DrawVectorChevronIcon(dstBits, w, h, chCx, chCy,
                                      static_cast<float>(ScaleDpi(15, dpi)),
                                      trayPopupOpen, state.theme, dpiScale,
                                      masterAlpha);
                RECT chSep = {lay.chevronRect.right + ScaleDpi(2, dpi),
                              barRc.top + ScaleDpi(13, dpi),
                              lay.chevronRect.right + ScaleDpi(3, dpi),
                              barRc.bottom - ScaleDpi(13, dpi)};
                DrawSeparator(dstBits, w, h, chSep, state.theme, dpiScale,
                              masterAlpha);
            }

            // 1. Language badge (EN / AR).
            DrawChipHighlight(dstBits, w, h, lay.langRect, state.theme,
                              hoveredStatus == StatusZone::Lang ? 1.0f : 0.0f,
                              true);
            HFONT lf = CreateCustomFont(-MulDiv(8, dpi, 72), FW_SEMIBOLD,
                                        state.fontFamily, false, false);
            if (lf) {
                DrawTextAlphaMasked(dstBits, w, h, lay.langRect, si.langLabel,
                                    lf, inkCol,
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                    textShadow, masterAlpha);
                DeleteObject(lf);
            }

            // 2. Control Center cluster (Wi-Fi + Volume + optional live Battery).
            DrawChipHighlight(dstBits, w, h, lay.controlsRect, state.theme,
                              hoveredStatus == StatusZone::Controls ? 1.0f : 0.0f,
                              false);
            float ctrlCy = (lay.controlsRect.top + lay.controlsRect.bottom) * 0.5f;
            float iconSz = static_cast<float>(ScaleDpi(16, dpi));
            if (si.hasBattery) {
                float span = static_cast<float>(lay.controlsRect.right - lay.controlsRect.left);
                float wifiX = lay.controlsRect.left + span * 0.22f;
                float volX = lay.controlsRect.left + span * 0.50f;
                float batX = lay.controlsRect.left + span * 0.78f;
                DrawVectorWifiIcon(dstBits, w, h, wifiX, ctrlCy, iconSz,
                                   state.theme, dpiScale, masterAlpha);
                DrawVectorVolumeIcon(dstBits, w, h, volX, ctrlCy, iconSz,
                                     state.theme, dpiScale, masterAlpha);
                DrawVectorBatteryIcon(dstBits, w, h, batX, ctrlCy, iconSz * 0.96f,
                                      si.batteryPct, si.charging, state.theme,
                                      dpiScale, masterAlpha);
            } else {
                float span = static_cast<float>(lay.controlsRect.right - lay.controlsRect.left);
                float wifiX = lay.controlsRect.left + span * 0.30f;
                float volX = lay.controlsRect.left + span * 0.70f;
                DrawVectorWifiIcon(dstBits, w, h, wifiX, ctrlCy, iconSz,
                                   state.theme, dpiScale, masterAlpha);
                DrawVectorVolumeIcon(dstBits, w, h, volX, ctrlCy, iconSz,
                                     state.theme, dpiScale, masterAlpha);
            }

            // Hairline separator before Notifications bell.
            const RECT& barRef = lay.fullWidth ? lay.dockPill : lay.clockPill;
            RECT sepRc = {lay.notifyRect.left - ScaleDpi(2, dpi),
                          barRef.top + ScaleDpi(13, dpi),
                          lay.notifyRect.left - ScaleDpi(1, dpi),
                          barRef.bottom - ScaleDpi(13, dpi)};
            DrawSeparator(dstBits, w, h, sepRc, state.theme, dpiScale,
                          masterAlpha);

            // 3. Notifications Bell with modern accent dot.
            DrawChipHighlight(dstBits, w, h, lay.notifyRect, state.theme,
                              hoveredStatus == StatusZone::Notify ? 1.0f : 0.0f,
                              false);
            float bellCx = (lay.notifyRect.left + lay.notifyRect.right) * 0.5f;
            float bellCy = (lay.notifyRect.top + lay.notifyRect.bottom) * 0.5f;
            DrawVectorBellIcon(dstBits, w, h, bellCx, bellCy,
                               static_cast<float>(ScaleDpi(17, dpi)),
                               state.theme, dpiScale, masterAlpha);

            // 4. Compact live time & date ONLY on full-width app taskbar.
            if (lay.fullWidth &&
                lay.clockTextRect.right > lay.clockTextRect.left) {
                DrawChipHighlight(
                    dstBits, w, h, lay.clockTextRect, state.theme,
                    hoveredStatus == StatusZone::Clock ? 1.0f : 0.0f, false);
                WCHAR tBuf[24] = {};
                WCHAR dBuf[24] = {};
                if (is24h) {
                    swprintf_s(tBuf, L"%02d:%02d", st.wHour, st.wMinute);
                } else {
                    int hr12 = st.wHour % 12;
                    if (hr12 == 0) hr12 = 12;
                    swprintf_s(tBuf, L"%d:%02d %s", hr12, st.wMinute,
                               st.wHour >= 12 ? L"PM" : L"AM");
                }
                swprintf_s(dBuf, L"%d/%d/%d", st.wMonth, st.wDay, st.wYear);
                int midY = (lay.clockTextRect.top + lay.clockTextRect.bottom) / 2;
                int gapHalf = std::max(1, ScaleDpi(1, dpi));
                RECT tRc = {lay.clockTextRect.left,
                            lay.clockTextRect.top - ScaleDpi(1, dpi),
                            lay.clockTextRect.right - ScaleDpi(6, dpi),
                            midY - gapHalf};
                RECT dRc = {lay.clockTextRect.left, midY + gapHalf,
                            lay.clockTextRect.right - ScaleDpi(6, dpi),
                            lay.clockTextRect.bottom + ScaleDpi(1, dpi)};
                HFONT tf = CreateCustomFont(-MulDiv(19, dpi, 144), FW_BOLD,
                                            state.fontFamily, false, false);
                HFONT df = CreateCustomFont(-MulDiv(17, dpi, 144), FW_SEMIBOLD,
                                            state.fontFamily, false, false);
                if (tf) {
                    DrawTextAlphaMasked(dstBits, w, h, tRc, tBuf, tf, inkCol,
                                        DT_RIGHT | DT_BOTTOM | DT_SINGLELINE,
                                        textShadow, masterAlpha);
                    DeleteObject(tf);
                }
                if (df) {
                    COLORREF dCol = (state.theme == 0) ? RGB(40, 50, 72)
                                                       : RGB(224, 232, 246);
                    DrawTextAlphaMasked(dstBits, w, h, dRc, dBuf, df, dCol,
                                        DT_RIGHT | DT_TOP | DT_SINGLELINE,
                                        textShadow, masterAlpha);
                    DeleteObject(df);
                }
            }
        }

        // Floating Liquid Glass tooltip pill (either Dock icon OR Status zone).
        std::wstring tipText;
        RECT tipAnchor = {};
        float tipAlphaScale = 0.0f;
        if (!suppressItemTooltip && hoveredIdx >= 0 &&
            hoveredIdx < static_cast<int>(items.size()) &&
            items[hoveredIdx].kind != ItemKind::Separator &&
            !items[hoveredIdx].name.empty() && hoverAmount > 0.08f) {
            tipText = items[hoveredIdx].name;
            const RECT& ir = lay.itemRects[hoveredIdx];
            float baseSz = static_cast<float>(ir.right - ir.left);
            float sc = state.magnify ? std::clamp(items[hoveredIdx].scale, 1.0f, 1.24f) : 1.0f;
            float iconTop = (ir.top + ir.bottom) * 0.5f -
                            (sc - 1.0f) * baseSz * 0.66f -
                            baseSz * sc * 0.5f;
            tipAnchor = {ir.left, static_cast<LONG>(iconTop), ir.right, ir.bottom};
            tipAlphaScale = hoverAmount;
        } else if (hoveredStatus != StatusZone::None &&
                   (lay.fullWidth || state.showClock)) {
            if (hoveredStatus == StatusZone::Lang) {
                tipText = (si.langLabel == L"AR") ? L"العربية (Win+Space)"
                                                  : L"English (Win+Space)";
                tipAnchor = lay.langRect;
            } else if (hoveredStatus == StatusZone::Controls) {
                tipText = si.hasBattery
                              ? (L"Quick Settings · " +
                                 std::to_wstring(si.batteryPct) + L"%")
                              : L"Quick Settings";
                tipAnchor = lay.controlsRect;
            } else if (hoveredStatus == StatusZone::Notify) {
                tipText = L"Notifications";
                tipAnchor = lay.notifyRect;
            } else if (hoveredStatus == StatusZone::Chevron && !trayPopupOpen) {
                tipText = L"Show hidden icons";
                tipAnchor = lay.chevronRect;
            } else if (hoveredStatus == StatusZone::Clock) {
                tipText = L"Date & Notifications";
                tipAnchor = lay.clockTextRect;
            }
            tipAnchor.top =
                lay.fullWidth ? lay.dockPill.top : lay.clockPill.top;
            tipAlphaScale = 1.0f;
        }

        if (!tipText.empty() && tipAlphaScale > 0.08f) {
            HFONT tipFont = CreateCustomFont(-MulDiv(9, dpi, 72), FW_MEDIUM,
                                             state.fontFamily, false, false);
            if (tipFont) {
                HDC mdc = CreateCompatibleDC(nullptr);
                SIZE ext = {60, 18};
                if (mdc) {
                    HGDIOBJ of = SelectObject(mdc, tipFont);
                    GetTextExtentPoint32W(mdc, tipText.c_str(),
                                          static_cast<int>(tipText.size()),
                                          &ext);
                    SelectObject(mdc, of);
                    DeleteDC(mdc);
                }
                int tipPadX = ScaleDpi(11, dpi);
                int tipH = ScaleDpi(24, dpi);
                int tipW = std::min(w - 16, static_cast<int>(ext.cx) + tipPadX * 2);
                int tipCx = (tipAnchor.left + tipAnchor.right) / 2;
                int tipL = std::clamp(tipCx - tipW / 2, 8, std::max(8, w - tipW - 8));
                int tipB = std::max(tipH + 6, static_cast<int>(tipAnchor.top) - ScaleDpi(10, dpi));
                RECT tipRc = {tipL, tipB - tipH, tipL + tipW, tipB};
                float tipA = tipAlphaScale * masterAlpha;
                float tcx = (tipRc.left + tipRc.right) * 0.5f;
                float tcy = (tipRc.top + tipRc.bottom) * 0.5f;
                float thw = tipW * 0.5f;
                float thh = tipH * 0.5f;
                for (int y = std::max(0, static_cast<int>(tipRc.top) - 4);
                     y < std::min(h, static_cast<int>(tipRc.bottom) + 6); y++) {
                    uint32_t* row = dstBits + static_cast<size_t>(y) * w;
                    for (int x = std::max(0, static_cast<int>(tipRc.left) - 4);
                         x < std::min(w, static_cast<int>(tipRc.right) + 4); x++) {
                        float d = SdRoundedBoxDock(x + 0.5f - tcx, y + 0.5f - tcy,
                                                   thw, thh, thh);
                        if (d > 0.0f && d < 5.0f * dpiScale) {
                            float t = 1.0f - d / (5.0f * dpiScale);
                            BlendPremul(row[x], 16.0f, 20.0f, 34.0f,
                                        t * t * 0.16f * tipA);
                        }
                        float cov = std::clamp(0.5f - d, 0.0f, 1.0f);
                        if (cov > 0.001f) {
                            if (state.theme == 0) {
                                BlendPremul(row[x], 250.0f, 251.0f, 255.0f,
                                            0.90f * cov * tipA);
                            } else {
                                BlendPremul(row[x], 26.0f, 30.0f, 42.0f,
                                            0.84f * cov * tipA);
                            }
                            float rim = 1.0f - std::clamp(fabsf(d + 0.6f * dpiScale) / (0.8f * dpiScale), 0.0f, 1.0f);
                            if (rim > 0.01f) {
                                float rc = state.theme == 0 ? 190.0f : 255.0f;
                                BlendPremul(row[x], rc, rc, 255.0f,
                                            (state.theme == 0 ? 0.40f : 0.36f) * rim * cov * tipA);
                            }
                        }
                    }
                }
                COLORREF tipCol =
                    (state.theme == 0) ? RGB(26, 32, 46) : RGB(248, 250, 255);
                DrawTextAlphaMasked(dstBits, w, h, tipRc, tipText, tipFont,
                                    tipCol,
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                                    false, tipA);
                DeleteObject(tipFont);
            }
        }
    }

    // Consume force-reveal flag (when user chooses "Reveal native taskbar").
    bool IsForceRevealNativeActive() {
        if (m_revealNativeUntilMs == 0) return false;
        if (GetTickCount64() < m_revealNativeUntilMs) return true;
        m_revealNativeUntilMs = 0;
        return false;
    }

    bool IsFullWidthActive() const { return m_fullWidthActive; }

    void UnregisterAppBar() {
        if (m_appBarRegistered && m_dockHwnd && IsWindow(m_dockHwnd)) {
            APPBARDATA abd = {};
            abd.cbSize = sizeof(abd);
            abd.hWnd = m_dockHwnd;
            SHAppBarMessage(ABM_REMOVE, &abd);
        }
        m_appBarRegistered = false;
    }

    void UpdateAppBarReservation(const RECT& monRc,
                                 const RECT& workRc,
                                 int barH,
                                 bool wantFullWidth) {
        if (!wantFullWidth || !m_dockHwnd || !IsWindow(m_dockHwnd)) {
            UnregisterAppBar();
            return;
        }
        // Only register an AppBar when Windows' native taskbar is set to auto-hide
        // (i.e. NOT reserving bottom space). Never stack a second AppBar on top of
        // the hidden Shell_TrayWnd's existing reservation (which caused a blank gap!).
        APPBARDATA stateAbd = {};
        stateAbd.cbSize = sizeof(stateAbd);
        UINT tbState = static_cast<UINT>(SHAppBarMessage(ABM_GETSTATE, &stateAbd));
        bool nativeAutoHide = (tbState & ABS_AUTOHIDE) != 0;
        int reservedH = monRc.bottom - workRc.bottom;
        if (!nativeAutoHide || (!m_appBarRegistered && reservedH >= 24)) {
            UnregisterAppBar();
            return;
        }
        APPBARDATA abd = {};
        abd.cbSize = sizeof(abd);
        abd.hWnd = m_dockHwnd;
        abd.uCallbackMessage = WM_APP + 0x55;
        if (!m_appBarRegistered) {
            SHAppBarMessage(ABM_NEW, &abd);
            m_appBarRegistered = true;
        }
        abd.uEdge = ABE_BOTTOM;
        abd.rc = {monRc.left, monRc.bottom - barH, monRc.right, monRc.bottom};
        SHAppBarMessage(ABM_QUERYPOS, &abd);
        abd.rc.top = abd.rc.bottom - barH;
        SHAppBarMessage(ABM_SETPOS, &abd);
    }

    void Update(HWND listView,
                DesktopGroupManager& manager,
                bool wantVisible,
                bool enabled,
                bool fullWidthMode = false) {
        m_listView = listView;
        m_manager = &manager;
        if (!enabled) {
            HideImmediate();
            return;
        }
        if (!EnsureWindows(listView)) {
            return;
        }
        // Do not hide, refresh, or push the dock above an open context menu.
        if (m_menuOpen) {
            return;
        }

        // Hide during true borderless fullscreen games / F11 videos.
        if (wantVisible && fullWidthMode) {
            HMONITOR mon =
                MonitorFromWindow(listView ? listView : m_dockHwnd,
                                  MONITOR_DEFAULTTOPRIMARY);
            MONITORINFO mi = {};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(mon, &mi) &&
                IsForegroundFullscreenApp(mi.rcMonitor)) {
                wantVisible = false;
            }
        }

        if (m_fullWidthActive != fullWidthMode) {
            HidePreviewImmediate();
            HideTrayPopup();
            m_fullWidthActive = fullWidthMode;
            m_dirtyRender = true;
            if (!fullWidthMode) {
                UnregisterAppBar();
                m_backdropDirty = true;
            }
        }

        ULONGLONG now = GetTickCount64();
        if (!m_itemsLoaded || now - m_lastPinnedScanMs > 30000) {
            RefreshPinnedAndRunning(manager.m_dock);
            m_lastPinnedScanMs = now;
        } else if (now - m_lastRunningScanMs > 450) {
            RefreshRunningWindowsOnly(manager.m_dock);
            m_lastRunningScanMs = now;
        }

        if (m_fullWidthActive && m_lastMinute != GetCurrentMinuteKey()) {
            m_dirtyRender = true;
        }

        bool stateChanged = (m_showTarget != wantVisible);
        if (stateChanged) {
            m_showTarget = wantVisible;
            m_showAnimFrom = m_showProgress;
            m_showAnimTo = wantVisible ? 1.0f : 0.0f;
            m_showAnimStartMs = now;
            m_showAnimDurMs = wantVisible ? 180 : 120;
            m_showAnimActive = true;
            if (wantVisible) {
                if (!m_fullWidthActive) m_backdropDirty = true;
                m_visibleNow = true;
                m_showArmedAtMs = now;
                RenderAndPosition(listView, manager, false);
                ShowAllWindows();
            } else {
                UnregisterAppBar();
            }
            SetTimer(m_dockHwnd, kAnimTimerId, 16, nullptr);
        }

        if (m_showProgress > 0.01f || wantVisible) {
            bool statusChanged = PollLiveStatus();
            if (statusChanged || m_dirtyRender ||
                (!m_fullWidthActive && m_backdropDirty &&
                 now - m_showArmedAtMs >= 90)) {
                RenderAndPosition(listView, manager, false);
            }
        }
    }

    void RequestRefresh() {
        m_lastPinnedScanMs = 0;
        m_lastRunningScanMs = 0;
        m_backdropDirty = true;
        m_dirtyRender = true;
    }

    void InvalidateBackdrop() {
        m_backdropDirty = true;
        m_dirtyRender = true;
    }

    void DestroyAndUnregister() {
        UnregisterAppBar();
        HideTrayPopup();
        if (m_trayHwnd && IsWindow(m_trayHwnd)) {
            DestroyWindow(m_trayHwnd);
        }
        m_trayHwnd = nullptr;
        HidePreviewImmediate();
        if (m_previewHwnd && IsWindow(m_previewHwnd)) {
            DestroyWindow(m_previewHwnd);
        }
        m_previewHwnd = nullptr;
        ReleaseActiveContextMenu();
        if (m_dockHwnd && IsWindow(m_dockHwnd)) {
            KillTimer(m_dockHwnd, kAnimTimerId);
            KillTimer(m_dockHwnd, kPreviewShowTimerId);
            KillTimer(m_dockHwnd, kPreviewHideTimerId);
            KillTimer(m_dockHwnd, kPreviewRefreshTimerId);
            DestroyWindow(m_dockHwnd);
        }
        m_dockHwnd = nullptr;
        m_items.clear();
        m_trayEntries.clear();
        m_backdropRaw.clear();
        m_backdropBlurred.clear();
        m_backdropValid = false;
        m_backdropDirty = true;
        m_itemsLoaded = false;
        m_showProgress = 0.0f;
        m_showTarget = false;
        m_showAnimActive = false;
        m_visibleNow = false;
        if (m_classesRegistered) {
            UnregisterClassW(kDockWndClass, GetModInstance());
            UnregisterClassW(kPreviewWndClass, GetModInstance());
            UnregisterClassW(kTrayWndClass, GetModInstance());
            m_classesRegistered = false;
        }
    }

private:
    static HINSTANCE GetModInstance() {
        HMODULE mod = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&DockWndProc), &mod);
        return mod ? mod : GetModuleHandleW(nullptr);
    }

    static int GetCurrentMinuteKey() {
        SYSTEMTIME st = {};
        GetLocalTime(&st);
        return st.wDay * 1440 + st.wHour * 60 + st.wMinute;
    }

    static std::wstring ToLowerCopy(const std::wstring& s) {
        std::wstring out = s;
        for (auto& ch : out) {
            ch = static_cast<wchar_t>(towlower(ch));
        }
        return out;
    }

    static std::wstring StripExtension(const std::wstring& name) {
        size_t dot = name.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) {
            return name.substr(0, dot);
        }
        return name;
    }

    static void SendWinChord(WORD extraVk) {
        INPUT inputs[4] = {};
        UINT cnt = 0;
        inputs[cnt].type = INPUT_KEYBOARD;
        inputs[cnt].ki.wVk = VK_LWIN;
        cnt++;
        if (extraVk != 0) {
            inputs[cnt].type = INPUT_KEYBOARD;
            inputs[cnt].ki.wVk = extraVk;
            cnt++;
            inputs[cnt].type = INPUT_KEYBOARD;
            inputs[cnt].ki.wVk = extraVk;
            inputs[cnt].ki.dwFlags = KEYEVENTF_KEYUP;
            cnt++;
        }
        inputs[cnt].type = INPUT_KEYBOARD;
        inputs[cnt].ki.wVk = VK_LWIN;
        inputs[cnt].ki.dwFlags = KEYEVENTF_KEYUP;
        cnt++;
        SendInput(cnt, inputs, sizeof(INPUT));
    }

    static bool CaptureBitmapPixels(HBITMAP hBmp,
                                    std::vector<uint32_t>* outPx,
                                    int* outW,
                                    int* outH) {
        if (!hBmp || !outPx || !outW || !outH) return false;
        BITMAP bm = {};
        if (!GetObjectW(hBmp, sizeof(bm), &bm) || bm.bmWidth <= 0 ||
            bm.bmHeight <= 0) {
            return false;
        }
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = bm.bmWidth;
        bmi.bmiHeader.biHeight = -bm.bmHeight;  // top-down
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        outPx->assign(static_cast<size_t>(bm.bmWidth) * bm.bmHeight, 0);
        HDC hdc = GetDC(nullptr);
        int rows = GetDIBits(hdc, hBmp, 0, bm.bmHeight, outPx->data(), &bmi,
                             DIB_RGB_COLORS);
        ReleaseDC(nullptr, hdc);
        if (rows != bm.bmHeight) {
            outPx->clear();
            return false;
        }
        bool anyAlpha = false;
        bool needsPremul = false;
        for (uint32_t p : *outPx) {
            uint32_t a = p >> 24;
            if (a != 0) {
                anyAlpha = true;
                if (((p >> 16) & 0xFFu) > a || ((p >> 8) & 0xFFu) > a ||
                    (p & 0xFFu) > a) {
                    needsPremul = true;
                }
            }
        }
        if (!anyAlpha) {
            for (uint32_t& p : *outPx) {
                if ((p & 0x00FFFFFFu) != 0) {
                    p |= 0xFF000000u;
                }
            }
        } else if (needsPremul) {
            for (uint32_t& p : *outPx) {
                uint32_t a = p >> 24;
                uint32_t r = (((p >> 16) & 0xFFu) * a + 127u) / 255u;
                uint32_t g = (((p >> 8) & 0xFFu) * a + 127u) / 255u;
                uint32_t b = ((p & 0xFFu) * a + 127u) / 255u;
                p = (a << 24) | (r << 16) | (g << 8) | b;
            }
        }
        *outW = bm.bmWidth;
        *outH = bm.bmHeight;
        return true;
    }

    static bool ExtractShellIconPixels(const std::wstring& path,
                                       std::vector<uint32_t>* outPx,
                                       int* outW,
                                       int* outH) {
        if (path.empty() || !outPx || !outW || !outH) return false;
        // Try IShellItemImageFactory first for crisp 128x128 icons.
        IShellItemImageFactory* factory = nullptr;
        HRESULT hr = SHCreateItemFromParsingName(
            path.c_str(), nullptr, IID_PPV_ARGS(&factory));
        if (SUCCEEDED(hr) && factory) {
            HBITMAP hBmp = nullptr;
            SIZE sz = {128, 128};
            if (SUCCEEDED(factory->GetImage(
                    sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hBmp)) &&
                hBmp) {
                bool ok = CaptureBitmapPixels(hBmp, outPx, outW, outH);
                DeleteObject(hBmp);
                factory->Release();
                if (ok) return true;
            } else {
                factory->Release();
            }
        }
        // Fallback: SHGetFileInfoW + DrawIconEx into 32-bit DIB.
        SHFILEINFOW sfi = {};
        if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi),
                           SHGFI_ICON | SHGFI_LARGEICON) &&
            sfi.hIcon) {
            int sz = 64;
            HDC mdc = CreateCompatibleDC(nullptr);
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = sz;
            bmi.bmiHeader.biHeight = -sz;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            HBITMAP dib = CreateDIBSection(mdc, &bmi, DIB_RGB_COLORS, &bits,
                                           nullptr, 0);
            bool ok = false;
            if (dib && bits) {
                memset(bits, 0, static_cast<size_t>(sz) * sz * 4);
                HGDIOBJ ob = SelectObject(mdc, dib);
                DrawIconEx(mdc, 0, 0, sfi.hIcon, sz, sz, 0, nullptr, DI_NORMAL);
                GdiFlush();
                SelectObject(mdc, ob);
                outPx->assign(static_cast<const uint32_t*>(bits),
                              static_cast<const uint32_t*>(bits) +
                                  static_cast<size_t>(sz) * sz);
                bool anyAlpha = false;
                for (uint32_t p : *outPx) {
                    if ((p >> 24) != 0) {
                        anyAlpha = true;
                        break;
                    }
                }
                if (!anyAlpha) {
                    for (uint32_t& p : *outPx) {
                        if ((p & 0x00FFFFFFu) != 0) p |= 0xFF000000u;
                    }
                }
                *outW = sz;
                *outH = sz;
                ok = true;
            }
            if (dib) DeleteObject(dib);
            DeleteDC(mdc);
            DestroyIcon(sfi.hIcon);
            return ok;
        }
        return false;
    }

    static std::wstring ResolveShortcutTargetExe(const std::wstring& lnkPath) {
        std::wstring result;
        IShellLinkW* psl = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr,
                                       CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(&psl))) &&
            psl) {
            IPersistFile* ppf = nullptr;
            if (SUCCEEDED(psl->QueryInterface(IID_PPV_ARGS(&ppf))) && ppf) {
                if (SUCCEEDED(ppf->Load(lnkPath.c_str(), STGM_READ))) {
                    WCHAR target[MAX_PATH] = {};
                    if (SUCCEEDED(psl->GetPath(target, ARRAYSIZE(target),
                                               nullptr, SLGP_RAWPATH)) &&
                        target[0]) {
                        result = target;
                    }
                }
                ppf->Release();
            }
            psl->Release();
        }
        return result;
    }

    void RefreshPinnedAndRunning(const ClearMacDockState& state) {
        std::vector<DockItem> fresh;
        // Start & Search buttons.
        DockItem startIt;
        startIt.kind = ItemKind::Start;
        startIt.name = L"Start";
        fresh.push_back(std::move(startIt));

        if (state.showSearch) {
            DockItem searchIt;
            searchIt.kind = ItemKind::Search;
            searchIt.name = L"Search";
            fresh.push_back(std::move(searchIt));
        }

        DockItem sep1;
        sep1.kind = ItemKind::Separator;
        fresh.push_back(std::move(sep1));

        // Read pinned taskbar shortcuts from User Pinned\TaskBar (when enabled).
        int pinnedCount = 0;
        if (state.showPinned) {
            WCHAR appData[MAX_PATH] = {};
            std::wstring pinnedDir;
            if (GetEnvironmentVariableW(L"APPDATA", appData,
                                        ARRAYSIZE(appData)) > 0) {
                pinnedDir =
                    std::wstring(appData) +
                    L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar";
            }
            std::vector<std::wstring> lnkPaths;
            if (!pinnedDir.empty()) {
                WIN32_FIND_DATAW fd = {};
                std::wstring glob = pinnedDir + L"\\*.lnk";
                HANDLE hFind = FindFirstFileW(glob.c_str(), &fd);
                if (hFind != INVALID_HANDLE_VALUE) {
                    do {
                        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                            lnkPaths.push_back(pinnedDir + L"\\" +
                                               fd.cFileName);
                        }
                    } while (FindNextFileW(hFind, &fd));
                    FindClose(hFind);
                }
            }
            // Sort cleanly with File Explorer FIRST (macOS Finder-style ordering).
            auto isExplorerLnk = [](const std::wstring& path) {
                const wchar_t* fn = PathFindFileNameW(path.c_str());
                if (!fn) return false;
                std::wstring low = ToLowerCopy(fn);
                return low.find(L"file explorer") != std::wstring::npos ||
                       low == L"explorer.lnk";
            };
            std::sort(lnkPaths.begin(), lnkPaths.end(),
                      [&](const std::wstring& a, const std::wstring& b) {
                          bool ea = isExplorerLnk(a);
                          bool eb = isExplorerLnk(b);
                          if (ea != eb) return ea;
                          return _wcsicmp(a.c_str(), b.c_str()) < 0;
                      });
            for (const auto& lp : lnkPaths) {
                if (pinnedCount >= 11) break;
                std::wstring target = ResolveShortcutTargetExe(lp);
                // Drop stale/dead shortcuts whose target executable no longer exists.
                if (!IsShortcutTargetValid(target)) {
                    continue;
                }
                DockItem it;
                it.kind = ItemKind::PinnedApp;
                it.launchPath = lp;
                const wchar_t* fn = PathFindFileNameW(lp.c_str());
                it.name = fn ? StripExtension(fn) : L"App";
                if (!target.empty()) {
                    const wchar_t* tn = PathFindFileNameW(target.c_str());
                    it.matchKey = tn ? ToLowerCopy(tn) : ToLowerCopy(it.name);
                } else {
                    it.matchKey = ToLowerCopy(it.name);
                }
                ExtractShellIconPixels(lp, &it.iconPixels, &it.iconW,
                                       &it.iconH);
                fresh.push_back(std::move(it));
                pinnedCount++;
            }

            // Guarantee File Explorer icon even if User Pinned is empty.
            if (pinnedCount == 0) {
                WCHAR winDir[MAX_PATH] = {};
                GetWindowsDirectoryW(winDir, ARRAYSIZE(winDir));
                std::wstring expPath = std::wstring(winDir) + L"\\explorer.exe";
                DockItem it;
                it.kind = ItemKind::PinnedApp;
                it.name = L"File Explorer";
                it.launchPath = expPath;
                it.matchKey = L"explorer.exe";
                ExtractShellIconPixels(expPath, &it.iconPixels, &it.iconW,
                                       &it.iconH);
                fresh.push_back(std::move(it));
            }
        }

        if (state.showTrash) {
            DockItem sep2;
            sep2.kind = ItemKind::Separator;
            fresh.push_back(std::move(sep2));
            DockItem trash;
            trash.kind = ItemKind::RecycleBin;
            trash.name = L"Recycle Bin";
            trash.launchPath = L"shell:RecycleBinFolder";
            ExtractShellIconPixels(L"shell:RecycleBinFolder", &trash.iconPixels,
                                   &trash.iconW, &trash.iconH);
            fresh.push_back(std::move(trash));
        }

        m_items = std::move(fresh);
        m_itemsLoaded = true;
        RefreshRunningWindowsOnly(state);
        m_dirtyRender = true;
    }

    struct RunningWinInfo {
        HWND hwnd;
        std::wstring exeName;
        std::wstring exeFull;
        std::wstring title;
        bool active;
    };

    void RefreshRunningWindowsOnly(const ClearMacDockState& state) {
        if (m_items.empty()) return;
        for (auto& it : m_items) {
            it.windows.clear();
            it.isActive = false;
        }
        // Drop previously appended unpinned running apps (rebuild cleanly).
        m_items.erase(std::remove_if(m_items.begin(), m_items.end(),
                                     [](const DockItem& it) {
                                         return it.kind == ItemKind::RunningApp;
                                     }),
                      m_items.end());

        std::vector<RunningWinInfo> wins;
        HWND fg = GetForegroundWindow();
        EnumWindows(
            [](HWND hwnd, LPARAM lp) -> BOOL {
                if (!IsRealTaskbarWindow(hwnd)) return TRUE;
                int tlen = GetWindowTextLengthW(hwnd);
                if (tlen <= 0) return TRUE;
                std::wstring title(static_cast<size_t>(tlen), L'\0');
                GetWindowTextW(hwnd, title.data(), tlen + 1);
                DWORD pid = 0;
                GetWindowThreadProcessId(hwnd, &pid);
                std::wstring full, base;
                if (pid != 0) {
                    HANDLE hProc = OpenProcess(
                        PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                    if (hProc) {
                        WCHAR path[MAX_PATH] = {};
                        DWORD sz = ARRAYSIZE(path);
                        if (QueryFullProcessImageNameW(hProc, 0, path, &sz)) {
                            full = path;
                            const wchar_t* fn = PathFindFileNameW(path);
                            if (fn) base = ToLowerCopy(fn);
                        }
                        CloseHandle(hProc);
                    }
                }
                if (base.empty() || IsExcludedExe(base)) return TRUE;
                auto* out = reinterpret_cast<std::vector<RunningWinInfo>*>(lp);
                out->push_back({hwnd, std::move(base), std::move(full),
                                std::move(title), false});
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&wins));

        for (auto& wi : wins) {
            if (wi.hwnd == fg) wi.active = true;
            bool matched = false;
            for (auto& it : m_items) {
                if (it.kind != ItemKind::PinnedApp) continue;
                bool hit = (!wi.exeName.empty() && !it.matchKey.empty() &&
                            it.matchKey == wi.exeName);
                if (!hit && !it.name.empty() &&
                    StripExtension(wi.exeName) == ToLowerCopy(it.name)) {
                    hit = true;
                }
                if (hit) {
                    it.windows.push_back(wi.hwnd);
                    if (wi.active) it.isActive = true;
                    matched = true;
                    break;
                }
            }
            if (!matched && !wi.exeFull.empty() &&
                m_items.size() < (state.showTrash ? 18u : 16u)) {
                if (IsExcludedExe(wi.exeName)) {
                    continue;
                }
                // Insert unpinned running app just before trailing separator/trash.
                size_t insertPos = m_items.size();
                if (state.showTrash && insertPos >= 2) {
                    insertPos -= 2;
                }
                bool grouped = false;
                for (auto& it : m_items) {
                    if (it.kind == ItemKind::RunningApp &&
                        it.matchKey == wi.exeName) {
                        it.windows.push_back(wi.hwnd);
                        if (wi.active) it.isActive = true;
                        grouped = true;
                        break;
                    }
                }
                if (!grouped) {
                    DockItem ri;
                    ri.kind = ItemKind::RunningApp;
                    ri.matchKey = wi.exeName;
                    ri.launchPath = wi.exeFull;
                    ri.name = StripExtension(wi.exeName);
                    if (!ri.name.empty()) {
                        ri.name[0] = static_cast<wchar_t>(towupper(ri.name[0]));
                    }
                    ri.windows.push_back(wi.hwnd);
                    ri.isActive = wi.active;
                    ExtractShellIconPixels(wi.exeFull, &ri.iconPixels,
                                           &ri.iconW, &ri.iconH);
                    m_items.insert(m_items.begin() +
                                       static_cast<ptrdiff_t>(insertPos),
                                   std::move(ri));
                }
            }
        }
        m_dirtyRender = true;
    }

    bool EnsureWindows(HWND listView) {
        if (m_dockHwnd && IsWindow(m_dockHwnd)) {
            return true;
        }
        HINSTANCE hi = GetModInstance();
        if (!m_classesRegistered) {
            WNDCLASSEXW wc = {};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = DockWndProc;
            wc.hInstance = hi;
            wc.hCursor = LoadCursorW(nullptr, IDC_HAND);
            wc.lpszClassName = kDockWndClass;
            if (!RegisterClassExW(&wc) &&
                GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
                return false;
            }
            WNDCLASSEXW pwc = {};
            pwc.cbSize = sizeof(pwc);
            pwc.lpfnWndProc = PreviewWndProc;
            pwc.hInstance = hi;
            pwc.hCursor = LoadCursorW(nullptr, IDC_HAND);
            pwc.lpszClassName = kPreviewWndClass;
            if (!RegisterClassExW(&pwc) &&
                GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
                return false;
            }
            WNDCLASSEXW twc = {};
            twc.cbSize = sizeof(twc);
            twc.lpfnWndProc = TrayWndProc;
            twc.hInstance = hi;
            twc.hCursor = LoadCursorW(nullptr, IDC_HAND);
            twc.lpszClassName = kTrayWndClass;
            if (!RegisterClassExW(&twc) &&
                GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
                return false;
            }
            m_classesRegistered = true;
        }
        m_dockHwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            kDockWndClass, L"", WS_POPUP, 0, 0, 100, 60, nullptr, nullptr, hi,
            this);
        if (!m_dockHwnd) {
            Wh_Log(L"ClearMacDock: CreateWindowExW failed (err=%lu)",
                   GetLastError());
        }
        (void)listView;
        return m_dockHwnd != nullptr;
    }

    void ShowAllWindows() {
        if (m_dockHwnd && IsWindow(m_dockHwnd)) {
            ShowWindow(m_dockHwnd, SW_SHOWNA);
        }
        m_visibleNow = true;
    }

    void HideImmediate() {
        UnregisterAppBar();
        HideTrayPopup();
        HidePreviewImmediate();
        if (m_dockHwnd && IsWindow(m_dockHwnd)) {
            KillTimer(m_dockHwnd, kAnimTimerId);
            KillTimer(m_dockHwnd, kPreviewShowTimerId);
            KillTimer(m_dockHwnd, kPreviewHideTimerId);
            KillTimer(m_dockHwnd, kPreviewRefreshTimerId);
            ShowWindow(m_dockHwnd, SW_HIDE);
        }
        m_visibleNow = false;
        m_showProgress = 0.0f;
        m_showTarget = false;
        m_showAnimActive = false;
        m_hoveredIdx = -1;
        m_hoveredStatus = StatusZone::None;
        m_hoverAmount = 0.0f;
        m_backdropDirty = true;
    }

    // Capture the clean desktop pixels right behind the resting dock pill and
    // run a fast 2-pass blur once (cached for 60fps hover/tooltip rendering!).
    void CaptureBackdropIfNeeded(int left, int top, int cw, int ch, int dpi) {
        bool geomChanged = (left != m_backdropLeft || top != m_backdropTop ||
                            cw != m_backdropW || ch != m_backdropH);
        if (!m_backdropDirty && !geomChanged && m_backdropValid) {
            return;
        }
        if (cw <= 0 || ch <= 0) return;

        bool wasVisible = m_dockHwnd && IsWindowVisible(m_dockHwnd);
        if (wasVisible) {
            ShowWindow(m_dockHwnd, SW_HIDE);
            GdiFlush();
        }
        HDC screenDc = GetDC(nullptr);
        HDC capDc = CreateCompatibleDC(screenDc);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = cw;
        bmi.bmiHeader.biHeight = -ch;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* capBits = nullptr;
        HBITMAP capDib = CreateDIBSection(capDc, &bmi, DIB_RGB_COLORS, &capBits,
                                          nullptr, 0);
        bool ok = false;
        if (capDib && capBits) {
            HGDIOBJ old = SelectObject(capDc, capDib);
            if (BitBlt(capDc, 0, 0, cw, ch, screenDc, left, top, SRCCOPY)) {
                GdiFlush();
                m_backdropRaw.resize(static_cast<size_t>(cw) * ch);
                const uint32_t* sp = static_cast<const uint32_t*>(capBits);
                bool anyNonBlack = false;
                for (size_t i = 0; i < m_backdropRaw.size(); i++) {
                    uint32_t px = sp[i] | 0xFF000000u;
                    m_backdropRaw[i] = px;
                    if ((px & 0x00FFFFFFu) != 0) anyNonBlack = true;
                }
                if (anyNonBlack) {
                    BlurBox2Pass(m_backdropRaw.data(), m_backdropBlurred, cw,
                                 ch, std::max(10, ScaleDpi(15, dpi)));
                    ok = true;
                }
            }
            SelectObject(capDc, old);
        }
        if (capDib) DeleteObject(capDib);
        DeleteDC(capDc);
        ReleaseDC(nullptr, screenDc);

        if (wasVisible && m_visibleNow) {
            ShowWindow(m_dockHwnd, SW_SHOWNA);
        }
        m_backdropValid = ok;
        m_backdropDirty = false;
        m_backdropLeft = left;
        m_backdropTop = top;
        m_backdropW = cw;
        m_backdropH = ch;
    }

    void RenderAndPosition(HWND listView,
                           DesktopGroupManager& manager,
                           bool animateOnly) {
        (void)animateOnly;
        if (!m_dockHwnd || !IsWindow(m_dockHwnd)) return;
        int dpi = GetWindowDpiSafe(listView ? listView : m_dockHwnd);
        HMONITOR mon =
            MonitorFromWindow(listView ? listView : m_dockHwnd,
                              MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        RECT monRc = {0, 0, GetSystemMetrics(SM_CXSCREEN),
                      GetSystemMetrics(SM_CYSCREEN)};
        RECT workRc = monRc;
        if (GetMonitorInfoW(mon, &mi)) {
            monRc = mi.rcMonitor;
            workRc = mi.rcWork;
        }

        int cw = 0, ch = 0, targetLeft = 0, restWinTop = 0, winTop = 0;
        if (m_fullWidthActive) {
            int screenW = monRc.right - monRc.left;
            // Match the exact native bottom reservation (when present) so maximized
            // windows sit flush on top of our bar with zero wallpaper gap!
            int reservedH = monRc.bottom - workRc.bottom;
            int fitBarH = (!m_appBarRegistered && reservedH >= 28 &&
                           reservedH <= 96)
                              ? reservedH
                              : 0;
            m_lastLayout = ComputeFullWidthLayout(m_items, manager.m_dock, dpi,
                                                  screenW, m_status.hasBattery,
                                                  fitBarH);
            cw = m_lastLayout.canvasW;
            ch = m_lastLayout.canvasH;
            if (cw <= 0 || ch <= 0) return;
            int barH =
                m_lastLayout.dockPill.bottom - m_lastLayout.dockPill.top;
            targetLeft = monRc.left;
            restWinTop = monRc.bottom - ch;
            winTop = restWinTop;
            UpdateAppBarReservation(monRc, workRc, barH,
                                    m_visibleNow && m_showTarget);
        } else {
            m_lastLayout = ComputeLayout(m_items, manager.m_dock, dpi,
                                         m_status.hasBattery);
            cw = m_lastLayout.canvasW;
            ch = m_lastLayout.canvasH;
            if (cw <= 0 || ch <= 0) return;

            int pillSpanX =
                (manager.m_dock.showClock &&
                 m_lastLayout.clockPill.right > m_lastLayout.clockPill.left)
                    ? (m_lastLayout.clockPill.right -
                       m_lastLayout.dockPill.left)
                    : (m_lastLayout.dockPill.right -
                       m_lastLayout.dockPill.left);
            targetLeft =
                monRc.left + (monRc.right - monRc.left - pillSpanX) / 2 -
                m_lastLayout.shadowPadX;
            int pillH =
                m_lastLayout.dockPill.bottom - m_lastLayout.dockPill.top;
            int targetPillTop =
                monRc.bottom - manager.m_dock.LiftPx(dpi) - pillH;
            restWinTop = targetPillTop - m_lastLayout.shadowPadTop;

            // Capture real desktop backdrop ONLY when resting on desktop.
            if (m_showTarget && !m_backdropValid) {
                CaptureBackdropIfNeeded(targetLeft, restWinTop, cw, ch, dpi);
            } else if (m_showTarget && m_backdropDirty &&
                       GetTickCount64() - m_showArmedAtMs >= 90) {
                CaptureBackdropIfNeeded(targetLeft, restWinTop, cw, ch, dpi);
            }

            // Subtle lift glide while fading in (keeps real blurred stripe locked!).
            int slideOffset = static_cast<int>(
                llround((1.0f - m_showProgress) *
                        static_cast<float>(ScaleDpi(10, dpi))));
            winTop = restWinTop + slideOffset;
        }

        // Render pure premultiplied layered bitmap (ZERO DWM blur HWND = ZERO square corners!).
        HDC screenDc = GetDC(nullptr);
        HDC memDc = CreateCompatibleDC(screenDc);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = cw;
        bmi.bmiHeader.biHeight = -ch;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (dib && bits) {
            SYSTEMTIME st = {};
            GetLocalTime(&st);
            m_lastMinute = st.wDay * 1440 + st.wHour * 60 + st.wMinute;
            // Use the cached blurred wallpaper INSIDE the glass capsule while
            // keeping the outer shadow/headroom area completely transparent!
            const uint32_t* bgPtr =
                (!m_fullWidthActive && m_backdropValid &&
                 m_backdropBlurred.size() == static_cast<size_t>(cw) * ch)
                    ? m_backdropBlurred.data()
                    : nullptr;
            bool suppressTip =
                (m_hoveredIdx >= 0 &&
                 m_hoveredIdx < static_cast<int>(m_items.size()) &&
                 !m_items[m_hoveredIdx].windows.empty() &&
                 (m_previewVisible || m_previewPendingIdx == m_hoveredIdx));
            RenderDockSurface(static_cast<uint32_t*>(bits), m_lastLayout,
                              m_items, manager.m_dock, dpi, m_hoveredIdx,
                              m_hoverAmount, st, manager.m_clock.is24Hour,
                              std::clamp(m_showProgress, 0.0f, 1.0f), nullptr,
                              &m_status, m_hoveredStatus, bgPtr, suppressTip,
                              m_trayVisible);

            HGDIOBJ oldBmp = SelectObject(memDc, dib);
            POINT dstPt = {targetLeft, winTop};
            SIZE sz = {cw, ch};
            POINT srcPt = {0, 0};
            BLENDFUNCTION bf = {};
            bf.BlendOp = AC_SRC_OVER;
            bf.SourceConstantAlpha = 255;
            bf.AlphaFormat = AC_SRC_ALPHA;
            UpdateLayeredWindow(m_dockHwnd, screenDc, &dstPt, &sz, memDc,
                                &srcPt, 0, &bf, ULW_ALPHA);
            SelectObject(memDc, oldBmp);
        }
        if (dib) DeleteObject(dib);
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);

        if (m_visibleNow && !m_menuOpen) {
            bool flyoutActive = DesktopTaskbarAutoHider::IsShellFlyoutWindow(
                GetForegroundWindow());
            if (flyoutActive) {
                SetWindowPos(m_dockHwnd, nullptr, targetLeft, winTop, cw, ch,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            } else if (m_previewVisible && m_previewHwnd &&
                       IsWindow(m_previewHwnd)) {
                // Keep preview popup strictly above dock so thumbnail clicks and "×" always hit it.
                SetWindowPos(m_dockHwnd, m_previewHwnd, targetLeft, winTop, cw,
                             ch, SWP_NOACTIVATE);
            } else if (m_trayVisible && m_trayHwnd && IsWindow(m_trayHwnd)) {
                SetWindowPos(m_dockHwnd, m_trayHwnd, targetLeft, winTop, cw, ch,
                             SWP_NOACTIVATE);
            } else {
                SetWindowPos(m_dockHwnd, HWND_TOPMOST, targetLeft, winTop, cw,
                             ch, SWP_NOACTIVATE);
            }
        }
        m_dirtyRender = false;
    }

    int HitTestItem(POINT clientPt) const {
        for (size_t i = 0; i < m_lastLayout.itemRects.size() &&
                           i < m_items.size();
             i++) {
            if (m_items[i].kind == ItemKind::Separator) continue;
            RECT r = m_lastLayout.itemRects[i];
            InflateRect(&r, 4, 14);
            if (PtInRect(&r, clientPt)) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    static void SendEscapeKey() {
        INPUT inputs[2] = {};
        inputs[0].type = INPUT_KEYBOARD;
        inputs[0].ki.wVk = VK_ESCAPE;
        inputs[1].type = INPUT_KEYBOARD;
        inputs[1].ki.wVk = VK_ESCAPE;
        inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, inputs, sizeof(INPUT));
    }

    static std::wstring GetWindowExeLower(HWND hwnd) {
        if (!hwnd || !IsWindow(hwnd)) return {};
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == 0) return {};
        HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!hProc) return {};
        std::wstring res;
        WCHAR path[MAX_PATH] = {};
        DWORD sz = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(hProc, 0, path, &sz)) {
            const wchar_t* fn = PathFindFileNameW(path);
            if (fn) res = ToLowerCopy(fn);
        }
        CloseHandle(hProc);
        return res;
    }

    static HWND FindOpenRecycleBinWindow() {
        HWND found = nullptr;
        EnumWindows(
            [](HWND hwnd, LPARAM lp) -> BOOL {
                if (!IsWindowVisible(hwnd)) return TRUE;
                WCHAR cls[64] = {};
                if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return TRUE;
                if (_wcsicmp(cls, L"CabinetWClass") != 0 &&
                    _wcsicmp(cls, L"ExploreWClass") != 0) {
                    return TRUE;
                }
                WCHAR title[128] = {};
                if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) <= 0) {
                    return TRUE;
                }
                std::wstring low = ToLowerCopy(title);
                if (low == L"recycle bin" ||
                    low.find(L"recycle bin") != std::wstring::npos ||
                    low.find(L"سلة المحذوفات") != std::wstring::npos) {
                    *reinterpret_cast<HWND*>(lp) = hwnd;
                    return FALSE;
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&found));
        return found;
    }

public:
    enum class FlyoutKind {
        None = 0,
        Start,
        Search,
        QuickSettings,
        Notifications,
    };

    enum class AppClickAction {
        Launch = 0,
        RestoreActivate = 1,
        Minimize = 2,
    };

    static AppClickAction ResolveAppClickAction(bool hasWindow,
                                                bool isForeground,
                                                bool isMinimized) {
        if (!hasWindow) return AppClickAction::Launch;
        if (isForeground && !isMinimized) return AppClickAction::Minimize;
        return AppClickAction::RestoreActivate;
    }

    static bool IsFlyoutExeActive(FlyoutKind kind,
                                  const std::wstring& fgExeLower,
                                  FlyoutKind lastOpenedKind) {
        if (fgExeLower.empty()) return false;
        switch (kind) {
            case FlyoutKind::Start:
                return fgExeLower == L"startmenuexperiencehost.exe";
            case FlyoutKind::Search:
                return fgExeLower == L"searchhost.exe" ||
                       fgExeLower == L"searchapp.exe";
            case FlyoutKind::QuickSettings:
                return fgExeLower == L"shellexperiencehost.exe" &&
                       lastOpenedKind == FlyoutKind::QuickSettings;
            case FlyoutKind::Notifications:
                return fgExeLower == L"shellexperiencehost.exe" &&
                       lastOpenedKind == FlyoutKind::Notifications;
            default:
                return false;
        }
    }

private:
    void ToggleShellFlyout(FlyoutKind kind, WORD winVk) {
        std::wstring fgExe = !m_fgExeAtDown.empty()
                                 ? m_fgExeAtDown
                                 : GetWindowExeLower(GetForegroundWindow());
        bool wasSameOpen = IsFlyoutExeActive(kind, fgExe, m_lastFlyoutKind);
        if (wasSameOpen) {
            // If light-dismiss didn't already close it, send Esc to dismiss cleanly.
            std::wstring curExe = GetWindowExeLower(GetForegroundWindow());
            if (curExe == fgExe) {
                SendEscapeKey();
            }
            m_lastFlyoutKind = FlyoutKind::None;
            return;
        }
        m_lastFlyoutKind = kind;
        SendWinChord(winVk);
    }

    void OnLeftClick(int idx) {
        if (idx < 0 || idx >= static_cast<int>(m_items.size())) return;
        DockItem& it = m_items[idx];
        it.bounceY = 10.0f;
        m_bounceActive = true;
        if (m_dockHwnd) {
            SetTimer(m_dockHwnd, kAnimTimerId, 16, nullptr);
        }
        HWND fgNow = (m_fgAtDown && IsWindow(m_fgAtDown))
                         ? m_fgAtDown
                         : GetForegroundWindow();
        if (it.kind == ItemKind::Start) {
            ToggleShellFlyout(FlyoutKind::Start, 0);
        } else if (it.kind == ItemKind::Search) {
            ToggleShellFlyout(FlyoutKind::Search, 'S');
        } else if (it.kind == ItemKind::RecycleBin) {
            HWND binWin = FindOpenRecycleBinWindow();
            AppClickAction act = ResolveAppClickAction(
                binWin != nullptr, binWin == fgNow,
                binWin ? (IsIconic(binWin) != FALSE) : false);
            if (act == AppClickAction::Minimize) {
                ShowWindow(binWin, SW_MINIMIZE);
            } else if (act == AppClickAction::RestoreActivate) {
                if (IsIconic(binWin)) ShowWindow(binWin, SW_RESTORE);
                SetForegroundWindow(binWin);
            } else {
                ShellExecuteW(nullptr, L"open", L"shell:RecycleBinFolder",
                              nullptr, nullptr, SW_SHOWNORMAL);
            }
        } else {
            // Smart taskbar toggle:
            // - Already active & visible -> minimize!
            // - Open in background / minimized -> restore & activate!
            // - Not open -> launch!
            HWND activeMatch = nullptr;
            HWND firstValid = nullptr;
            HWND firstVisible = nullptr;
            for (HWND hw : it.windows) {
                if (!hw || !IsWindow(hw)) continue;
                if (!firstValid) firstValid = hw;
                if (!IsIconic(hw) && !firstVisible) firstVisible = hw;
                if (hw == fgNow && !IsIconic(hw)) {
                    activeMatch = hw;
                    break;
                }
            }
            HWND target =
                activeMatch ? activeMatch : (firstVisible ? firstVisible : firstValid);
            AppClickAction act = ResolveAppClickAction(
                target != nullptr, target != nullptr && target == activeMatch,
                target ? (IsIconic(target) != FALSE) : false);
            if (act == AppClickAction::Minimize) {
                ShowWindow(target, SW_MINIMIZE);
            } else if (act == AppClickAction::RestoreActivate) {
                if (IsIconic(target)) ShowWindow(target, SW_RESTORE);
                SetForegroundWindow(target);
            } else if (!it.launchPath.empty()) {
                ShellExecuteW(nullptr, L"open", it.launchPath.c_str(), nullptr,
                              nullptr, SW_SHOWNORMAL);
            }
        }
    }

    // ---- Background Tray Overflow Popup Controller ----

    static void CaptureHIconPixels(HICON hIcon,
                                   std::vector<uint32_t>* outPx,
                                   int* outW,
                                   int* outH) {
        if (!hIcon || !outPx || !outW || !outH) return;
        const int sz = 48;
        HDC mdc = CreateCompatibleDC(nullptr);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = sz;
        bmi.bmiHeader.biHeight = -sz;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(mdc, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (dib && bits) {
            memset(bits, 0, static_cast<size_t>(sz) * sz * 4);
            HGDIOBJ ob = SelectObject(mdc, dib);
            DrawIconEx(mdc, 0, 0, hIcon, sz, sz, 0, nullptr, DI_NORMAL);
            GdiFlush();
            SelectObject(mdc, ob);
            outPx->assign(static_cast<const uint32_t*>(bits),
                          static_cast<const uint32_t*>(bits) +
                              static_cast<size_t>(sz) * sz);
            bool anyA = false;
            for (uint32_t p : *outPx) {
                if ((p >> 24) != 0) {
                    anyA = true;
                    break;
                }
            }
            if (!anyA) {
                for (uint32_t& p : *outPx) {
                    if ((p & 0x00FFFFFFu) != 0) p |= 0xFF000000u;
                }
            }
            *outW = sz;
            *outH = sz;
        }
        if (dib) DeleteObject(dib);
        DeleteDC(mdc);
    }

    static std::unordered_set<std::wstring> SnapshotRunningExeNames() {
        std::unordered_set<std::wstring> names;
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) return names;
        PROCESSENTRY32W pe = {};
        pe.dwSize = sizeof(pe);
        if (Process32FirstW(snap, &pe)) {
            do {
                if (pe.szExeFile[0]) {
                    names.insert(ToLowerCopy(pe.szExeFile));
                }
            } while (Process32NextW(snap, &pe));
        }
        CloseHandle(snap);
        return names;
    }

    void EnumerateBackgroundTrayApps(std::vector<TrayEntry>& out) {
        out.clear();
        std::unordered_set<std::wstring> seenExes;
        DWORD myPid = GetCurrentProcessId();

        // Source 1: Classic same-process Win32 tray toolbars (if populated by this Windows build).
        auto scanToolbar = [&](HWND hTb) {
            if (!hTb || !IsWindow(hTb)) return;
            DWORD tbPid = 0;
            GetWindowThreadProcessId(hTb, &tbPid);
            if (tbPid != myPid) return;  // Same-process only = 100% crash-safe.
            int count = static_cast<int>(SendMessageW(hTb, TB_BUTTONCOUNT, 0, 0));
            for (int i = 0; i < count && out.size() < 20; i++) {
                TBBUTTON tb = {};
                if (!SendMessageW(hTb, TB_GETBUTTON, i,
                                  reinterpret_cast<LPARAM>(&tb))) {
                    continue;
                }
                if ((tb.fsState & TBSTATE_HIDDEN) || tb.dwData == 0) continue;
                struct TrayData {
                    HWND hwnd;
                    UINT uID;
                    UINT uCallbackMessage;
                    DWORD reserved[2];
                    HICON hIcon;
                };
                const auto* td = reinterpret_cast<const TrayData*>(tb.dwData);
                if (!td || !td->hwnd || !IsWindow(td->hwnd)) continue;
                WCHAR tip[128] = {};
                SendMessageW(hTb, TB_GETBUTTONTEXTW, tb.idCommand,
                             reinterpret_cast<LPARAM>(tip));
                DWORD pid = 0;
                GetWindowThreadProcessId(td->hwnd, &pid);
                std::wstring fullPath, exeLow;
                if (pid != 0) {
                    HANDLE hProc = OpenProcess(
                        PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                    if (hProc) {
                        WCHAR pBuf[MAX_PATH] = {};
                        DWORD psz = ARRAYSIZE(pBuf);
                        if (QueryFullProcessImageNameW(hProc, 0, pBuf, &psz)) {
                            fullPath = pBuf;
                            const wchar_t* fn = PathFindFileNameW(pBuf);
                            if (fn) exeLow = ToLowerCopy(fn);
                        }
                        CloseHandle(hProc);
                    }
                }
                if (!exeLow.empty() && !seenExes.insert(exeLow).second) {
                    continue;
                }
                TrayEntry te;
                te.isRealWin32Tray = true;
                te.cbHwnd = td->hwnd;
                te.cbUid = td->uID;
                te.cbMsg = td->uCallbackMessage;
                te.exePath = fullPath;
                te.exeLower = exeLow;
                if (tip[0]) {
                    te.name = tip;
                } else if (!exeLow.empty()) {
                    te.name = StripExtension(exeLow);
                    if (!te.name.empty()) {
                        te.name[0] = static_cast<wchar_t>(towupper(te.name[0]));
                    }
                } else {
                    te.name = L"Background app";
                }
                if (td->hIcon) {
                    CaptureHIconPixels(td->hIcon, &te.iconPixels, &te.iconW,
                                       &te.iconH);
                }
                if (te.iconPixels.empty() && !fullPath.empty()) {
                    ExtractShellIconPixels(fullPath, &te.iconPixels, &te.iconW,
                                           &te.iconH);
                }
                out.push_back(std::move(te));
            }
        };

        HWND hOverflow = FindWindowW(L"NotifyIconOverflowWindow", nullptr);
        if (hOverflow) {
            scanToolbar(FindWindowExW(hOverflow, nullptr, L"ToolbarWindow32",
                                      nullptr));
        }

        // Source 2: Windows 11 NotifyIconSettings cross-referenced against LIVE running processes.
        auto runningExes = SnapshotRunningExeNames();
        HKEY hRoot = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER,
                          L"Control Panel\\NotifyIconSettings", 0,
                          KEY_READ, &hRoot) == ERROR_SUCCESS) {
            WCHAR subName[128] = {};
            DWORD idx = 0;
            while (out.size() < 20) {
                DWORD subLen = ARRAYSIZE(subName);
                if (RegEnumKeyExW(hRoot, idx++, subName, &subLen, nullptr,
                                  nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
                    break;
                }
                HKEY hItem = nullptr;
                if (RegOpenKeyExW(hRoot, subName, 0, KEY_READ, &hItem) !=
                    ERROR_SUCCESS) {
                    continue;
                }
                WCHAR exeRaw[MAX_PATH * 2] = {};
                DWORD exeBytes = sizeof(exeRaw);
                LONG qExe = RegQueryValueExW(
                    hItem, L"ExecutablePath", nullptr, nullptr,
                    reinterpret_cast<LPBYTE>(exeRaw), &exeBytes);
                WCHAR tipBuf[128] = {};
                DWORD tipBytes = sizeof(tipBuf);
                RegQueryValueExW(hItem, L"InitialTooltip", nullptr, nullptr,
                                 reinterpret_cast<LPBYTE>(tipBuf), &tipBytes);
                DWORD isPromoted = 0;
                DWORD promBytes = sizeof(isPromoted);
                RegQueryValueExW(hItem, L"IsPromoted", nullptr, nullptr,
                                 reinterpret_cast<LPBYTE>(&isPromoted),
                                 &promBytes);
                RegCloseKey(hItem);

                if (qExe != ERROR_SUCCESS || !exeRaw[0]) continue;
                std::wstring resolved = ExpandKnownFolderPrefix(exeRaw);
                const wchar_t* fn = PathFindFileNameW(resolved.c_str());
                if (!fn || !fn[0]) continue;
                std::wstring exeLow = ToLowerCopy(fn);
                // Only show LIVE running background executables (no stale history!).
                if (exeLow == L"explorer.exe" || exeLow == L"svchost.exe" ||
                    IsExcludedExe(exeLow) || !runningExes.count(exeLow)) {
                    continue;
                }
                if (isPromoted != 0 && !out.empty()) continue;
                if (!seenExes.insert(exeLow).second) continue;
                if (!IsShortcutTargetValid(resolved)) continue;

                TrayEntry te;
                te.exePath = resolved;
                te.exeLower = exeLow;
                te.name = tipBuf[0] ? std::wstring(tipBuf)
                                    : StripExtension(fn);
                if (!te.name.empty() && te.name.size() > 42) {
                    te.name.resize(42);
                }
                ExtractShellIconPixels(resolved, &te.iconPixels, &te.iconW,
                                       &te.iconH);
                out.push_back(std::move(te));
            }
            RegCloseKey(hRoot);
        }
    }

    void HideTrayPopup() {
        if (m_trayHwnd && IsWindow(m_trayHwnd)) {
            ShowWindow(m_trayHwnd, SW_HIDE);
        }
        bool changed = m_trayVisible;
        m_trayVisible = false;
        m_trayHoverIdx = -1;
        m_trayHoverNativeBtn = false;
        if (changed && m_manager && m_dockHwnd && IsWindow(m_dockHwnd)) {
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, true);
        }
    }

    void ToggleTrayPopup() {
        if (m_trayVisible) {
            HideTrayPopup();
            return;
        }
        if (!m_manager || !m_dockHwnd || !IsWindow(m_dockHwnd)) return;
        HidePreviewImmediate();
        EnumerateBackgroundTrayApps(m_trayEntries);
        m_trayHoverIdx = -1;
        m_trayHoverNativeBtn = false;

        if (!m_trayHwnd || !IsWindow(m_trayHwnd)) {
            m_trayHwnd = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kTrayWndClass, L"", WS_POPUP,
                0, 0, 240, 140, nullptr, nullptr, GetModInstance(), this);
            if (!m_trayHwnd) return;
        }
        auto& dwm = GetDwmApi();
        if (dwm.setAttr) {
            DWORD corner = 2;  // DWMWCP_ROUND
            dwm.setAttr(m_trayHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner,
                        sizeof(corner));
            BOOL dark = (m_manager->m_dock.theme != 0) ? TRUE : FALSE;
            dwm.setAttr(m_trayHwnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/,
                        &dark, sizeof(dark));
            DWORD backdrop = 3;  // DWMSBT_TRANSIENTWINDOW
            dwm.setAttr(m_trayHwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop,
                        sizeof(backdrop));
        }

        int dpi = GetWindowDpiSafe(m_dockHwnd);
        RECT dockWinRc = {};
        GetWindowRect(m_dockHwnd, &dockWinRc);
        RECT chevScr = m_lastLayout.chevronRect;
        OffsetRect(&chevScr, dockWinRc.left, dockWinRc.top);
        int dockPillTopScr = dockWinRc.top + m_lastLayout.dockPill.top;

        HMONITOR mon = MonitorFromWindow(m_dockHwnd, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        RECT monRc = {0, 0, GetSystemMetrics(SM_CXSCREEN),
                      GetSystemMetrics(SM_CYSCREEN)};
        if (GetMonitorInfoW(mon, &mi)) monRc = mi.rcMonitor;

        m_trayLayout = ComputeTrayPopupLayout(
            static_cast<int>(m_trayEntries.size()), chevScr, dockPillTopScr,
            monRc, dpi);
        SetWindowPos(m_trayHwnd, HWND_TOPMOST, m_trayLayout.winLeft,
                     m_trayLayout.winTop, m_trayLayout.winW,
                     m_trayLayout.winH, SWP_SHOWWINDOW);
        SetForegroundWindow(m_trayHwnd);
        m_trayVisible = true;
        InvalidateRect(m_trayHwnd, nullptr, FALSE);
        m_dirtyRender = true;
        RenderAndPosition(m_listView, *m_manager, true);
    }

    void PaintTrayWindow(HDC hdc) {
        if (!m_manager || m_trayLayout.winW <= 0 || m_trayLayout.winH <= 0) {
            return;
        }
        int w = m_trayLayout.winW;
        int h = m_trayLayout.winH;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return;
        }
        int dpi = GetWindowDpiSafe(m_trayHwnd);
        PaintTrayPopupSurface(static_cast<uint32_t*>(bits), m_trayLayout,
                              m_trayEntries, m_manager->m_dock, m_trayHoverIdx,
                              m_trayHoverNativeBtn, dpi);
        HDC mem = CreateCompatibleDC(hdc);
        HGDIOBJ old = SelectObject(mem, dib);
        BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteDC(mem);
        DeleteObject(dib);
    }

    void ActivateTrayEntry(size_t idx, bool rightClick, POINT screenPt) {
        if (idx >= m_trayEntries.size()) return;
        TrayEntry te = m_trayEntries[idx];
        HideTrayPopup();
        if (te.isRealWin32Tray && te.cbHwnd && IsWindow(te.cbHwnd) &&
            te.cbMsg != 0) {
            DWORD allowPid = 0;
            GetWindowThreadProcessId(te.cbHwnd, &allowPid);
            if (allowPid) AllowSetForegroundWindow(allowPid);
            if (rightClick) {
                PostMessageW(te.cbHwnd, te.cbMsg, te.cbUid, WM_RBUTTONUP);
                PostMessageW(te.cbHwnd, te.cbMsg, te.cbUid, WM_CONTEXTMENU);
            } else {
                PostMessageW(te.cbHwnd, te.cbMsg, te.cbUid, WM_LBUTTONUP);
                PostMessageW(te.cbHwnd, te.cbMsg, te.cbUid, WM_LBUTTONDBLCLK);
            }
            return;
        }
        if (!rightClick) {
            if (!te.exePath.empty()) {
                ShellExecuteW(nullptr, L"open", te.exePath.c_str(), nullptr,
                              nullptr, SW_SHOWNORMAL);
            }
            return;
        }
        // Clean native action menu for Windows 11 NotifyIconSettings entries.
        HMENU m = CreatePopupMenu();
        if (!m) return;
        std::wstring openLbl = L"Open " + te.name;
        AppendMenuW(m, MF_STRING, 1, openLbl.c_str());
        AppendMenuW(m, MF_STRING | (te.exePath.empty() ? MF_GRAYED : 0), 2,
                    L"Open file location");
        AppendMenuW(m, MF_STRING | (te.exePath.empty() ? MF_GRAYED : 0), 3,
                    L"Properties");
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING, 4, L"Task Manager");
        AppendMenuW(m, MF_STRING, 5, L"Reveal native tray (3s)");
        SetWindowPos(m_dockHwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetForegroundWindow(m_dockHwnd);
        UINT cmd = TrackPopupMenuEx(m, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    screenPt.x, screenPt.y, m_dockHwnd,
                                    nullptr);
        PostMessageW(m_dockHwnd, WM_NULL, 0, 0);
        if (IsWindow(m_dockHwnd) && m_visibleNow) {
            SetWindowPos(m_dockHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        DestroyMenu(m);
        if (cmd == 1 && !te.exePath.empty()) {
            ShellExecuteW(nullptr, L"open", te.exePath.c_str(), nullptr,
                          nullptr, SW_SHOWNORMAL);
        } else if (cmd == 2 && !te.exePath.empty()) {
            std::wstring arg = L"/select,\"" + te.exePath + L"\"";
            ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(),
                          nullptr, SW_SHOWNORMAL);
        } else if (cmd == 3 && !te.exePath.empty()) {
            SHELLEXECUTEINFOW sei = {};
            sei.cbSize = sizeof(sei);
            sei.fMask = SEE_MASK_INVOKEIDLIST;
            sei.hwnd = m_dockHwnd;
            sei.lpVerb = L"properties";
            sei.lpFile = te.exePath.c_str();
            sei.nShow = SW_SHOW;
            ShellExecuteExW(&sei);
        } else if (cmd == 4) {
            ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr,
                          SW_SHOWNORMAL);
        } else if (cmd == 5) {
            m_revealNativeUntilMs = GetTickCount64() + 3500;
            HideImmediate();
        }
    }

    static LRESULT CALLBACK TrayWndProc(HWND hwnd,
                                        UINT msg,
                                        WPARAM wParam,
                                        LPARAM lParam) {
        DesktopClearMacDock* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<DesktopClearMacDock*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
            return DefWindowProcW(hwnd, msg, wParam, lParam);
        }
        self = reinterpret_cast<DesktopClearMacDock*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (!self) return DefWindowProcW(hwnd, msg, wParam, lParam);

        switch (msg) {
            case WM_PAINT: {
                PAINTSTRUCT ps = {};
                HDC hdc = BeginPaint(hwnd, &ps);
                self->PaintTrayWindow(hdc);
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_ERASEBKGND:
                return 1;
            case WM_ACTIVATE:
                if (LOWORD(wParam) == WA_INACTIVE && self->m_trayVisible) {
                    self->HideTrayPopup();
                }
                return 0;
            case WM_KEYDOWN:
                if (wParam == VK_ESCAPE) {
                    self->HideTrayPopup();
                    return 0;
                }
                break;
            case WM_MOUSEMOVE: {
                if (!self->m_trayTrackingLeave) {
                    TRACKMOUSEEVENT tme = {};
                    tme.cbSize = sizeof(tme);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    TrackMouseEvent(&tme);
                    self->m_trayTrackingLeave = true;
                }
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hi = -1;
                for (size_t i = 0; i < self->m_trayLayout.cellRects.size() &&
                                   i < self->m_trayEntries.size();
                     i++) {
                    if (PtInRect(&self->m_trayLayout.cellRects[i], pt)) {
                        hi = static_cast<int>(i);
                        break;
                    }
                }
                bool hn = PtInRect(&self->m_trayLayout.nativeBtnRect, pt) != FALSE;
                if (hi != self->m_trayHoverIdx ||
                    hn != self->m_trayHoverNativeBtn) {
                    self->m_trayHoverIdx = hi;
                    self->m_trayHoverNativeBtn = hn;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;
            }
            case WM_MOUSELEAVE:
                self->m_trayTrackingLeave = false;
                if (self->m_trayHoverIdx != -1 || self->m_trayHoverNativeBtn) {
                    self->m_trayHoverIdx = -1;
                    self->m_trayHoverNativeBtn = false;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;
            case WM_LBUTTONUP: {
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (PtInRect(&self->m_trayLayout.nativeBtnRect, pt)) {
                    self->m_revealNativeUntilMs = GetTickCount64() + 3500;
                    self->HideImmediate();
                    return 0;
                }
                POINT scr = pt;
                ClientToScreen(hwnd, &scr);
                for (size_t i = 0; i < self->m_trayLayout.cellRects.size() &&
                                   i < self->m_trayEntries.size();
                     i++) {
                    if (PtInRect(&self->m_trayLayout.cellRects[i], pt)) {
                        self->ActivateTrayEntry(i, false, scr);
                        break;
                    }
                }
                return 0;
            }
            case WM_RBUTTONUP: {
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                POINT scr = pt;
                ClientToScreen(hwnd, &scr);
                for (size_t i = 0; i < self->m_trayLayout.cellRects.size() &&
                                   i < self->m_trayEntries.size();
                     i++) {
                    if (PtInRect(&self->m_trayLayout.cellRects[i], pt)) {
                        self->ActivateTrayEntry(i, true, scr);
                        break;
                    }
                }
                return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    // ---- Live DWM Window Preview Popup ----

    struct DwmApiProcs {
        using RegisterFn = HRESULT(WINAPI*)(HWND, HWND, PHTHUMBNAIL);
        using UnregisterFn = HRESULT(WINAPI*)(HTHUMBNAIL);
        using UpdateFn = HRESULT(WINAPI*)(HTHUMBNAIL,
                                          const DWM_THUMBNAIL_PROPERTIES*);
        using QuerySizeFn = HRESULT(WINAPI*)(HTHUMBNAIL, PSIZE);
        using SetAttrFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
        RegisterFn reg = nullptr;
        UnregisterFn unreg = nullptr;
        UpdateFn update = nullptr;
        QuerySizeFn querySize = nullptr;
        SetAttrFn setAttr = nullptr;
        bool loaded = false;
    };

    static DwmApiProcs& GetDwmApi() {
        static DwmApiProcs s;
        if (!s.loaded) {
            s.loaded = true;
            HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
            if (dwm) {
                s.reg = reinterpret_cast<DwmApiProcs::RegisterFn>(
                    GetProcAddress(dwm, "DwmRegisterThumbnail"));
                s.unreg = reinterpret_cast<DwmApiProcs::UnregisterFn>(
                    GetProcAddress(dwm, "DwmUnregisterThumbnail"));
                s.update = reinterpret_cast<DwmApiProcs::UpdateFn>(
                    GetProcAddress(dwm, "DwmUpdateThumbnailProperties"));
                s.querySize = reinterpret_cast<DwmApiProcs::QuerySizeFn>(
                    GetProcAddress(dwm, "DwmQueryThumbnailSourceSize"));
                s.setAttr = reinterpret_cast<DwmApiProcs::SetAttrFn>(
                    GetProcAddress(dwm, "DwmSetWindowAttribute"));
            }
        }
        return s;
    }

    void ClearPreviewThumbs() {
        auto& dwm = GetDwmApi();
        if (dwm.unreg) {
            for (HTHUMBNAIL ht : m_previewThumbs) {
                if (ht) dwm.unreg(ht);
            }
        }
        m_previewThumbs.clear();
        m_previewThumbOk.clear();
    }

    void HidePreviewImmediate() {
        if (m_dockHwnd && IsWindow(m_dockHwnd)) {
            KillTimer(m_dockHwnd, kPreviewShowTimerId);
            KillTimer(m_dockHwnd, kPreviewHideTimerId);
        }
        ClearPreviewThumbs();
        if (m_previewHwnd && IsWindow(m_previewHwnd)) {
            ShowWindow(m_previewHwnd, SW_HIDE);
        }
        m_previewVisible = false;
        m_previewPendingIdx = -1;
        m_previewShownKey.clear();
        m_previewHoverCard = -1;
        m_previewHoverClose = false;
        m_previewWindows.clear();
        m_previewTitles.clear();
        m_previewActiveFlags.clear();
        m_previewIconPx.clear();
        m_previewIconW = 0;
        m_previewIconH = 0;
    }

    void ShowPreviewForItem(int itemIdx) {
        if (!m_manager || !m_dockHwnd || !IsWindow(m_dockHwnd) ||
            !m_visibleNow || m_menuOpen) {
            return;
        }
        if (itemIdx < 0 || itemIdx >= static_cast<int>(m_items.size()) ||
            itemIdx >= static_cast<int>(m_lastLayout.itemRects.size())) {
            HidePreviewImmediate();
            return;
        }
        if (DesktopTaskbarAutoHider::IsShellFlyoutWindow(
                GetForegroundWindow())) {
            HidePreviewImmediate();
            return;
        }
        const DockItem& it = m_items[itemIdx];
        std::vector<HWND> liveWins;
        for (HWND hw : it.windows) {
            if (hw && IsWindow(hw) && IsWindowVisible(hw)) {
                liveWins.push_back(hw);
            }
        }
        if (liveWins.empty()) {
            HidePreviewImmediate();
            return;
        }
        // Prioritize active window first when >4 windows exist.
        HWND fg = GetForegroundWindow();
        std::stable_sort(liveWins.begin(), liveWins.end(),
                         [fg](HWND a, HWND b) {
                             return (a == fg) && (b != fg);
                         });
        if (liveWins.size() > 4) liveWins.resize(4);

        if (!m_previewHwnd || !IsWindow(m_previewHwnd)) {
            m_previewHwnd = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                kPreviewWndClass, L"", WS_POPUP, 0, 0, 220, 160, nullptr,
                nullptr, GetModInstance(), this);
            if (!m_previewHwnd) return;
        }
        auto& dwm = GetDwmApi();
        if (dwm.setAttr) {
            DWORD corner = 2;  // DWMWCP_ROUND
            dwm.setAttr(m_previewHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner,
                        sizeof(corner));
            BOOL dark = (m_manager->m_dock.theme != 0) ? TRUE : FALSE;
            dwm.setAttr(m_previewHwnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/,
                        &dark, sizeof(dark));
            DWORD backdrop = 3;  // DWMSBT_TRANSIENTWINDOW (Acrylic)
            dwm.setAttr(m_previewHwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop,
                        sizeof(backdrop));
        }

        ClearPreviewThumbs();
        m_previewWindows = liveWins;
        m_previewTitles.clear();
        m_previewActiveFlags.clear();
        for (HWND hw : m_previewWindows) {
            int len = GetWindowTextLengthW(hw);
            std::wstring title = it.name;
            if (len > 0) {
                title.assign(static_cast<size_t>(len), L'\0');
                GetWindowTextW(hw, title.data(), len + 1);
            }
            m_previewTitles.push_back(std::move(title));
            m_previewActiveFlags.push_back(hw == fg);
        }
        m_previewIconPx = it.iconPixels;
        m_previewIconW = it.iconW;
        m_previewIconH = it.iconH;
        m_previewShownKey = it.matchKey.empty() ? it.name : it.matchKey;
        m_previewHoverCard = -1;
        m_previewHoverClose = false;

        int dpi = GetWindowDpiSafe(m_dockHwnd);
        RECT dockWinRc = {};
        GetWindowRect(m_dockHwnd, &dockWinRc);
        RECT itemScr = m_lastLayout.itemRects[itemIdx];
        OffsetRect(&itemScr, dockWinRc.left, dockWinRc.top);
        int dockPillTopScr = dockWinRc.top + m_lastLayout.dockPill.top;

        HMONITOR mon = MonitorFromWindow(m_dockHwnd, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        RECT monRc = {0, 0, GetSystemMetrics(SM_CXSCREEN),
                      GetSystemMetrics(SM_CYSCREEN)};
        if (GetMonitorInfoW(mon, &mi)) monRc = mi.rcMonitor;

        m_previewLayout = ComputePreviewLayout(
            static_cast<int>(m_previewWindows.size()), itemScr, dockPillTopScr,
            monRc, dpi);

        SetWindowPos(m_previewHwnd, HWND_TOPMOST, m_previewLayout.winLeft,
                     m_previewLayout.winTop, m_previewLayout.winW,
                     m_previewLayout.winH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        m_previewVisible = true;
        m_previewPendingIdx = itemIdx;

        // Register real live DWM thumbnails clipped cleanly inside each card's viewport!
        m_previewThumbs.assign(m_previewWindows.size(), nullptr);
        m_previewThumbOk.assign(m_previewWindows.size(), false);
        if (dwm.reg && dwm.update && dwm.querySize) {
            for (size_t i = 0; i < m_previewWindows.size(); i++) {
                HTHUMBNAIL ht = nullptr;
                if (SUCCEEDED(dwm.reg(m_previewHwnd, m_previewWindows[i],
                                      &ht)) &&
                    ht) {
                    SIZE srcSz = {};
                    if (SUCCEEDED(dwm.querySize(ht, &srcSz)) && srcSz.cx > 0 &&
                        srcSz.cy > 0) {
                        const RECT& tr = m_previewLayout.cards[i].thumbRect;
                        int tw = tr.right - tr.left;
                        int th = tr.bottom - tr.top;
                        float scale = std::min(
                            static_cast<float>(tw) / srcSz.cx,
                            static_cast<float>(th) / srcSz.cy);
                        int dw = std::max(1, static_cast<int>(srcSz.cx * scale +
                                                              0.5f));
                        int dh = std::max(1, static_cast<int>(srcSz.cy * scale +
                                                              0.5f));
                        int dx = tr.left + (tw - dw) / 2;
                        int dy = tr.top + (th - dh) / 2;
                        DWM_THUMBNAIL_PROPERTIES props = {};
                        props.dwFlags = DWM_TNP_RECTDESTINATION |
                                        DWM_TNP_VISIBLE | DWM_TNP_OPACITY |
                                        DWM_TNP_SOURCECLIENTAREAONLY;
                        props.rcDestination = {dx, dy, dx + dw, dy + dh};
                        props.opacity = 255;
                        props.fVisible = TRUE;
                        props.fSourceClientAreaOnly = FALSE;
                        if (SUCCEEDED(dwm.update(ht, &props))) {
                            m_previewThumbs[i] = ht;
                            m_previewThumbOk[i] = true;
                        } else if (dwm.unreg) {
                            dwm.unreg(ht);
                        }
                    } else if (dwm.unreg) {
                        dwm.unreg(ht);
                    }
                }
            }
        }
        InvalidateRect(m_previewHwnd, nullptr, FALSE);
        // Hide overlapping dock text tooltip cleanly.
        m_dirtyRender = true;
        RenderAndPosition(m_listView, *m_manager, true);
    }

    void PaintPreviewWindow(HDC hdc) {
        if (!m_manager || m_previewLayout.winW <= 0 ||
            m_previewLayout.winH <= 0) {
            return;
        }
        int w = m_previewLayout.winW;
        int h = m_previewLayout.winH;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
        if (!dib || !bits) {
            if (dib) DeleteObject(dib);
            return;
        }
        int dpi = GetWindowDpiSafe(m_previewHwnd);
        PaintPreviewChrome(static_cast<uint32_t*>(bits), m_previewLayout,
                           m_previewTitles, m_previewActiveFlags,
                           m_previewIconPx, m_previewIconW, m_previewIconH,
                           m_previewThumbOk, m_manager->m_dock,
                           m_previewHoverCard, m_previewHoverClose, dpi);
        HDC mem = CreateCompatibleDC(hdc);
        HGDIOBJ old = SelectObject(mem, dib);
        BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteDC(mem);
        DeleteObject(dib);
    }

    static LRESULT CALLBACK PreviewWndProc(HWND hwnd,
                                           UINT msg,
                                           WPARAM wParam,
                                           LPARAM lParam) {
        DesktopClearMacDock* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<DesktopClearMacDock*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
            return DefWindowProcW(hwnd, msg, wParam, lParam);
        }
        self = reinterpret_cast<DesktopClearMacDock*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (!self) return DefWindowProcW(hwnd, msg, wParam, lParam);

        switch (msg) {
            case WM_PAINT: {
                PAINTSTRUCT ps = {};
                HDC hdc = BeginPaint(hwnd, &ps);
                self->PaintPreviewWindow(hdc);
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_ERASEBKGND:
                return 1;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_MOUSEMOVE: {
                if (!self->m_previewTrackingLeave) {
                    TRACKMOUSEEVENT tme = {};
                    tme.cbSize = sizeof(tme);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    TrackMouseEvent(&tme);
                    self->m_previewTrackingLeave = true;
                }
                if (self->m_dockHwnd) {
                    KillTimer(self->m_dockHwnd, kPreviewHideTimerId);
                }
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hc = -1;
                bool hcls = false;
                for (size_t i = 0; i < self->m_previewLayout.cards.size();
                     i++) {
                    const auto& c = self->m_previewLayout.cards[i];
                    if (PtInRect(&c.cardRect, pt)) {
                        hc = static_cast<int>(i);
                        hcls = PtInRect(&c.closeRect, pt) != FALSE;
                        break;
                    }
                }
                if (hc != self->m_previewHoverCard ||
                    hcls != self->m_previewHoverClose) {
                    self->m_previewHoverCard = hc;
                    self->m_previewHoverClose = hcls;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                return 0;
            }
            case WM_MOUSELEAVE:
                self->m_previewTrackingLeave = false;
                if (self->m_previewHoverCard != -1 ||
                    self->m_previewHoverClose) {
                    self->m_previewHoverCard = -1;
                    self->m_previewHoverClose = false;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                if (self->m_dockHwnd) {
                    SetTimer(self->m_dockHwnd, kPreviewHideTimerId, 220,
                             nullptr);
                }
                return 0;
            case WM_LBUTTONUP: {
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                for (size_t i = 0; i < self->m_previewLayout.cards.size() &&
                                   i < self->m_previewWindows.size();
                     i++) {
                    const auto& c = self->m_previewLayout.cards[i];
                    if (!PtInRect(&c.cardRect, pt)) continue;
                    HWND target = self->m_previewWindows[i];
                    if (PtInRect(&c.closeRect, pt)) {
                        if (target && IsWindow(target)) {
                            PostMessageW(target, WM_CLOSE, 0, 0);
                        }
                        if (self->m_dockHwnd) {
                            SetTimer(self->m_dockHwnd, kPreviewRefreshTimerId,
                                     220, nullptr);
                        }
                    } else if (target && IsWindow(target)) {
                        self->HidePreviewImmediate();
                        if (IsIconic(target)) ShowWindow(target, SW_RESTORE);
                        SetForegroundWindow(target);
                    }
                    break;
                }
                return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    void ReleaseActiveContextMenu() {
        if (m_activeCtxMenu3) {
            m_activeCtxMenu3->Release();
            m_activeCtxMenu3 = nullptr;
        }
        if (m_activeCtxMenu2) {
            m_activeCtxMenu2->Release();
            m_activeCtxMenu2 = nullptr;
        }
    }

    void PopulateDockSettingsMenu(HMENU menu, const ClearMacDockState& d) {
        enum {
            kCmdThemeClear = 100,
            kCmdThemeLight = 101,
            kCmdThemeDark = 102,
            kCmdSizeSmall = 110,
            kCmdSizeStd = 111,
            kCmdSizeLarge = 112,
            kCmdLiftBase = 120,
            kCmdToggleSearch = 130,
            kCmdToggleClock = 131,
            kCmdToggleTrash = 132,
            kCmdToggleMagnify = 133,
            kCmdTogglePinned = 134,
            kCmdToggleTrayChevron = 135,
            kCmdToggleFullWidth = 136,
            kCmdRefresh = 140,
            kCmdRevealNative = 141,
            kCmdSwitchNative = 142,
            kCmdTaskMgr = 143,
            kCmdFontDefault = 150,
            kCmdFontPresetBase = 151,
            kCmdFontCustom = 160,
        };
        AppendMenuW(menu, MF_STRING | (d.theme == 0 ? MF_CHECKED : 0),
                    kCmdThemeClear, L"OS26 Light Liquid Glass");
        AppendMenuW(menu, MF_STRING | (d.theme == 1 ? MF_CHECKED : 0),
                    kCmdThemeLight, L"OS26 Smoked Crystal Glass");
        AppendMenuW(menu, MF_STRING | (d.theme == 2 ? MF_CHECKED : 0),
                    kCmdThemeDark, L"OS26 Dark Obsidian");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

        HMENU szMenu = CreatePopupMenu();
        AppendMenuW(szMenu, MF_STRING | (d.sizeMode == 0 ? MF_CHECKED : 0),
                    kCmdSizeSmall, L"Compact");
        AppendMenuW(szMenu, MF_STRING | (d.sizeMode == 1 ? MF_CHECKED : 0),
                    kCmdSizeStd, L"Standard");
        AppendMenuW(szMenu, MF_STRING | (d.sizeMode == 2 ? MF_CHECKED : 0),
                    kCmdSizeLarge, L"Large");
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(szMenu),
                    L"Dock size");

        HMENU liftMenu = CreatePopupMenu();
        static constexpr int kLifts[4] = {10, 14, 20, 28};
        for (int i = 0; i < 4; i++) {
            wchar_t lb[32] = {};
            swprintf_s(lb, L"%d px", kLifts[i]);
            AppendMenuW(liftMenu,
                        MF_STRING | (d.liftPx == kLifts[i] ? MF_CHECKED : 0),
                        kCmdLiftBase + i, lb);
        }
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(liftMenu),
                    L"Bottom lift");

        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING | (d.fullWidthInApps ? MF_CHECKED : 0),
                    kCmdToggleFullWidth,
                    L"Full-width OS26 taskbar in apps");
        AppendMenuW(menu, MF_STRING | (d.showPinned ? MF_CHECKED : 0),
                    kCmdTogglePinned, L"Show pinned apps");
        AppendMenuW(menu, MF_STRING | (d.showSearch ? MF_CHECKED : 0),
                    kCmdToggleSearch, L"Show Search icon");
        AppendMenuW(menu, MF_STRING | (d.showClock ? MF_CHECKED : 0),
                    kCmdToggleClock, L"Show Control & Language pill");
        AppendMenuW(menu, MF_STRING | (d.showTrayChevron ? MF_CHECKED : 0),
                    kCmdToggleTrayChevron, L"Show background tray arrow (^)");
        AppendMenuW(menu, MF_STRING | (d.showTrash ? MF_CHECKED : 0),
                    kCmdToggleTrash, L"Show Recycle Bin");
        AppendMenuW(menu, MF_STRING | (d.magnify ? MF_CHECKED : 0),
                    kCmdToggleMagnify, L"Hover magnification");
        HMENU dockFontMenu = CreatePopupMenu();
        if (dockFontMenu) {
            BuildFontSubmenu(dockFontMenu, d.fontFamily, kCmdFontPresetBase,
                             kCmdFontCustom, true, kCmdFontDefault);
            AppendMenuW(menu, MF_POPUP,
                        reinterpret_cast<UINT_PTR>(dockFontMenu), L"Font");
        }
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, kCmdTaskMgr, L"Task Manager");
        AppendMenuW(menu, MF_STRING, kCmdRefresh, L"Refresh apps");
        AppendMenuW(menu, MF_STRING, kCmdRevealNative, L"Reveal native taskbar");
        AppendMenuW(menu, MF_STRING, kCmdSwitchNative,
                    L"Switch to native taskbar");
    }

    void ShowContextMenu(POINT screenPt, int itemIdx) {
        if (!m_manager || !m_dockHwnd) return;
        HidePreviewImmediate();
        if (itemIdx >= 0 && itemIdx < static_cast<int>(m_items.size()) &&
            m_items[itemIdx].kind == ItemKind::Start) {
            // Right-clicking Start opens the genuine Windows Win+X menu!
            SendWinChord('X');
            return;
        }
        enum {
            kCmdLaunch = 1,
            kCmdRunAdmin = 2,
            kCmdOpenLocation = 3,
            kCmdProperties = 4,
            kCmdEmptyBin = 5,
            kCmdCloseAll = 6,
            kCmdWinBase = 10,
            kCmdThemeClear = 100,
            kCmdThemeLight = 101,
            kCmdThemeDark = 102,
            kCmdSizeSmall = 110,
            kCmdSizeStd = 111,
            kCmdSizeLarge = 112,
            kCmdLiftBase = 120,
            kCmdToggleSearch = 130,
            kCmdToggleClock = 131,
            kCmdToggleTrash = 132,
            kCmdToggleMagnify = 133,
            kCmdTogglePinned = 134,
            kCmdToggleTrayChevron = 135,
            kCmdToggleFullWidth = 136,
            kCmdRefresh = 140,
            kCmdRevealNative = 141,
            kCmdSwitchNative = 142,
            kCmdTaskMgr = 143,
            kCmdFontDefault = 150,
            kCmdFontPresetBase = 151,
            kCmdFontCustom = 160,
            kCmdSysBase = 500,
            kCmdShellMin = 2000,
            kCmdShellMax = 2999,
        };

        HMENU menu = CreatePopupMenu();
        if (!menu) return;
        ClearMacDockState& d = m_manager->m_dock;
        std::vector<HWND> ctxWins;
        std::vector<UINT> sysScMap;
        HWND sysHwnd = nullptr;
        IContextMenu* pcm = nullptr;
        std::wstring launchTarget;

        bool onAppOrBin =
            (itemIdx >= 0 && itemIdx < static_cast<int>(m_items.size()) &&
             (m_items[itemIdx].kind == ItemKind::PinnedApp ||
              m_items[itemIdx].kind == ItemKind::RunningApp ||
              m_items[itemIdx].kind == ItemKind::RecycleBin));

        if (onAppOrBin) {
            const DockItem& it = m_items[itemIdx];
            launchTarget = it.launchPath;
            for (HWND hw : it.windows) {
                if (hw && IsWindow(hw)) ctxWins.push_back(hw);
            }

            // 1. Live open windows (click to switch).
            if (!ctxWins.empty()) {
                HWND fg = GetForegroundWindow();
                for (size_t wi = 0; wi < ctxWins.size() && wi < 12; wi++) {
                    WCHAR title[96] = {};
                    GetWindowTextW(ctxWins[wi], title, ARRAYSIZE(title));
                    AppendMenuW(menu,
                                MF_STRING | (ctxWins[wi] == fg ? MF_CHECKED : 0),
                                kCmdWinBase + static_cast<UINT>(wi),
                                title[0] ? title : it.name.c_str());
                }
                // Live native Window system menu (Restore/Move/Size/Minimize/Maximize/Close).
                if (ctxWins.size() == 1) {
                    sysHwnd = ctxWins[0];
                    HMENU sysOrig = GetSystemMenu(sysHwnd, FALSE);
                    HMENU sysSub = CreatePopupMenu();
                    if (sysOrig && sysSub) {
                        int cnt = GetMenuItemCount(sysOrig);
                        for (int si = 0; si < cnt; si++) {
                            MENUITEMINFOW mii = {};
                            mii.cbSize = sizeof(mii);
                            mii.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID |
                                        MIIM_STRING;
                            WCHAR buf[64] = {};
                            mii.dwTypeData = buf;
                            mii.cch = ARRAYSIZE(buf);
                            if (!GetMenuItemInfoW(sysOrig, si, TRUE, &mii)) {
                                continue;
                            }
                            if (mii.fType & MFT_SEPARATOR) {
                                AppendMenuW(sysSub, MF_SEPARATOR, 0, nullptr);
                            } else if (buf[0] && mii.wID != 0 &&
                                       sysScMap.size() < 24) {
                                UINT id = kCmdSysBase +
                                          static_cast<UINT>(sysScMap.size());
                                sysScMap.push_back(mii.wID);
                                UINT fl = MF_STRING;
                                if (mii.fState & MFS_DISABLED) fl |= MF_GRAYED;
                                AppendMenuW(sysSub, fl, id, buf);
                            }
                        }
                        if (GetMenuItemCount(sysSub) > 0) {
                            AppendMenuW(menu, MF_POPUP,
                                        reinterpret_cast<UINT_PTR>(sysSub),
                                        L"Window");
                        } else {
                            DestroyMenu(sysSub);
                        }
                    } else if (sysSub) {
                        DestroyMenu(sysSub);
                    }
                }
                AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            }

            // 2. Real app shell verbs.
            if (it.kind == ItemKind::RecycleBin) {
                AppendMenuW(menu, MF_STRING, kCmdLaunch, L"Open Recycle Bin");
                SHQUERYRBINFO rbi = {};
                rbi.cbSize = sizeof(rbi);
                bool hasItems =
                    SUCCEEDED(SHQueryRecycleBinW(nullptr, &rbi)) &&
                    rbi.i64NumItems > 0;
                AppendMenuW(menu, MF_STRING | (hasItems ? 0 : MF_GRAYED),
                            kCmdEmptyBin, L"Empty Recycle Bin");
            } else if (!it.launchPath.empty()) {
                std::wstring openLbl = ctxWins.empty()
                                           ? (L"Open " + it.name)
                                           : (it.name + L" (New window)");
                AppendMenuW(menu, MF_STRING, kCmdLaunch, openLbl.c_str());
                AppendMenuW(menu, MF_STRING, kCmdRunAdmin,
                            L"Run as administrator");
                AppendMenuW(menu, MF_STRING, kCmdOpenLocation,
                            L"Open file location");
                AppendMenuW(menu, MF_STRING, kCmdProperties, L"Properties");
            }

            // 3. Full live Windows Explorer IContextMenu submenu (authentic shell options!).
            if (!it.launchPath.empty()) {
                IShellItem* psi = nullptr;
                if (SUCCEEDED(SHCreateItemFromParsingName(
                        it.launchPath.c_str(), nullptr, IID_PPV_ARGS(&psi))) &&
                    psi) {
                    if (SUCCEEDED(psi->BindToHandler(nullptr, BHID_SFUIObject,
                                                     IID_PPV_ARGS(&pcm))) &&
                        pcm) {
                        HMENU shellSub = CreatePopupMenu();
                        if (shellSub) {
                            UINT qFlags =
                                CMF_NORMAL |
                                ((GetKeyState(VK_SHIFT) < 0)
                                     ? CMF_EXTENDEDVERBS
                                     : 0);
                            if (SUCCEEDED(pcm->QueryContextMenu(
                                    shellSub, 0, kCmdShellMin, kCmdShellMax,
                                    qFlags)) &&
                                GetMenuItemCount(shellSub) > 0) {
                                pcm->QueryInterface(
                                    IID_PPV_ARGS(&m_activeCtxMenu2));
                                pcm->QueryInterface(
                                    IID_PPV_ARGS(&m_activeCtxMenu3));
                                AppendMenuW(
                                    menu, MF_POPUP,
                                    reinterpret_cast<UINT_PTR>(shellSub),
                                    L"More options (Shell)");
                            } else {
                                DestroyMenu(shellSub);
                            }
                        }
                    }
                    psi->Release();
                }
            }

            // 4. Close window(s) matching real Windows taskbar behavior.
            if (!ctxWins.empty()) {
                AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
                AppendMenuW(menu, MF_STRING, kCmdCloseAll,
                            ctxWins.size() > 1 ? L"Close all windows"
                                               : L"Close window");
            }

            // 5. Nest Dock settings neatly at the bottom.
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            HMENU dockSub = CreatePopupMenu();
            if (dockSub) {
                PopulateDockSettingsMenu(dockSub, d);
                AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(dockSub),
                            L"Dock settings");
            }
        } else {
            PopulateDockSettingsMenu(menu, d);
        }

        // Prevent dock (WS_EX_TOPMOST | WS_EX_NOACTIVATE) from ever sitting
        // above the popup menu or its submenus, and open cleanly above the pill.
        m_menuOpen = true;
        KillTimer(m_dockHwnd, kAnimTimerId);
        KillTimer(m_dockHwnd, kPreviewShowTimerId);
        KillTimer(m_dockHwnd, kPreviewHideTimerId);
        SetWindowPos(m_dockHwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

        POINT menuPt = screenPt;
        RECT dockWinRc = {};
        if (GetWindowRect(m_dockHwnd, &dockWinRc) &&
            m_lastLayout.dockPill.bottom > m_lastLayout.dockPill.top) {
            menuPt.y = dockWinRc.top + m_lastLayout.dockPill.top -
                       ScaleDpi(6, GetWindowDpiSafe(m_dockHwnd));
        }

        SetForegroundWindow(m_dockHwnd);
        UINT cmd = TrackPopupMenuEx(
            menu,
            TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_LEFTALIGN | TPM_BOTTOMALIGN,
            menuPt.x, menuPt.y, m_dockHwnd, nullptr);
        PostMessageW(m_dockHwnd, WM_NULL, 0, 0);
        m_menuOpen = false;
        if (IsWindow(m_dockHwnd) && m_visibleNow) {
            SetWindowPos(m_dockHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }

        // Invoke authentic Shell IContextMenu command BEFORE destroying menu!
        if (cmd >= kCmdShellMin && cmd <= kCmdShellMax && pcm) {
            CMINVOKECOMMANDINFOEX cmi = {};
            cmi.cbSize = sizeof(cmi);
            cmi.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
            cmi.hwnd = m_dockHwnd;
            cmi.lpVerb = MAKEINTRESOURCEA(cmd - kCmdShellMin);
            cmi.lpVerbW = MAKEINTRESOURCEW(cmd - kCmdShellMin);
            cmi.nShow = SW_SHOWNORMAL;
            cmi.ptInvoke = screenPt;
            pcm->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&cmi));
            cmd = 0;
        }
        ReleaseActiveContextMenu();
        if (pcm) pcm->Release();
        DestroyMenu(menu);

        if (cmd == kCmdLaunch && !launchTarget.empty()) {
            ShellExecuteW(nullptr, L"open", launchTarget.c_str(), nullptr,
                          nullptr, SW_SHOWNORMAL);
        } else if (cmd == kCmdRunAdmin && !launchTarget.empty()) {
            ShellExecuteW(m_dockHwnd, L"runas", launchTarget.c_str(), nullptr,
                          nullptr, SW_SHOWNORMAL);
        } else if (cmd == kCmdOpenLocation && !launchTarget.empty()) {
            std::wstring target = launchTarget;
            if (launchTarget.size() > 4 &&
                _wcsicmp(launchTarget.c_str() + launchTarget.size() - 4,
                         L".lnk") == 0) {
                std::wstring resolved = ResolveShortcutTargetExe(launchTarget);
                if (!resolved.empty() && IsShortcutTargetValid(resolved)) {
                    target = std::move(resolved);
                }
            }
            std::wstring arg = L"/select,\"" + target + L"\"";
            ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(),
                          nullptr, SW_SHOWNORMAL);
        } else if (cmd == kCmdProperties && !launchTarget.empty()) {
            SHELLEXECUTEINFOW sei = {};
            sei.cbSize = sizeof(sei);
            sei.fMask = SEE_MASK_INVOKEIDLIST;
            sei.hwnd = m_dockHwnd;
            sei.lpVerb = L"properties";
            sei.lpFile = launchTarget.c_str();
            sei.nShow = SW_SHOW;
            ShellExecuteExW(&sei);
        } else if (cmd == kCmdEmptyBin) {
            SHEmptyRecycleBinW(m_dockHwnd, nullptr, 0);
        } else if (cmd == kCmdCloseAll) {
            for (HWND hw : ctxWins) {
                if (hw && IsWindow(hw)) PostMessageW(hw, WM_CLOSE, 0, 0);
            }
            SetTimer(m_dockHwnd, kPreviewRefreshTimerId, 260, nullptr);
        } else if (cmd >= kCmdSysBase &&
                   cmd < kCmdSysBase + static_cast<UINT>(sysScMap.size()) &&
                   sysHwnd && IsWindow(sysHwnd)) {
            UINT sc = sysScMap[cmd - kCmdSysBase];
            if (sc != SC_MINIMIZE && sc != SC_CLOSE && IsIconic(sysHwnd)) {
                ShowWindow(sysHwnd, SW_RESTORE);
            }
            SetForegroundWindow(sysHwnd);
            PostMessageW(sysHwnd, WM_SYSCOMMAND, sc, 0);
        } else if (cmd >= kCmdWinBase &&
                   cmd < kCmdWinBase + static_cast<UINT>(ctxWins.size())) {
            HWND hw = ctxWins[cmd - kCmdWinBase];
            if (IsWindow(hw)) {
                if (IsIconic(hw)) ShowWindow(hw, SW_RESTORE);
                SetForegroundWindow(hw);
            }
        } else if (cmd == kCmdTaskMgr) {
            ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr,
                          SW_SHOWNORMAL);
        } else if (cmd == kCmdThemeClear || cmd == kCmdThemeLight ||
                   cmd == kCmdThemeDark) {
            d.theme = static_cast<int>(cmd - kCmdThemeClear);
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdSizeSmall || cmd == kCmdSizeStd ||
                   cmd == kCmdSizeLarge) {
            d.sizeMode = static_cast<int>(cmd - kCmdSizeSmall);
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd >= kCmdLiftBase && cmd < kCmdLiftBase + 4) {
            static constexpr int kLifts[4] = {10, 14, 20, 28};
            d.liftPx = kLifts[cmd - kCmdLiftBase];
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdToggleFullWidth) {
            d.fullWidthInApps = !d.fullWidthInApps;
            if (!d.fullWidthInApps) {
                UnregisterAppBar();
            }
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdTogglePinned) {
            d.showPinned = !d.showPinned;
            m_manager->SaveNow();
            RefreshPinnedAndRunning(d);
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdToggleSearch) {
            d.showSearch = !d.showSearch;
            m_manager->SaveNow();
            RefreshPinnedAndRunning(d);
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdToggleClock) {
            d.showClock = !d.showClock;
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdToggleTrayChevron) {
            d.showTrayChevron = !d.showTrayChevron;
            if (!d.showTrayChevron) HideTrayPopup();
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdToggleTrash) {
            d.showTrash = !d.showTrash;
            m_manager->SaveNow();
            RefreshPinnedAndRunning(d);
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdToggleMagnify) {
            d.magnify = !d.magnify;
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdFontDefault) {
            d.fontFamily.clear();
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd >= kCmdFontPresetBase &&
                   cmd < kCmdFontPresetBase + ARRAYSIZE(kInstalledFontPresets)) {
            d.fontFamily = kInstalledFontPresets[cmd - kCmdFontPresetBase];
            m_manager->SaveNow();
            m_dirtyRender = true;
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdFontCustom) {
            SetForegroundWindow(m_dockHwnd);
            std::wstring picked;
            if (PromptInstalledFont(m_dockHwnd, d.fontFamily, FW_MEDIUM,
                                    &picked)) {
                d.fontFamily = std::move(picked);
                m_manager->SaveNow();
                m_dirtyRender = true;
                RenderAndPosition(m_listView, *m_manager, false);
            }
        } else if (cmd == kCmdRefresh) {
            RefreshPinnedAndRunning(d);
            RenderAndPosition(m_listView, *m_manager, false);
        } else if (cmd == kCmdRevealNative) {
            m_revealNativeUntilMs = GetTickCount64() + 3000;
            HideImmediate();
        } else if (cmd == kCmdSwitchNative) {
            m_manager->m_desktopTaskbarStyle = 0;
            m_manager->SaveNow();
            HideImmediate();
        }
    }

    void OnAnimTick() {
        if (!m_manager) return;
        ULONGLONG now = GetTickCount64();
        bool keepTicking = false;
        PollLiveStatus();

        // 1. Show / Hide slide + fade animation.
        if (m_showAnimActive) {
            float rawT = m_showAnimDurMs > 0
                             ? static_cast<float>(now - m_showAnimStartMs) /
                                   static_cast<float>(m_showAnimDurMs)
                             : 1.0f;
            if (rawT >= 1.0f) {
                m_showProgress = m_showAnimTo;
                m_showAnimActive = false;
                if (!m_showTarget) {
                    HideImmediate();
                    return;
                }
            } else {
                float e = EaseOutCubic(std::clamp(rawT, 0.0f, 1.0f));
                m_showProgress =
                    m_showAnimFrom + (m_showAnimTo - m_showAnimFrom) * e;
                keepTicking = true;
            }
        }

        // 2. Smooth macOS-style hover magnification + neighbor wave.
        float targetHover = (m_hoveredIdx >= 0) ? 1.0f : 0.0f;
        m_hoverAmount += (targetHover - m_hoverAmount) * 0.28f;
        if (fabsf(targetHover - m_hoverAmount) > 0.01f) {
            keepTicking = true;
        } else {
            m_hoverAmount = targetHover;
        }
        for (size_t i = 0; i < m_items.size(); i++) {
            float wantScale = 1.0f;
            if (m_hoveredIdx >= 0 && m_manager->m_dock.magnify &&
                m_items[i].kind != ItemKind::Separator) {
                int dist = abs(static_cast<int>(i) - m_hoveredIdx);
                if (m_fullWidthActive) {
                    if (dist == 0) wantScale = 1.09f;
                    else if (dist == 1) wantScale = 1.03f;
                } else {
                    if (dist == 0) wantScale = 1.18f;
                    else if (dist == 1) wantScale = 1.07f;
                    else if (dist == 2) wantScale = 1.02f;
                }
            }
            m_items[i].scale += (wantScale - m_items[i].scale) * 0.30f;
            if (fabsf(wantScale - m_items[i].scale) > 0.005f) {
                keepTicking = true;
            } else {
                m_items[i].scale = wantScale;
            }
            if (m_items[i].bounceY > 0.05f) {
                m_items[i].bounceY *= 0.72f;
                keepTicking = true;
            } else {
                m_items[i].bounceY = 0.0f;
            }
        }
        if (m_bounceActive && !keepTicking) {
            m_bounceActive = false;
        }

        RenderAndPosition(m_listView, *m_manager, true);
        if (!keepTicking && m_dockHwnd) {
            KillTimer(m_dockHwnd, kAnimTimerId);
        }
    }

    bool PollLiveStatus() {
        StatusInfo cur;
        HWND fg = GetForegroundWindow();
        DWORD tid = 0;
        if (fg) tid = GetWindowThreadProcessId(fg, nullptr);
        if (tid == 0 && m_listView && IsWindow(m_listView)) {
            tid = GetWindowThreadProcessId(m_listView, nullptr);
        }
        HKL hkl = GetKeyboardLayout(tid);
        if (!hkl) hkl = GetKeyboardLayout(0);
        LANGID lang = LOWORD(reinterpret_cast<UINT_PTR>(hkl));
        WORD primary = PRIMARYLANGID(lang);
        if (primary == LANG_ARABIC) {
            cur.langLabel = L"AR";
        } else if (primary == LANG_ENGLISH) {
            cur.langLabel = L"EN";
        } else {
            WCHAR iso[16] = {};
            if (GetLocaleInfoW(MAKELCID(lang, SORT_DEFAULT),
                               LOCALE_SISO639LANGNAME, iso,
                               ARRAYSIZE(iso)) > 0) {
                for (int i = 0; iso[i]; i++) {
                    iso[i] = static_cast<wchar_t>(towupper(iso[i]));
                }
                cur.langLabel = iso;
            } else {
                cur.langLabel = L"EN";
            }
        }
        SYSTEM_POWER_STATUS sps = {};
        if (GetSystemPowerStatus(&sps) && sps.BatteryFlag != 128 &&
            sps.BatteryLifePercent <= 100) {
            cur.hasBattery = true;
            cur.batteryPct = sps.BatteryLifePercent;
            cur.charging = (sps.ACLineStatus == 1) ||
                           ((sps.BatteryFlag & 8) != 0);
        }
        bool changed = (cur.langLabel != m_status.langLabel ||
                        cur.hasBattery != m_status.hasBattery ||
                        cur.batteryPct != m_status.batteryPct ||
                        cur.charging != m_status.charging);
        if (changed) {
            m_status = std::move(cur);
        }
        return changed;
    }

    StatusZone HitTestStatus(POINT pt) const {
        if (!m_manager ||
            (!m_fullWidthActive && !m_manager->m_dock.showClock)) {
            return StatusZone::None;
        }
        if (m_fullWidthActive &&
            PtInRect(&m_lastLayout.clockTextRect, pt)) {
            return StatusZone::Clock;
        }
        if (m_manager->m_dock.showTrayChevron &&
            PtInRect(&m_lastLayout.chevronRect, pt)) {
            return StatusZone::Chevron;
        }
        if (PtInRect(&m_lastLayout.langRect, pt)) return StatusZone::Lang;
        if (PtInRect(&m_lastLayout.controlsRect, pt))
            return StatusZone::Controls;
        if (PtInRect(&m_lastLayout.notifyRect, pt)) return StatusZone::Notify;
        return StatusZone::None;
    }

    static LRESULT CALLBACK DockWndProc(HWND hwnd,
                                        UINT msg,
                                        WPARAM wParam,
                                        LPARAM lParam) {
        DesktopClearMacDock* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<DesktopClearMacDock*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(self));
            return DefWindowProcW(hwnd, msg, wParam, lParam);
        }
        self = reinterpret_cast<DesktopClearMacDock*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (!self) return DefWindowProcW(hwnd, msg, wParam, lParam);

        switch (msg) {
            case WM_INITMENUPOPUP:
            case WM_DRAWITEM:
            case WM_MEASUREITEM: {
                if (self->m_activeCtxMenu3) {
                    LRESULT res = 0;
                    if (SUCCEEDED(self->m_activeCtxMenu3->HandleMenuMsg2(
                            msg, wParam, lParam, &res))) {
                        return res;
                    }
                } else if (self->m_activeCtxMenu2) {
                    if (SUCCEEDED(self->m_activeCtxMenu2->HandleMenuMsg(
                            msg, wParam, lParam))) {
                        return 0;
                    }
                }
                break;
            }
            case WM_MENUCHAR: {
                if (self->m_activeCtxMenu3) {
                    LRESULT res = 0;
                    if (SUCCEEDED(self->m_activeCtxMenu3->HandleMenuMsg2(
                            msg, wParam, lParam, &res))) {
                        return res;
                    }
                }
                break;
            }
            case WM_MOUSEMOVE: {
                if (!self->m_trackingLeave) {
                    TRACKMOUSEEVENT tme = {};
                    tme.cbSize = sizeof(tme);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    TrackMouseEvent(&tme);
                    self->m_trackingLeave = true;
                }
                KillTimer(hwnd, kPreviewHideTimerId);
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hit = self->HitTestItem(pt);
                StatusZone sz =
                    (hit < 0) ? self->HitTestStatus(pt) : StatusZone::None;
                if (hit != self->m_hoveredIdx || sz != self->m_hoveredStatus) {
                    self->m_hoveredIdx = hit;
                    self->m_hoveredStatus = sz;
                    SetTimer(hwnd, kAnimTimerId, 16, nullptr);
                    bool hasWins =
                        (hit >= 0 &&
                         hit < static_cast<int>(self->m_items.size()) &&
                         !self->m_items[hit].windows.empty());
                    if (hasWins) {
                        self->m_previewPendingIdx = hit;
                        if (self->m_previewVisible) {
                            KillTimer(hwnd, kPreviewShowTimerId);
                            self->ShowPreviewForItem(hit);
                        } else {
                            SetTimer(hwnd, kPreviewShowTimerId, 160, nullptr);
                        }
                    } else {
                        self->m_previewPendingIdx = -1;
                        KillTimer(hwnd, kPreviewShowTimerId);
                        if (self->m_previewVisible) {
                            SetTimer(hwnd, kPreviewHideTimerId, 240, nullptr);
                        }
                    }
                }
                return 0;
            }
            case WM_MOUSELEAVE:
                self->m_trackingLeave = false;
                KillTimer(hwnd, kPreviewShowTimerId);
                if (self->m_previewVisible) {
                    SetTimer(hwnd, kPreviewHideTimerId, 240, nullptr);
                }
                if (self->m_hoveredIdx != -1 ||
                    self->m_hoveredStatus != StatusZone::None) {
                    self->m_hoveredIdx = -1;
                    self->m_hoveredStatus = StatusZone::None;
                    SetTimer(hwnd, kAnimTimerId, 16, nullptr);
                }
                return 0;
            case WM_LBUTTONDOWN:
                self->m_fgAtDown = GetForegroundWindow();
                self->m_fgExeAtDown = GetWindowExeLower(self->m_fgAtDown);
                return 0;
            case WM_LBUTTONUP: {
                self->HidePreviewImmediate();
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                StatusZone sz = self->HitTestStatus(pt);
                if (sz == StatusZone::Chevron) {
                    self->ToggleTrayPopup();
                } else if (sz == StatusZone::Lang) {
                    SendWinChord(VK_SPACE);
                    self->m_dirtyRender = true;
                    SetTimer(hwnd, kAnimTimerId, 180, nullptr);
                } else if (sz == StatusZone::Controls) {
                    self->ToggleShellFlyout(FlyoutKind::QuickSettings, 'A');
                } else if (sz == StatusZone::Notify || sz == StatusZone::Clock) {
                    self->ToggleShellFlyout(FlyoutKind::Notifications, 'N');
                } else {
                    int hit = self->HitTestItem(pt);
                    if (hit >= 0) {
                        self->OnLeftClick(hit);
                    }
                }
                self->m_fgAtDown = nullptr;
                self->m_fgExeAtDown.clear();
                return 0;
            }
            case WM_RBUTTONUP: {
                self->HidePreviewImmediate();
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                POINT scr = pt;
                ClientToScreen(hwnd, &scr);
                int hit = self->HitTestItem(pt);
                self->ShowContextMenu(scr, hit);
                return 0;
            }
            case WM_TIMER:
                if (wParam == kAnimTimerId) {
                    self->OnAnimTick();
                    return 0;
                } else if (wParam == kPreviewShowTimerId) {
                    KillTimer(hwnd, kPreviewShowTimerId);
                    if (self->m_hoveredIdx >= 0 &&
                        self->m_hoveredIdx == self->m_previewPendingIdx) {
                        self->ShowPreviewForItem(self->m_hoveredIdx);
                    }
                    return 0;
                } else if (wParam == kPreviewHideTimerId) {
                    KillTimer(hwnd, kPreviewHideTimerId);
                    self->HidePreviewImmediate();
                    return 0;
                } else if (wParam == kPreviewRefreshTimerId) {
                    KillTimer(hwnd, kPreviewRefreshTimerId);
                    if (self->m_manager) {
                        self->RefreshRunningWindowsOnly(self->m_manager->m_dock);
                        int reIdx = -1;
                        if (!self->m_previewShownKey.empty()) {
                            for (size_t i = 0; i < self->m_items.size(); i++) {
                                std::wstring key =
                                    self->m_items[i].matchKey.empty()
                                        ? self->m_items[i].name
                                        : self->m_items[i].matchKey;
                                if (key == self->m_previewShownKey &&
                                    !self->m_items[i].windows.empty()) {
                                    reIdx = static_cast<int>(i);
                                    break;
                                }
                            }
                        }
                        if (reIdx >= 0 && self->m_previewVisible) {
                            self->ShowPreviewForItem(reIdx);
                        } else {
                            self->HidePreviewImmediate();
                        }
                        self->RenderAndPosition(self->m_listView,
                                                *self->m_manager, false);
                    }
                    return 0;
                }
                break;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_ERASEBKGND:
                return 1;
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    HWND m_dockHwnd = nullptr;
    HWND m_previewHwnd = nullptr;
    HWND m_trayHwnd = nullptr;
    HWND m_listView = nullptr;
    bool m_trayVisible = false;
    bool m_trayTrackingLeave = false;
    int m_trayHoverIdx = -1;
    bool m_trayHoverNativeBtn = false;
    TrayPopupLayout m_trayLayout;
    std::vector<TrayEntry> m_trayEntries;
    DesktopGroupManager* m_manager = nullptr;
    IContextMenu2* m_activeCtxMenu2 = nullptr;
    IContextMenu3* m_activeCtxMenu3 = nullptr;
    bool m_previewVisible = false;
    bool m_previewTrackingLeave = false;
    int m_previewPendingIdx = -1;
    std::wstring m_previewShownKey;
    int m_previewHoverCard = -1;
    bool m_previewHoverClose = false;
    PreviewLayout m_previewLayout;
    std::vector<HWND> m_previewWindows;
    std::vector<std::wstring> m_previewTitles;
    std::vector<bool> m_previewActiveFlags;
    std::vector<uint32_t> m_previewIconPx;
    int m_previewIconW = 0;
    int m_previewIconH = 0;
    std::vector<HTHUMBNAIL> m_previewThumbs;
    std::vector<bool> m_previewThumbOk;
    bool m_classesRegistered = false;
    bool m_itemsLoaded = false;
    bool m_visibleNow = false;
    bool m_menuOpen = false;
    bool m_fullWidthActive = false;
    bool m_appBarRegistered = false;
    HWND m_fgAtDown = nullptr;
    std::wstring m_fgExeAtDown;
    FlyoutKind m_lastFlyoutKind = FlyoutKind::None;
    bool m_trackingLeave = false;
    bool m_dirtyRender = true;
    bool m_backdropDirty = true;
    bool m_backdropValid = false;
    int m_backdropLeft = 0;
    int m_backdropTop = 0;
    int m_backdropW = 0;
    int m_backdropH = 0;
    ULONGLONG m_showArmedAtMs = 0;
    std::vector<uint32_t> m_backdropRaw;
    std::vector<uint32_t> m_backdropBlurred;
    bool m_bounceActive = false;
    bool m_showTarget = false;
    bool m_showAnimActive = false;
    float m_showProgress = 0.0f;
    float m_showAnimFrom = 0.0f;
    float m_showAnimTo = 0.0f;
    ULONGLONG m_showAnimStartMs = 0;
    DWORD m_showAnimDurMs = 220;
    ULONGLONG m_lastPinnedScanMs = 0;
    ULONGLONG m_lastRunningScanMs = 0;
    ULONGLONG m_revealNativeUntilMs = 0;
    int m_lastMinute = -1;
    int m_hoveredIdx = -1;
    StatusZone m_hoveredStatus = StatusZone::None;
    StatusInfo m_status;
    float m_hoverAmount = 0.0f;
    DockLayout m_lastLayout;
    std::vector<DockItem> m_items;
};

// ---------------------------------------------------------------------------
// GroupCreationUI (inline rename EDIT + dynamic group/button context menus)
// ---------------------------------------------------------------------------

class GroupCreationUI {
public:
    HWND EditHwnd() const { return m_editHwnd; }

    void CancelOrCloseEdit(bool commit, DesktopGroupManager& manager) {
        if (!m_editHwnd || !IsWindow(m_editHwnd)) {
            m_editHwnd = nullptr;
            m_editGroupId.clear();
            m_editTodoMode = 0;
            m_editTodoId.clear();
            manager.m_editingGroupId.clear();
            manager.m_editingTodoId.clear();
            return;
        }
        HWND edit = m_editHwnd;
        std::wstring groupId = m_editGroupId;
        int todoMode = m_editTodoMode;
        std::wstring todoId = m_editTodoId;
        bool wasClosing = m_closingEdit;
        if (wasClosing) {
            return;
        }
        m_closingEdit = true;

        HWND parent = GetParent(edit);
        if (commit) {
            WCHAR buf[160] = {};
            GetWindowTextW(edit, buf, ARRAYSIZE(buf));
            if (todoMode == 1) {
                manager.AddTodoItem(buf);
            } else if (todoMode == 2 && !todoId.empty()) {
                manager.UpdateTodoItemText(todoId, buf);
            } else if (todoMode == 3) {
                manager.m_todo.title = TrimWhitespace(buf);
                manager.SaveNow();
            } else if (!groupId.empty()) {
                bool wasEmpty = false;
                bool isAuto = false;
                if (const DesktopGroup* g = manager.FindById(groupId)) {
                    wasEmpty = g->name.empty();
                    isAuto = g->autoLayout;
                }
                manager.RenameGroup(groupId, buf);
                if (isAuto && parent && IsWindow(parent)) {
                    if (const DesktopGroup* g2 = manager.FindById(groupId);
                        g2 && (g2->name.empty() != wasEmpty)) {
                        manager.ReflowGroupMembers(
                            parent, groupId, GetWindowDpiSafe(parent), true,
                            nullptr, false);
                    }
                }
            }
        }

        m_editHwnd = nullptr;
        m_editGroupId.clear();
        m_editTodoMode = 0;
        m_editTodoId.clear();
        manager.m_editingGroupId.clear();
        manager.m_editingTodoId.clear();
        DestroyWindow(edit);
        DeleteEditResources();
        m_closingEdit = false;

        if (parent && IsWindow(parent)) {
            InvalidateDesktopRect(parent, nullptr);
        }
    }

    void BeginTodoEdit(HWND listView,
                       DesktopGroupManager& manager,
                       int mode,  // 1 = add new, 2 = edit item, 3 = rename header
                       const std::wstring& todoId = {}) {
        CancelOrCloseEdit(true, manager);
        if (!listView || !IsWindow(listView)) return;
        int dpi = GetWindowDpiSafe(listView);
        RECT wr = manager.GetTodoRect(listView, dpi);
        RECT editRc = {};
        std::wstring initial;
        if (mode == 3) {
            initial = manager.m_todo.title;
            RECT addRc = TodoWidgetState::AddButtonRect(wr, dpi);
            int hh = ScaleDpi(TodoWidgetState::kHeaderH96, dpi);
            editRc = {wr.left + ScaleDpi(14, dpi), wr.top + ScaleDpi(6, dpi),
                      addRc.left - ScaleDpi(6, dpi), wr.top + hh - ScaleDpi(6, dpi)};
        } else if (mode == 2) {
            int idx = -1;
            for (size_t i = 0; i < manager.m_todo.items.size(); i++) {
                if (manager.m_todo.items[i].id == todoId) {
                    idx = static_cast<int>(i);
                    initial = manager.m_todo.items[i].text;
                    break;
                }
            }
            if (idx < 0) return;
            RECT row = manager.m_todo.RowRect(wr, idx, dpi);
            RECT chk = TodoWidgetState::RowCheckRect(row, dpi);
            editRc = {chk.right + ScaleDpi(6, dpi), row.top + ScaleDpi(2, dpi),
                      row.right - ScaleDpi(6, dpi), row.bottom - ScaleDpi(2, dpi)};
        } else {
            int vis = manager.m_todo.MaxVisibleRows(wr, dpi);
            int rowIdx = std::min(static_cast<int>(manager.m_todo.items.size()),
                                  std::max(0, vis - 1));
            RECT row = manager.m_todo.RowRect(wr, rowIdx, dpi);
            editRc = {row.left + ScaleDpi(4, dpi), row.top + ScaleDpi(2, dpi),
                      row.right - ScaleDpi(4, dpi), row.bottom - ScaleDpi(2, dpi)};
        }

        bool lightBg = manager.m_todo.showBackground &&
                       IsLightColor(manager.m_todo.bgColor);
        m_editBgColor = lightBg ? RGB(246, 248, 251) : RGB(24, 27, 34);
        m_editTextColor = lightBg ? RGB(18, 20, 24) : RGB(245, 247, 250);
        DeleteEditResources();
        m_editBrush = CreateSolidBrush(m_editBgColor);
        m_editFont =
            (mode == 3)
                ? CreateCustomFont(-MulDiv(27, dpi, 144), FW_BOLD,
                                   manager.m_todo.fontFamily, false, false)
                : CreateCustomFont(-MulDiv(12, dpi, 72), FW_BOLD,
                                   manager.m_todo.fontFamily, false, false);

        HWND edit = CreateWindowExW(
            0, L"EDIT", initial.c_str(),
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL | ES_LEFT,
            editRc.left, editRc.top,
            std::max(60, static_cast<int>(editRc.right - editRc.left)),
            std::max(20, static_cast<int>(editRc.bottom - editRc.top)),
            listView, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!edit) {
            DeleteEditResources();
            return;
        }
        if (m_editFont) {
            SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(m_editFont),
                         TRUE);
        }
        SendMessageW(edit, EM_SETLIMITTEXT, 120, 0);
        m_editHwnd = edit;
        m_editTodoMode = mode;
        m_editTodoId = todoId;
        if (mode == 2) manager.m_editingTodoId = todoId;
        SetWindowSubclass(edit, EditSubclassProc, kEditSubclassId,
                          reinterpret_cast<DWORD_PTR>(this));
        InvalidateDesktopRect(listView, &wr);
        SetFocus(edit);
        if (mode == 2 || mode == 3) {
            SendMessageW(edit, EM_SETSEL, 0, -1);
        }
    }

    void BeginRename(HWND listView,
                     DesktopGroupManager& manager,
                     const std::wstring& groupId,
                     bool selectAll = true) {
        CancelOrCloseEdit(true, manager);

        DesktopGroup* g = manager.FindById(groupId);
        if (!g || !listView || !IsWindow(listView)) {
            return;
        }

        int dpi = GetWindowDpiSafe(listView);
        RECT titleRect = g->TitleRect(dpi);
        int editH = std::max(ScaleDpi(22, dpi),
                             static_cast<int>(titleRect.bottom - titleRect.top) -
                                 ScaleDpi(8, dpi));
        int editY = titleRect.top +
                    ((titleRect.bottom - titleRect.top) - editH) / 2;
        int editW = std::max(ScaleDpi(80, dpi),
                             static_cast<int>(titleRect.right - titleRect.left));

        bool lightBg = IsLightColor(g->bgColor);
        m_editBgColor = lightBg ? RGB(246, 248, 251) : RGB(24, 27, 34);
        m_editTextColor = lightBg ? RGB(18, 20, 24) : RGB(245, 247, 250);
        DeleteEditResources();
        m_editBrush = CreateSolidBrush(m_editBgColor);
        m_editFont = CreateCustomFont(-MulDiv(10, dpi, 72), FW_MEDIUM,
                                      g->fontFamily, false, false);

        HWND edit = CreateWindowExW(
            0, L"EDIT", g->name.c_str(),
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL | ES_LEFT,
            titleRect.left, editY, editW, editH, listView, nullptr,
            GetModuleHandleW(nullptr), nullptr);
        if (!edit) {
            DeleteEditResources();
            return;
        }

        if (m_editFont) {
            SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(m_editFont),
                         TRUE);
        }
        SendMessageW(edit, EM_SETLIMITTEXT, 80, 0);

        m_editHwnd = edit;
        m_editGroupId = groupId;
        manager.m_editingGroupId = groupId;

        SetWindowSubclass(edit, EditSubclassProc, kEditSubclassId,
                          reinterpret_cast<DWORD_PTR>(this));

        InvalidateDesktopRect(listView, &g->effectiveRect);
        SetFocus(edit);
        if (selectAll) {
            SendMessageW(edit, EM_SETSEL, 0, -1);
        }
    }

    HBRUSH HandleCtlColorEdit(HDC hdc, HWND hControl) const {
        if (!m_editHwnd || hControl != m_editHwnd || !m_editBrush) {
            return nullptr;
        }
        SetTextColor(hdc, m_editTextColor);
        SetBkColor(hdc, m_editBgColor);
        return m_editBrush;
    }

    void ShowGroupContextMenu(HWND listView,
                              DesktopGroupManager& manager,
                              GroupRenderer& renderer,
                              const std::wstring& groupId,
                              POINT screenPt);

    void ShowPlusContextMenu(HWND listView,
                             DesktopGroupManager& manager,
                             POINT screenPt);

    void ShowClockContextMenu(HWND listView,
                              DesktopGroupManager& manager,
                              POINT screenPt);

    void ShowStatsContextMenu(HWND listView,
                              DesktopGroupManager& manager,
                              POINT screenPt);

    void ShowTodoContextMenu(HWND listView,
                             DesktopGroupManager& manager,
                             POINT screenPt,
                             int rowIdx);

    void ShowFocusContextMenu(HWND listView,
                              DesktopGroupManager& manager,
                              POINT screenPt);

    void Cleanup() {
        if (m_editHwnd && IsWindow(m_editHwnd)) {
            DestroyWindow(m_editHwnd);
        }
        m_editHwnd = nullptr;
        m_editGroupId.clear();
        m_editTodoMode = 0;
        m_editTodoId.clear();
        m_closingEdit = false;
        DeleteEditResources();
    }

private:
    static constexpr UINT_PTR kEditSubclassId = 0x57484B69;

    enum MenuCmd : UINT {
        kCmdRename = 1001,
        kCmdOrganize = 1002,
        kCmdAutoFit = 1003,
        kCmdDelete = 1004,
        kCmdNewGroup = 1005,
        kCmdRefreshAll = 1006,
        kCmdOrganizeAll = 1007,
        kCmdToggleLock = 1008,
        kCmdToggleAutoLayout = 1009,
        kCmdColorCustom = 1010,
        kCmdSortByName = 1011,
        kCmdClearName = 1012,
        kCmdCenterH = 1020,
        kCmdCenterV = 1021,
        kCmdCenterBoth = 1022,
        kCmdAlignLeft = 1023,
        kCmdAlignRight = 1024,
        kCmdAlignTop = 1025,
        kCmdAlignBottom = 1026,
        kCmdDistributeH = 1027,
        kCmdDistributeV = 1028,
        kCmdMatchSize = 1029,
        kCmdCenterAll = 1030,
        kCmdToggleClock = 1031,
        kCmdToggleStats = 1032,
        kCmdToggleFocus = 1033,
        kCmdToggleTodo = 1034,
        kCmdOpenPomodoro = 1035,
        kCmdToggleTaskbarAutoHide = 1036,
        kCmdClockStyleBase = 1040,
        kCmdClockSizeBase = 1045,
        kCmdClock24h = 1050,
        kCmdClockSeconds = 1051,
        kCmdClockDate = 1052,
        kCmdClockLock = 1053,
        kCmdClockHide = 1054,
        kCmdClockAlignBase = 1060,
        kCmdClockThemeBase = 1070,
        kCmdClockThemeCustom = 1079,
        kCmdClockOpacityBase = 1080,
        kCmdClockToggleBg = 1090,
        kCmdClockToggleShadow = 1091,
        kCmdClockScaleUp = 1092,
        kCmdClockScaleDown = 1093,
        kCmdClockFontCustom = 1094,
        kCmdClockReset = 1095,
        kCmdClockTextColorAuto = 1096,
        kCmdClockTextColorCustom = 1097,
        kCmdClockAccentCustom = 1098,
        kCmdClockDateColorAuto = 1099,
        kCmdClockDateColorCustom = 1199,
        kCmdClockDateColorMatch = 1198,
        kCmdClockScalePresetBase = 1400,
        kCmdClockFontPresetBase = 1420,
        kCmdClockWeightBase = 1440,
        kCmdClockRadiusBase = 1460,
        kCmdClockTextColorBase = 1480,
        kCmdClockAccentBase = 1500,
        kCmdTaskbarStyleBase = 1520,
        kCmdTaskbarWidthBase = 1530,
        kCmdTaskbarLiftBase = 1540,
        kCmdGroupFontDefault = 1550,
        kCmdGroupFontPresetBase = 1551,
        kCmdGroupFontCustom = 1560,
        kCmdFontEverywhere = 1570,
        kCmdFontResetAll = 1571,
        kCmdColorPresetBase = 1100,
        kCmdOpacityPresetBase = 1200,
        kCmdRadiusPresetBase = 1300,
    };

    void DeleteEditResources() {
        if (m_editBrush) {
            DeleteObject(m_editBrush);
            m_editBrush = nullptr;
        }
        if (m_editFont) {
            DeleteObject(m_editFont);
            m_editFont = nullptr;
        }
    }

    static LRESULT CALLBACK EditSubclassProc(HWND hWnd,
                                             UINT uMsg,
                                             WPARAM wParam,
                                             LPARAM lParam,
                                             UINT_PTR uIdSubclass,
                                             DWORD_PTR dwRefData);

    HWND m_editHwnd = nullptr;
    std::wstring m_editGroupId;
    int m_editTodoMode = 0;
    std::wstring m_editTodoId;
    bool m_closingEdit = false;
    bool m_modalOpen = false;
    HBRUSH m_editBrush = nullptr;
    HFONT m_editFont = nullptr;
    COLORREF m_editBgColor = RGB(24, 27, 34);
    COLORREF m_editTextColor = RGB(245, 247, 250);
};

static void OpenPomodoroFullscreen(HWND listView);

// ---------------------------------------------------------------------------
// GroupDragHandler (move/resize groups + desktop/external OLE drop tracking)
// ---------------------------------------------------------------------------

class GroupDragHandler {
public:
    bool IsActive() const { return m_mode != Mode::None; }
    bool IsOleDragOrSettleActive() const {
        return m_internalDragActive || m_externalDragActive || m_pendingDrop;
    }
    bool IsPendingOrSwallowingUp() const {
        return m_swallowNextLButtonUp || m_swallowNextRButtonUp;
    }

    bool ConsumeSwallowRButtonUp() {
        if (m_swallowNextRButtonUp) {
            m_swallowNextRButtonUp = false;
            return true;
        }
        return false;
    }

    bool ConsumeSwallowContextMenu() {
        if (m_swallowNextContextMenu) {
            m_swallowNextContextMenu = false;
            return true;
        }
        return false;
    }

    void Reset(HWND listView, DesktopGroupManager& manager) {
        if (m_mode != Mode::None && GetCapture() == listView) {
            m_mode = Mode::None;
            ReleaseCapture();
        }
        m_mode = Mode::None;
        m_activeGroupId.clear();
        m_dragTargets.clear();
        m_swallowNextLButtonUp = false;
        m_swallowNextRButtonUp = false;
        m_swallowNextContextMenu = false;
        m_createRenamePending = false;
        m_createRenameGroupId.clear();
        manager.m_activeDragGroupIds.clear();
        manager.m_dropHighlightGroupId.clear();
        manager.m_activeGuides.clear();
        manager.m_dyingGuides.clear();
        manager.m_dyingVisuals.clear();
        manager.m_animDisplayRects.clear();
        manager.m_spawnAlpha.clear();
        manager.m_hoverAnims.clear();
        manager.m_clockDragging = false;
        manager.m_clockResizing = false;
        manager.m_clockHovered = false;
        manager.m_clockHoverPart = ClockHitPart::None;
        manager.m_hoveredWidget = WidgetKind::None;
        manager.m_hoveredWidgetPart = ClockHitPart::None;
        manager.m_draggingWidget = WidgetKind::None;
        manager.m_resizingWidget = false;
        manager.m_focusPlayHovered = false;
        manager.m_todoAddHovered = false;
        manager.m_todoHoverRow = -1;
        manager.m_todoHoverDelete = false;
        manager.m_hasClockAnimRect = false;
        m_clockAnimActive = false;
        m_clockResizePart = ClockHitPart::None;
        m_activeWidget = WidgetKind::None;
        m_groupAnims.clear();
        m_iconAnims.clear();
        m_animTimerRunning = false;
        m_internalDragActive = false;
        m_draggedItems.clear();
        m_externalDragActive = false;
        m_preDropParsingNames.clear();
        m_pendingDrop = false;
        if (listView && IsWindow(listView)) {
            KillTimer(listView, kDropSettleTimerId);
            KillTimer(listView, kDragHighlightTimerId);
            KillTimer(listView, kLayoutEnforceTimerId);
            KillTimer(listView, kAnimTimerId);
        }
    }

    // ---- Lightweight 60fps ease-out animation engine ----

    void EnsureAnimTimer(HWND listView) {
        if (!m_animTimerRunning && listView && IsWindow(listView)) {
            SetTimer(listView, kAnimTimerId, kAnimFrameMs, nullptr);
            m_animTimerRunning = true;
        }
    }

    void QueueSpawnPop(HWND listView,
                       DesktopGroupManager& manager,
                       const std::wstring& groupId) {
        if (!AnimationsEnabled() || !listView) {
            return;
        }
        const DesktopGroup* g = manager.FindById(groupId);
        if (!g) {
            return;
        }
        RECT to = g->effectiveRect;
        int w = to.right - to.left;
        int h = to.bottom - to.top;
        int sw = std::max(16, static_cast<int>(w * 0.92f));
        int sh = std::max(16, static_cast<int>(h * 0.92f));
        int cx = (to.left + to.right) / 2;
        int cy = (to.top + to.bottom) / 2;
        RECT from = {cx - sw / 2, cy - sh / 2, cx - sw / 2 + sw,
                     cy - sh / 2 + sh};
        GroupRectAnim a;
        a.groupId = groupId;
        a.from = from;
        a.to = to;
        a.startTick = GetTickCount();
        a.durationMs = kAnimSpawnMs;
        a.isSpawnPop = true;
        QueueGroupRectAnim(listView, manager, a);
        manager.m_spawnAlpha[groupId] = 0.0f;
    }

    void QueueGroupRectAnim(HWND listView,
                            DesktopGroupManager& manager,
                            const GroupRectAnim& anim) {
        if (!AnimationsEnabled() || !listView) {
            return;
        }
        for (auto& existing : m_groupAnims) {
            if (existing.groupId == anim.groupId) {
                existing = anim;
                manager.m_animDisplayRects[anim.groupId] = anim.from;
                EnsureAnimTimer(listView);
                return;
            }
        }
        m_groupAnims.push_back(anim);
        manager.m_animDisplayRects[anim.groupId] = anim.from;
        EnsureAnimTimer(listView);
    }

    void QueueIconPosAnims(HWND listView,
                           const std::vector<IconPosAnim>& anims) {
        if (anims.empty() || !AnimationsEnabled() || !listView) {
            return;
        }
        for (const auto& na : anims) {
            bool replaced = false;
            for (auto& existing : m_iconAnims) {
                if (existing.lvIndex == na.lvIndex) {
                    existing = na;
                    replaced = true;
                    break;
                }
            }
            if (!replaced) {
                m_iconAnims.push_back(na);
            }
        }
        EnsureAnimTimer(listView);
    }

    void QueueClockRectAnim(HWND listView,
                            DesktopGroupManager& manager,
                            const RECT& from,
                            const RECT& to) {
        if (!AnimationsEnabled() || !listView) {
            manager.m_hasClockAnimRect = false;
            m_clockAnimActive = false;
            return;
        }
        m_clockAnimActive = true;
        m_clockAnimFrom = from;
        m_clockAnimTo = to;
        m_clockAnimStart = GetTickCount();
        manager.m_hasClockAnimRect = true;
        manager.m_clockAnimRect = from;
        EnsureAnimTimer(listView);
    }

    void MoveGuidesToDying(DesktopGroupManager& manager) {
        if (manager.m_activeGuides.empty()) {
            return;
        }
        if (AnimationsEnabled()) {
            DWORD now = GetTickCount();
            for (const auto& sg : manager.m_activeGuides) {
                manager.m_dyingGuides.push_back({sg, now, kGuideFadeMs});
            }
        }
        manager.m_activeGuides.clear();
    }

    void StartHoverAnim(HWND listView,
                        DesktopGroupManager& manager,
                        const std::wstring& groupId,
                        float target) {
        if (groupId.empty()) {
            return;
        }
        if (!AnimationsEnabled()) {
            if (target <= 0.001f) {
                manager.m_hoverAnims.erase(groupId);
            } else {
                HoverAnimState st;
                st.value = st.from = st.to = target;
                manager.m_hoverAnims[groupId] = st;
            }
            if (const DesktopGroup* g = manager.FindById(groupId)) {
                InvalidateDesktopRect(listView, &g->effectiveRect);
            }
            return;
        }
        HoverAnimState& st = manager.m_hoverAnims[groupId];
        if (fabsf(st.to - target) < 0.01f) {
            return;
        }
        st.from = st.value;
        st.to = target;
        st.startTick = GetTickCount();
        EnsureAnimTimer(listView);
    }

    void OnAnimTimer(HWND listView, DesktopGroupManager& manager) {
        if (!listView || !IsWindow(listView)) {
            m_animTimerRunning = false;
            return;
        }
        DWORD now = GetTickCount();
        bool anyActive = false;
        RECT dirty = {};
        bool hasDirty = false;
        auto addDirty = [&](const RECT& r) {
            RECT inf = r;
            InflateRect(&inf, 22, 22);
            if (!hasDirty) {
                dirty = inf;
                hasDirty = true;
            } else {
                UnionRect(&dirty, &dirty, &inf);
            }
        };

        // 1. Group rect animations (gentle spring spawn-pop, quintic center/align glides).
        for (auto it = m_groupAnims.begin(); it != m_groupAnims.end();) {
            float rawT = it->durationMs > 0
                             ? static_cast<float>(now - it->startTick) /
                                   static_cast<float>(it->durationMs)
                             : 1.0f;
            float e = it->isSpawnPop ? EaseOutBackSubtle(rawT)
                                     : EaseOutQuint(rawT);
            if (const DesktopGroup* g = manager.FindById(it->groupId)) {
                addDirty(manager.GetDisplayRect(*g));
            }
            if (rawT >= 1.0f) {
                manager.m_animDisplayRects.erase(it->groupId);
                manager.m_spawnAlpha.erase(it->groupId);
                if (const DesktopGroup* g = manager.FindById(it->groupId)) {
                    addDirty(g->effectiveRect);
                }
                it = m_groupAnims.erase(it);
            } else {
                RECT cur = LerpRect(it->from, it->to, e);
                manager.m_animDisplayRects[it->groupId] = cur;
                if (it->isSpawnPop) {
                    manager.m_spawnAlpha[it->groupId] = EaseOutCubic(rawT);
                }
                addDirty(cur);
                anyActive = true;
                ++it;
            }
        }

        // 1b. Clock widget glide animation.
        if (m_clockAnimActive) {
            float rawT = static_cast<float>(now - m_clockAnimStart) /
                         static_cast<float>(kAnimMoveMs);
            addDirty(manager.m_clockAnimRect);
            if (rawT >= 1.0f) {
                m_clockAnimActive = false;
                manager.m_hasClockAnimRect = false;
                addDirty(m_clockAnimTo);
            } else {
                manager.m_clockAnimRect = LerpRect(m_clockAnimFrom,
                                                   m_clockAnimTo,
                                                   EaseOutQuint(rawT));
                addDirty(manager.m_clockAnimRect);
                anyActive = true;
            }
        }

        // 1c. Smoothly fading magnetic snap guides.
        for (auto it = manager.m_dyingGuides.begin();
             it != manager.m_dyingGuides.end();) {
            float rawT = it->durationMs > 0
                             ? static_cast<float>(now - it->startTick) /
                                   static_cast<float>(it->durationMs)
                             : 1.0f;
            const SnapGuide& sg = it->guide;
            addDirty(sg.vertical
                         ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                         : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3});
            if (rawT >= 1.0f) {
                it = manager.m_dyingGuides.erase(it);
            } else {
                anyActive = true;
                ++it;
            }
        }

        // 2. Icon position animations (silky quintic glide on resize/drop/sort/center).
        if (!IsListViewAutoArrange(listView)) {
            int lvCount = ListView_GetItemCount(listView);
            for (auto it = m_iconAnims.begin(); it != m_iconAnims.end();) {
                if (it->lvIndex < 0 || it->lvIndex >= lvCount) {
                    it = m_iconAnims.erase(it);
                    continue;
                }
                float rawT = it->durationMs > 0
                                 ? static_cast<float>(now - it->startTick) /
                                       static_cast<float>(it->durationMs)
                                 : 1.0f;
                float e = EaseOutQuint(rawT);
                int x = (rawT >= 1.0f) ? it->to.x
                                       : LerpInt(it->from.x, it->to.x, e);
                int y = (rawT >= 1.0f) ? it->to.y
                                       : LerpInt(it->from.y, it->to.y, e);
                ListView_SetItemPosition32(listView, it->lvIndex, x, y);
                if (rawT >= 1.0f) {
                    it = m_iconAnims.erase(it);
                } else {
                    anyActive = true;
                    ++it;
                }
            }
        } else {
            m_iconAnims.clear();
        }

        // 3. Dying group fade-outs.
        for (auto it = manager.m_dyingVisuals.begin();
             it != manager.m_dyingVisuals.end();) {
            float rawT = it->durationMs > 0
                             ? static_cast<float>(now - it->startTick) /
                                   static_cast<float>(it->durationMs)
                             : 1.0f;
            addDirty(it->snapshot.effectiveRect);
            if (rawT >= 1.0f) {
                it = manager.m_dyingVisuals.erase(it);
            } else {
                anyActive = true;
                ++it;
            }
        }

        // 4. Smooth hover alpha ramps.
        for (auto it = manager.m_hoverAnims.begin();
             it != manager.m_hoverAnims.end();) {
            HoverAnimState& st = it->second;
            if (fabsf(st.value - st.to) > 0.005f) {
                float rawT = static_cast<float>(now - st.startTick) /
                             static_cast<float>(kAnimHoverMs);
                float e = EaseOutCubic(rawT);
                st.value = (rawT >= 1.0f)
                               ? st.to
                               : st.from + (st.to - st.from) * e;
                if (const DesktopGroup* g = manager.FindById(it->first)) {
                    addDirty(g->effectiveRect);
                }
                if (rawT < 1.0f) {
                    anyActive = true;
                }
            }
            if (st.to <= 0.001f && st.value <= 0.005f) {
                it = manager.m_hoverAnims.erase(it);
            } else {
                ++it;
            }
        }

        if (hasDirty) {
            InvalidateDesktopRect(listView, &dirty);
        }
        if (!anyActive) {
            KillTimer(listView, kAnimTimerId);
            m_animTimerRunning = false;
        }
    }

    // ---- Magnetic snapping (work-area center, margins, sibling groups) ----

    void ComputeMagneticSnap(HWND listView,
                             const DesktopGroupManager& manager,
                             const RECT& rawBounds,
                             const std::unordered_set<std::wstring>& excludeIds,
                             int dpi,
                             int* outSnapDx,
                             int* outSnapDy,
                             std::vector<SnapGuide>* outGuides) const {
        *outSnapDx = 0;
        *outSnapDy = 0;
        outGuides->clear();

        if (GetKeyState(VK_MENU) & 0x8000) {
            return;  // Hold Alt to temporarily bypass magnetic snapping.
        }

        int thresh = ScaleDpi(kSnapThreshold96, dpi);
        int gap = ScaleDpi(kSnapGap96, dpi);
        int margin = ScaleDpi(kScreenMargin96, dpi);

        RECT wa = manager.GetPrimaryWorkAreaInClient(listView);
        int waCx = (wa.left + wa.right) / 2;
        int waCy = (wa.top + wa.bottom) / 2;

        int dragW = rawBounds.right - rawBounds.left;
        int dragH = rawBounds.bottom - rawBounds.top;
        int dragCx = rawBounds.left + dragW / 2;
        int dragCy = rawBounds.top + dragH / 2;

        int bestDistX = thresh + 1;
        SnapGuide bestGuideX = {};
        bool hasX = false;

        auto trySnapX = [&](int dragAnchor,
                            int targetX,
                            int gStart,
                            int gEnd,
                            bool isCenter) {
            int delta = targetX - dragAnchor;
            int dist = abs(delta);
            if (dist <= thresh && dist < bestDistX) {
                bestDistX = dist;
                *outSnapDx = delta;
                bestGuideX = {true, targetX, gStart, gEnd, isCenter};
                hasX = true;
            }
        };

        int bestDistY = thresh + 1;
        SnapGuide bestGuideY = {};
        bool hasY = false;

        auto trySnapY = [&](int dragAnchor,
                            int targetY,
                            int gStart,
                            int gEnd,
                            bool isCenter) {
            int delta = targetY - dragAnchor;
            int dist = abs(delta);
            if (dist <= thresh && dist < bestDistY) {
                bestDistY = dist;
                *outSnapDy = delta;
                bestGuideY = {false, targetY, gStart, gEnd, isCenter};
                hasY = true;
            }
        };

        // 1. Primary screen work-area exact center lines (strongest magnetic feel).
        trySnapX(dragCx, waCx, wa.top, wa.bottom, true);
        trySnapY(dragCy, waCy, wa.left, wa.right, true);

        // 2. Clean outer screen margins.
        trySnapX(rawBounds.left, wa.left + margin, wa.top, wa.bottom, false);
        trySnapX(rawBounds.right, wa.right - margin, wa.top, wa.bottom, false);
        trySnapY(rawBounds.top, wa.top + margin, wa.left, wa.right, false);
        trySnapY(rawBounds.bottom, wa.bottom - margin, wa.left, wa.right, false);

        // 3. Other groups' edges, centers, and uniform gap spacing.
        for (const auto& og : manager.Groups()) {
            if (excludeIds.count(og.id)) {
                continue;
            }
            const RECT& o = og.effectiveRect;
            int oCx = (o.left + o.right) / 2;
            int oCy = (o.top + o.bottom) / 2;
            int spanTop = std::min(static_cast<int>(rawBounds.top),
                                   static_cast<int>(o.top));
            int spanBot = std::max(static_cast<int>(rawBounds.bottom),
                                   static_cast<int>(o.bottom));
            int spanLeft = std::min(static_cast<int>(rawBounds.left),
                                    static_cast<int>(o.left));
            int spanRight = std::max(static_cast<int>(rawBounds.right),
                                     static_cast<int>(o.right));

            trySnapX(rawBounds.left, o.left, spanTop, spanBot, false);
            trySnapX(rawBounds.right, o.right, spanTop, spanBot, false);
            trySnapX(dragCx, oCx, spanTop, spanBot, false);
            trySnapX(rawBounds.left, o.right + gap, spanTop, spanBot, false);
            trySnapX(rawBounds.right, o.left - gap, spanTop, spanBot, false);

            trySnapY(rawBounds.top, o.top, spanLeft, spanRight, false);
            trySnapY(rawBounds.bottom, o.bottom, spanLeft, spanRight, false);
            trySnapY(dragCy, oCy, spanLeft, spanRight, false);
            trySnapY(rawBounds.top, o.bottom + gap, spanLeft, spanRight, false);
            trySnapY(rawBounds.bottom, o.top - gap, spanLeft, spanRight, false);
        }

        if (hasX) {
            outGuides->push_back(bestGuideX);
        }
        if (hasY) {
            outGuides->push_back(bestGuideY);
        }
    }

    // Returns true if the message was consumed.
    bool OnMouseMoveHover(HWND listView,
                          POINT clientPt,
                          DesktopGroupManager& manager) {
        if (m_mode != Mode::None) {
            return false;
        }

        int dpi = GetWindowDpiSafe(listView);
        bool prevPlus = manager.m_plusButtonHovered;
        std::wstring prevGroup = manager.m_hoveredGroupId;
        GroupHitPart prevPart = manager.m_hoveredPart;

        bool prevClock = manager.m_clockHovered;
        ClockHitPart prevClockPart = manager.m_clockHoverPart;
        WidgetKind prevWidget = manager.m_hoveredWidget;
        ClockHitPart prevWidgetPart = manager.m_hoveredWidgetPart;
        bool prevFocusPlay = manager.m_focusPlayHovered;
        bool prevTodoAdd = manager.m_todoAddHovered;
        int prevTodoRow = manager.m_todoHoverRow;
        bool prevTodoDel = manager.m_todoHoverDelete;

        bool newPlus = false;
        if (g_settings.show_plus_button) {
            RECT plusRect = manager.GetPlusButtonRect(listView, dpi);
            newPlus = PtInRect(&plusRect, clientPt) != FALSE;
        }

        WidgetKind newWidget = WidgetKind::None;
        ClockHitPart newWidgetPart = ClockHitPart::None;
        bool newFocusPlay = false;
        bool newTodoAdd = false;
        int newTodoRow = -1;
        bool newTodoDel = false;
        if (!newPlus) {
            const WidgetKind order[3] = {WidgetKind::Todo, WidgetKind::Focus,
                                         WidgetKind::Stats};
            for (WidgetKind wk : order) {
                if (!manager.IsWidgetEnabled(wk)) continue;
                RECT wr = manager.GetWidgetRect(wk, listView, dpi);
                ClockHitPart hp =
                    HitTestClock(wr, clientPt, dpi, manager.IsWidgetLocked(wk));
                if (hp != ClockHitPart::None) {
                    newWidget = wk;
                    newWidgetPart = hp;
                    if (wk == WidgetKind::Focus) {
                        RECT pr = FocusWidgetState::PlayButtonRect(
                            wr, dpi, manager.m_focus.SizeScale());
                        newFocusPlay = PtInRect(&pr, clientPt) != FALSE;
                    } else if (wk == WidgetKind::Todo) {
                        RECT ar = TodoWidgetState::AddButtonRect(wr, dpi);
                        newTodoAdd = PtInRect(&ar, clientPt) != FALSE;
                        if (!newTodoAdd) {
                            int vis = std::min(
                                manager.m_todo.MaxVisibleRows(wr, dpi),
                                static_cast<int>(manager.m_todo.items.size()));
                            for (int i = 0; i < vis; i++) {
                                RECT rr = manager.m_todo.RowRect(wr, i, dpi);
                                if (PtInRect(&rr, clientPt)) {
                                    newTodoRow = i;
                                    RECT dr = TodoWidgetState::RowDeleteRect(
                                        rr, dpi);
                                    newTodoDel =
                                        PtInRect(&dr, clientPt) != FALSE;
                                    break;
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }

        bool newClock = false;
        ClockHitPart newClockPart = ClockHitPart::None;
        if (!newPlus && newWidget == WidgetKind::None &&
            manager.m_clock.enabled) {
            RECT cr = manager.GetClockRect(listView, dpi);
            newClockPart =
                HitTestClock(cr, clientPt, dpi, manager.m_clock.locked);
            newClock = (newClockPart != ClockHitPart::None);
        }

        std::wstring newGroup;
        GroupHitPart newPart = GroupHitPart::None;
        if (!newPlus && newWidget == WidgetKind::None && !newClock) {
            if (const DesktopGroup* g = manager.HitTestTopGroup(
                    clientPt, dpi, listView, &newPart)) {
                newGroup = g->id;
            }
        }

        manager.m_plusButtonHovered = newPlus;
        manager.m_hoveredWidget = newWidget;
        manager.m_hoveredWidgetPart = newWidgetPart;
        manager.m_focusPlayHovered = newFocusPlay;
        manager.m_todoAddHovered = newTodoAdd;
        manager.m_todoHoverRow = newTodoRow;
        manager.m_todoHoverDelete = newTodoDel;
        manager.m_clockHovered = newClock;
        manager.m_clockHoverPart = newClockPart;
        manager.m_hoveredGroupId = newGroup;
        manager.m_hoveredPart = newPart;

        if (prevWidget != newWidget || prevWidgetPart != newWidgetPart ||
            prevFocusPlay != newFocusPlay || prevTodoAdd != newTodoAdd ||
            prevTodoRow != newTodoRow || prevTodoDel != newTodoDel) {
            if (prevWidget != WidgetKind::None) {
                RECT wr = manager.GetWidgetRect(prevWidget, listView, dpi);
                InflateRect(&wr, ScaleDpi(14, dpi), ScaleDpi(14, dpi));
                InvalidateDesktopRect(listView, &wr);
            }
            if (newWidget != WidgetKind::None && newWidget != prevWidget) {
                RECT wr = manager.GetWidgetRect(newWidget, listView, dpi);
                InflateRect(&wr, ScaleDpi(14, dpi), ScaleDpi(14, dpi));
                InvalidateDesktopRect(listView, &wr);
            }
        }

        if (prevClock != newClock || prevClockPart != newClockPart) {
            RECT cr = manager.GetClockRect(listView, dpi);
            InflateRect(&cr, ScaleDpi(14, dpi), ScaleDpi(14, dpi));
            InvalidateDesktopRect(listView, &cr);
        }

        if (prevPlus != newPlus) {
            RECT plusRect = manager.GetPlusButtonRect(listView, dpi);
            RECT area = plusRect;
            InflateRect(&area, ScaleDpi(130, dpi), ScaleDpi(10, dpi));
            InvalidateDesktopRect(listView, &area);
        }
        if (prevGroup != newGroup || prevPart != newPart) {
            if (!prevGroup.empty() && prevGroup != newGroup) {
                StartHoverAnim(listView, manager, prevGroup, 0.0f);
            }
            if (!newGroup.empty()) {
                StartHoverAnim(listView, manager, newGroup, 1.0f);
            }
            if (!prevGroup.empty()) {
                if (const DesktopGroup* pg = manager.FindById(prevGroup)) {
                    InvalidateDesktopRect(listView, &pg->effectiveRect);
                }
            }
            if (!newGroup.empty()) {
                if (const DesktopGroup* ng = manager.FindById(newGroup)) {
                    InvalidateDesktopRect(listView, &ng->effectiveRect);
                }
            }
        }
        return false;
    }

    void OnMouseLeave(HWND listView, DesktopGroupManager& manager) {
        if (m_mode != Mode::None) {
            return;
        }
        int dpi = GetWindowDpiSafe(listView);
        if (manager.m_plusButtonHovered) {
            manager.m_plusButtonHovered = false;
            RECT area = manager.GetPlusButtonRect(listView, dpi);
            InflateRect(&area, ScaleDpi(130, dpi), ScaleDpi(10, dpi));
            InvalidateDesktopRect(listView, &area);
        }
        if (manager.m_hoveredWidget != WidgetKind::None) {
            RECT wr = manager.GetWidgetRect(manager.m_hoveredWidget, listView,
                                            dpi);
            manager.m_hoveredWidget = WidgetKind::None;
            manager.m_hoveredWidgetPart = ClockHitPart::None;
            manager.m_focusPlayHovered = false;
            manager.m_todoAddHovered = false;
            manager.m_todoHoverRow = -1;
            manager.m_todoHoverDelete = false;
            InflateRect(&wr, ScaleDpi(14, dpi), ScaleDpi(14, dpi));
            InvalidateDesktopRect(listView, &wr);
        }
        if (manager.m_clockHovered) {
            manager.m_clockHovered = false;
            manager.m_clockHoverPart = ClockHitPart::None;
            RECT cr = manager.GetClockRect(listView, dpi);
            InflateRect(&cr, ScaleDpi(14, dpi), ScaleDpi(14, dpi));
            InvalidateDesktopRect(listView, &cr);
        }
        if (!manager.m_hoveredGroupId.empty()) {
            std::wstring prevId = std::move(manager.m_hoveredGroupId);
            manager.m_hoveredGroupId.clear();
            manager.m_hoveredPart = GroupHitPart::None;
            StartHoverAnim(listView, manager, prevId, 0.0f);
            if (const DesktopGroup* pg = manager.FindById(prevId)) {
                InvalidateDesktopRect(listView, &pg->effectiveRect);
            }
        }
    }

    static LPCWSTR ClockPartCursorId(ClockHitPart part) {
        switch (part) {
            case ClockHitPart::ResizeCornerTL:
            case ClockHitPart::ResizeCornerBR:
                return IDC_SIZENWSE;
            case ClockHitPart::ResizeCornerTR:
            case ClockHitPart::ResizeCornerBL:
                return IDC_SIZENESW;
            case ClockHitPart::ResizeLeft:
            case ClockHitPart::ResizeRight:
                return IDC_SIZEWE;
            case ClockHitPart::ResizeTop:
            case ClockHitPart::ResizeBottom:
                return IDC_SIZENS;
            case ClockHitPart::Body:
            default:
                return IDC_SIZEALL;
        }
    }

    bool OnSetCursor(HWND listView,
                     const DesktopGroupManager& manager) const {
        if (m_mode == Mode::Moving || m_mode == Mode::MovingClock ||
            m_mode == Mode::MovingWidget) {
            SetCursor(LoadCursorW(nullptr, IDC_SIZEALL));
            return true;
        }
        if (m_mode == Mode::ResizingClock || m_mode == Mode::ResizingWidget) {
            SetCursor(LoadCursorW(nullptr, ClockPartCursorId(m_clockResizePart)));
            return true;
        }
        if (m_mode == Mode::ResizingCorner) {
            SetCursor(LoadCursorW(nullptr, IDC_SIZENWSE));
            return true;
        }
        if (m_mode == Mode::ResizingRight) {
            SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
            return true;
        }
        if (m_mode == Mode::ResizingBottom) {
            SetCursor(LoadCursorW(nullptr, IDC_SIZENS));
            return true;
        }

        POINT pt = {};
        if (!GetCursorPos(&pt)) {
            return false;
        }
        MapWindowPoints(nullptr, listView, &pt, 1);
        int dpi = GetWindowDpiSafe(listView);

        if (g_settings.show_plus_button) {
            RECT plusRect = manager.GetPlusButtonRect(listView, dpi);
            if (PtInRect(&plusRect, pt)) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return true;
            }
        }

        if (manager.m_clock.enabled && !manager.m_clock.locked) {
            RECT cr = manager.GetClockRect(listView, dpi);
            ClockHitPart cp = HitTestClock(cr, pt, dpi, false);
            if (cp != ClockHitPart::None) {
                SetCursor(LoadCursorW(nullptr, ClockPartCursorId(cp)));
                return true;
            }
        }
        {
            const WidgetKind order[3] = {WidgetKind::Todo, WidgetKind::Focus,
                                         WidgetKind::Stats};
            for (WidgetKind wk : order) {
                if (!manager.IsWidgetEnabled(wk)) continue;
                RECT wr = manager.GetWidgetRect(wk, listView, dpi);
                if (!PtInRect(&wr, pt)) continue;
                if (wk == WidgetKind::Focus) {
                    RECT pr = FocusWidgetState::PlayButtonRect(
                        wr, dpi, manager.m_focus.SizeScale());
                    if (PtInRect(&pr, pt)) {
                        SetCursor(LoadCursorW(nullptr, IDC_HAND));
                        return true;
                    }
                    ClockHitPart wp = HitTestClock(
                        wr, pt, dpi, manager.IsWidgetLocked(wk));
                    SetCursor(LoadCursorW(
                        nullptr, IsClockResizePart(wp) ? ClockPartCursorId(wp)
                                                       : IDC_HAND));
                    return true;
                }
                if (wk == WidgetKind::Todo) {
                    RECT ar = TodoWidgetState::AddButtonRect(wr, dpi);
                    if (PtInRect(&ar, pt)) {
                        SetCursor(LoadCursorW(nullptr, IDC_HAND));
                        return true;
                    }
                }
                if (!manager.IsWidgetLocked(wk)) {
                    ClockHitPart wp = HitTestClock(wr, pt, dpi, false);
                    SetCursor(LoadCursorW(nullptr, ClockPartCursorId(wp)));
                    return true;
                }
                break;
            }
        }

        GroupHitPart part = GroupHitPart::None;
        if (manager.HitTestTopGroup(pt, dpi, listView, &part)) {
            switch (part) {
                case GroupHitPart::LockButton:
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return true;
                case GroupHitPart::ResizeCorner:
                    SetCursor(LoadCursorW(nullptr, IDC_SIZENWSE));
                    return true;
                case GroupHitPart::ResizeRight:
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
                    return true;
                case GroupHitPart::ResizeBottom:
                    SetCursor(LoadCursorW(nullptr, IDC_SIZENS));
                    return true;
                default:
                    break;
            }
        }
        return false;
    }

    bool OnLButtonDown(HWND listView,
                       POINT clientPt,
                       WPARAM keys,
                       DesktopGroupManager& manager,
                       GroupRenderer& renderer,
                       GroupCreationUI& ui) {
        int dpi = GetWindowDpiSafe(listView);

        // Clicking outside an open rename edit commits it first.
        if (ui.EditHwnd() && IsWindow(ui.EditHwnd())) {
            ui.CancelOrCloseEdit(true, manager);
        }

        if (g_settings.show_plus_button) {
            RECT plusRect = manager.GetPlusButtonRect(listView, dpi);
            if (PtInRect(&plusRect, clientPt)) {
                DesktopGroup* created = manager.CreateGroup(listView, dpi);
                if (created) {
                    manager.SelectSingleGroup(created->id);
                    QueueSpawnPop(listView, manager, created->id);
                    m_createRenamePending = true;
                    m_createRenameGroupId = created->id;
                    InvalidateDesktopRect(listView, &created->effectiveRect);
                }
                m_swallowNextLButtonUp = true;
                return true;
            }
        }

        if (manager.m_clock.enabled) {
            RECT cr = manager.GetClockRect(listView, dpi);
            ClockHitPart cp =
                HitTestClock(cr, clientPt, dpi, manager.m_clock.locked);
            if (cp != ClockHitPart::None) {
                if (manager.m_clock.locked) {
                    m_swallowNextLButtonUp = true;
                    return true;
                }
                m_clockAnimActive = false;
                manager.m_hasClockAnimRect = false;
                m_startCursor = clientPt;
                m_startClockRect = manager.GetClockCanonicalRect(listView, dpi);
                m_startClockScalePct = manager.m_clock.fontScalePct;
                m_startClockHasSavedPos = manager.m_clock.hasSavedPos;
                m_hasMoved = false;
                manager.m_activeGuides.clear();
                if (IsClockResizePart(cp)) {
                    m_mode = Mode::ResizingClock;
                    m_clockResizePart = cp;
                    manager.m_clockResizing = true;
                    manager.m_clockDragging = true;
                    RECT dirty = m_startClockRect;
                    InflateRect(&dirty, ScaleDpi(20, dpi), ScaleDpi(20, dpi));
                    InvalidateDesktopRect(listView, &dirty);
                } else {
                    m_mode = Mode::PendingClockMove;
                    m_clockResizePart = ClockHitPart::None;
                }
                SetCapture(listView);
                return true;
            }
        }

        // Companion desktop widgets: To-Do, Focus Pill, System Stats.
        {
            const WidgetKind order[3] = {WidgetKind::Todo, WidgetKind::Focus,
                                         WidgetKind::Stats};
            for (WidgetKind wk : order) {
                if (!manager.IsWidgetEnabled(wk)) continue;
                RECT wr = manager.GetWidgetRect(wk, listView, dpi);
                ClockHitPart wp =
                    HitTestClock(wr, clientPt, dpi, manager.IsWidgetLocked(wk));
                if (wp == ClockHitPart::None) continue;

                if (wk == WidgetKind::Todo) {
                    RECT ar = TodoWidgetState::AddButtonRect(wr, dpi);
                    if (PtInRect(&ar, clientPt)) {
                        ui.BeginTodoEdit(listView, manager, 1);
                        m_swallowNextLButtonUp = true;
                        return true;
                    }
                    int vis = std::min(
                        manager.m_todo.MaxVisibleRows(wr, dpi),
                        static_cast<int>(manager.m_todo.items.size()));
                    for (int i = 0; i < vis; i++) {
                        RECT rr = manager.m_todo.RowRect(wr, i, dpi);
                        if (!PtInRect(&rr, clientPt)) continue;
                        RECT chk = TodoWidgetState::RowCheckRect(rr, dpi);
                        RECT del = TodoWidgetState::RowDeleteRect(rr, dpi);
                        if (PtInRect(&chk, clientPt)) {
                            manager.ToggleTodoItem(static_cast<size_t>(i));
                            InvalidateDesktopRect(listView, &wr);
                            m_swallowNextLButtonUp = true;
                            return true;
                        }
                        if (PtInRect(&del, clientPt)) {
                            manager.DeleteTodoItem(static_cast<size_t>(i));
                            InvalidateDesktopRect(listView, &wr);
                            m_swallowNextLButtonUp = true;
                            return true;
                        }
                        break;
                    }
                } else if (wk == WidgetKind::Focus) {
                    RECT pr = FocusWidgetState::PlayButtonRect(
                        wr, dpi, manager.m_focus.SizeScale());
                    if (PtInRect(&pr, clientPt)) {
                        manager.m_pomodoro.ToggleRun(GetTickCount64());
                        if (manager.m_pomodoro.running) {
                            SetTimer(listView, kFocusTimerId, kFocusTickMs,
                                     nullptr);
                        }
                        InvalidateDesktopRect(listView, &wr);
                        m_swallowNextLButtonUp = true;
                        return true;
                    }
                }

                if (manager.IsWidgetLocked(wk)) {
                    if (wk == WidgetKind::Focus) {
                        OpenPomodoroFullscreen(listView);
                    }
                    m_swallowNextLButtonUp = true;
                    return true;
                }

                m_activeWidget = wk;
                m_startCursor = clientPt;
                m_startClockRect = wr;
                m_hasMoved = false;
                manager.m_activeGuides.clear();
                if (wk == WidgetKind::Stats) {
                    m_startWidgetScalePct = manager.m_stats.scalePct;
                    m_startClockHasSavedPos = manager.m_stats.hasSavedPos;
                } else if (wk == WidgetKind::Focus) {
                    m_startWidgetScalePct = manager.m_focus.scalePct;
                    m_startClockHasSavedPos = manager.m_focus.hasSavedPos;
                } else {
                    m_startTodoW = manager.m_todo.width;
                    m_startTodoH = manager.m_todo.height;
                    m_startClockHasSavedPos = manager.m_todo.hasSavedPos;
                }
                if (IsClockResizePart(wp)) {
                    m_mode = Mode::ResizingWidget;
                    m_clockResizePart = wp;
                    manager.m_draggingWidget = wk;
                    manager.m_resizingWidget = true;
                    RECT dirty = wr;
                    InflateRect(&dirty, ScaleDpi(20, dpi), ScaleDpi(20, dpi));
                    InvalidateDesktopRect(listView, &dirty);
                } else {
                    m_mode = Mode::PendingWidgetMove;
                    m_clockResizePart = ClockHitPart::None;
                }
                SetCapture(listView);
                return true;
            }
        }

        GroupHitPart part = GroupHitPart::None;
        const DesktopGroup* hitGroup =
            manager.HitTestTopGroup(clientPt, dpi, listView, &part);
        if (!hitGroup) {
            // Clicking empty desktop clears group selection (unless Ctrl held).
            if (!(keys & MK_CONTROL) && manager.SelectedCount() > 0) {
                manager.ClearSelection();
                InvalidateDesktopRect(listView, nullptr);
            }
            return false;  // Normal desktop!
        }

        // Ctrl + Click on header or empty interior toggles multi-group selection.
        bool ctrlDown = (keys & MK_CONTROL) != 0;
        if (ctrlDown &&
            (part == GroupHitPart::Header || part == GroupHitPart::BodyEmpty)) {
            manager.ToggleGroupSelection(hitGroup->id);
            InvalidateDesktopRect(listView, &hitGroup->effectiveRect);
            m_swallowNextLButtonUp = true;
            return true;
        }

        // In unlocked groups, clicks/drags on real icons stay 100% native.
        // In locked groups, dragging an icon moves the entire group rigidly as
        // one connected unit (single-click still selects; double-click opens).
        int lockedItemIdx = -1;
        if (part == GroupHitPart::BodyItem) {
            if (!hitGroup->locked) {
                return false;
            }
            LVHITTESTINFO itemHit = {};
            itemHit.pt = clientPt;
            lockedItemIdx = static_cast<int>(SendMessageW(
                listView, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&itemHit)));
            if (lockedItemIdx < 0) {
                return false;
            }
        }

        std::wstring groupId = hitGroup->id;
        if (part == GroupHitPart::LockButton) {
            manager.SetGroupLocked(groupId, false);
            if (const DesktopGroup* ug = manager.FindById(groupId)) {
                InvalidateDesktopRect(listView, &ug->effectiveRect);
            }
            m_swallowNextLButtonUp = true;
            return true;
        }

        // Let Shift-click on empty group body pass through cleanly.
        if (part == GroupHitPart::BodyEmpty && (keys & MK_SHIFT)) {
            return false;
        }

        // Multi-selection tracking: keep multi-select alive if dragging one of
        // the already-selected groups; otherwise select just this group.
        bool narrowSelectionOnClick = false;
        if (part != GroupHitPart::BodyItem) {
            if (!manager.IsGroupSelected(groupId)) {
                manager.SelectSingleGroup(groupId);
                InvalidateDesktopRect(listView, nullptr);
            } else if (manager.SelectedCount() > 1) {
                narrowSelectionOnClick = true;
            }
        } else if (!manager.IsGroupSelected(groupId)) {
            manager.SelectSingleGroup(groupId);
        }

        bool broughtFront = manager.BringToFront(groupId);
        DesktopGroup* g = manager.FindById(groupId);
        if (!g) {
            return false;
        }

        // Refresh member indices only if the desktop items actually changed.
        if ((part == GroupHitPart::Header || part == GroupHitPart::BodyEmpty ||
             part == GroupHitPart::BodyItem) &&
            manager.NeedsReconcile(listView)) {
            manager.ReconcileMembers(listView);
            g = manager.FindById(groupId);
            if (!g) {
                return false;
            }
        }

        // Snap/cancel any in-flight icon or rect animations for targeted groups
        // so dragging always takes immediate, crisp 1:1 control.
        if (part == GroupHitPart::Header || part == GroupHitPart::BodyEmpty ||
            part == GroupHitPart::BodyItem) {
            std::unordered_set<std::wstring> snapIds;
            if (part == GroupHitPart::BodyItem) {
                snapIds.insert(groupId);
            } else {
                for (const auto& sid : manager.SelectedGroupIdsInOrder()) {
                    snapIds.insert(sid);
                }
                snapIds.insert(groupId);
            }
            for (auto it = m_groupAnims.begin(); it != m_groupAnims.end();) {
                if (snapIds.count(it->groupId)) {
                    manager.m_animDisplayRects.erase(it->groupId);
                    manager.m_spawnAlpha.erase(it->groupId);
                    it = m_groupAnims.erase(it);
                } else {
                    ++it;
                }
            }
            for (auto it = m_iconAnims.begin(); it != m_iconAnims.end();) {
                if (snapIds.count(it->groupId)) {
                    ListView_SetItemPosition32(listView, it->lvIndex,
                                               it->to.x, it->to.y);
                    it = m_iconAnims.erase(it);
                } else {
                    ++it;
                }
            }
        }

        m_activeGroupId = groupId;
        m_startCursor = clientPt;
        m_startGroupRect = g->effectiveRect;
        m_startOrigin = GetListViewOriginSafe(listView);
        m_startedInBodyEmpty = (part == GroupHitPart::BodyEmpty);
        m_startedOnLockedItem = (part == GroupHitPart::BodyItem);
        m_narrowSelectionOnClick = narrowSelectionOnClick;
        m_lockedItemIndex = lockedItemIdx;
        m_lockedItemCtrl = ctrlDown;
        m_hasMoved = false;
        m_lastResizeCols = -1;
        m_lastResizeGridStartX = -1;
        m_dragTargets.clear();
        manager.m_activeGuides.clear();

        if (part == GroupHitPart::Header || part == GroupHitPart::BodyEmpty ||
            part == GroupHitPart::BodyItem) {
            m_mode = Mode::PendingMove;
            std::vector<std::wstring> targetIds =
                (part == GroupHitPart::BodyItem)
                    ? std::vector<std::wstring>{groupId}
                    : manager.SelectedGroupIdsInOrder();
            if (targetIds.empty()) {
                targetIds.push_back(groupId);
            }

            bool anyUnion = false;
            RECT unionRect = {};
            int tolPad = ScaleDpi(64, dpi);
            for (const auto& tid : targetIds) {
                DesktopGroup* tg = manager.FindById(tid);
                if (!tg) {
                    continue;
                }
                DragGroupTarget dt;
                dt.groupId = tg->id;
                dt.startRect = tg->effectiveRect;
                RECT memberTol = tg->effectiveRect;
                InflateRect(&memberTol, tolPad, tolPad);
                for (const auto& m : tg->members) {
                    if (m.resolved && m.cachedLvIndex >= 0) {
                        POINT pos = {};
                        ListView_GetItemPosition(listView, m.cachedLvIndex,
                                                 &pos);
                        RECT iconRc = {};
                        bool hasIconRc =
                            ListView_GetItemRect(listView, m.cachedLvIndex,
                                                 &iconRc, LVIR_ICON) != FALSE;
                        if (!tg->locked && hasIconRc) {
                            POINT iconCenter = {
                                (iconRc.left + iconRc.right) / 2,
                                (iconRc.top + iconRc.bottom) / 2};
                            if (!PtInRect(&memberTol, iconCenter)) {
                                continue;
                            }
                        }
                        StartMemberState sms;
                        sms.lvIndex = m.cachedLvIndex;
                        sms.parsingName = m.parsingName;
                        sms.startViewPos = pos;
                        sms.startIconRect = iconRc;
                        sms.relX = m.relX;
                        sms.relY = m.relY;
                        dt.members.push_back(std::move(sms));
                    }
                }
                if (!anyUnion) {
                    unionRect = dt.startRect;
                    anyUnion = true;
                } else {
                    UnionRect(&unionRect, &unionRect, &dt.startRect);
                }
                m_dragTargets.push_back(std::move(dt));
            }
            m_startUnionRect = unionRect;
        } else if (part == GroupHitPart::ResizeRight) {
            m_mode = Mode::ResizingRight;
            manager.m_activeDragGroupIds = {groupId};
        } else if (part == GroupHitPart::ResizeBottom) {
            m_mode = Mode::ResizingBottom;
            manager.m_activeDragGroupIds = {groupId};
        } else if (part == GroupHitPart::ResizeCorner) {
            m_mode = Mode::ResizingCorner;
            manager.m_activeDragGroupIds = {groupId};
        }

        if (broughtFront) {
            InvalidateDesktopRect(listView, &g->effectiveRect);
        }
        SetCapture(listView);
        return true;
    }

    bool OnLButtonDblClk(HWND listView,
                         POINT clientPt,
                         DesktopGroupManager& manager,
                         GroupCreationUI& ui) {
        int dpi = GetWindowDpiSafe(listView);
        if (manager.m_todo.enabled) {
            RECT wr = manager.GetTodoRect(listView, dpi);
            if (PtInRect(&wr, clientPt)) {
                int vis = std::min(
                    manager.m_todo.MaxVisibleRows(wr, dpi),
                    static_cast<int>(manager.m_todo.items.size()));
                for (int i = 0; i < vis; i++) {
                    RECT rr = manager.m_todo.RowRect(wr, i, dpi);
                    if (PtInRect(&rr, clientPt)) {
                        m_swallowNextLButtonUp = true;
                        ui.BeginTodoEdit(listView, manager, 2,
                                         manager.m_todo.items[i].id);
                        return true;
                    }
                }
                if (clientPt.y <
                    wr.top + ScaleDpi(TodoWidgetState::kHeaderH96, dpi)) {
                    m_swallowNextLButtonUp = true;
                    ui.BeginTodoEdit(listView, manager, 3);
                    return true;
                }
            }
        }
        GroupHitPart part = GroupHitPart::None;
        const DesktopGroup* hitGroup =
            manager.HitTestTopGroup(clientPt, dpi, listView, &part);
        if (hitGroup && part == GroupHitPart::Header) {
            m_swallowNextLButtonUp = true;
            ui.BeginRename(listView, manager, hitGroup->id, true);
            return true;
        }
        return false;
    }

    bool OnRButtonDown(HWND listView,
                       POINT clientPt,
                       DesktopGroupManager& manager,
                       GroupRenderer& renderer,
                       GroupCreationUI& ui) {
        int dpi = GetWindowDpiSafe(listView);
        if (g_settings.show_plus_button) {
            RECT plusRect = manager.GetPlusButtonRect(listView, dpi);
            if (PtInRect(&plusRect, clientPt)) {
                m_swallowNextRButtonUp = true;
                m_swallowNextContextMenu = true;
                POINT sp = clientPt;
                ClientToScreen(listView, &sp);
                ui.ShowPlusContextMenu(listView, manager, sp);
                return true;
            }
        }

        if (manager.m_clock.enabled) {
            RECT cr = manager.GetClockRect(listView, dpi);
            if (PtInRect(&cr, clientPt)) {
                m_swallowNextRButtonUp = true;
                m_swallowNextContextMenu = true;
                POINT sp = clientPt;
                ClientToScreen(listView, &sp);
                ui.ShowClockContextMenu(listView, manager, sp);
                return true;
            }
        }
        if (manager.m_todo.enabled) {
            RECT wr = manager.GetTodoRect(listView, dpi);
            if (PtInRect(&wr, clientPt)) {
                int rowIdx = -1;
                int vis = std::min(
                    manager.m_todo.MaxVisibleRows(wr, dpi),
                    static_cast<int>(manager.m_todo.items.size()));
                for (int i = 0; i < vis; i++) {
                    RECT rr = manager.m_todo.RowRect(wr, i, dpi);
                    if (PtInRect(&rr, clientPt)) {
                        rowIdx = i;
                        break;
                    }
                }
                m_swallowNextRButtonUp = true;
                m_swallowNextContextMenu = true;
                POINT sp = clientPt;
                ClientToScreen(listView, &sp);
                ui.ShowTodoContextMenu(listView, manager, sp, rowIdx);
                return true;
            }
        }
        if (manager.m_focus.enabled) {
            RECT wr = manager.GetFocusRect(listView, dpi);
            if (PtInRect(&wr, clientPt)) {
                m_swallowNextRButtonUp = true;
                m_swallowNextContextMenu = true;
                POINT sp = clientPt;
                ClientToScreen(listView, &sp);
                ui.ShowFocusContextMenu(listView, manager, sp);
                return true;
            }
        }
        if (manager.m_stats.enabled) {
            RECT wr = manager.GetStatsRect(listView, dpi);
            if (PtInRect(&wr, clientPt)) {
                m_swallowNextRButtonUp = true;
                m_swallowNextContextMenu = true;
                POINT sp = clientPt;
                ClientToScreen(listView, &sp);
                ui.ShowStatsContextMenu(listView, manager, sp);
                return true;
            }
        }

        GroupHitPart part = GroupHitPart::None;
        const DesktopGroup* hitGroup =
            manager.HitTestTopGroup(clientPt, dpi, listView, &part);
        if (!hitGroup || part == GroupHitPart::BodyItem) {
            return false;  // Native shell context menu for icons / desktop!
        }

        std::wstring groupId = hitGroup->id;
        if (!manager.IsGroupSelected(groupId)) {
            manager.SelectSingleGroup(groupId);
        }
        manager.BringToFront(groupId);
        m_swallowNextRButtonUp = true;
        m_swallowNextContextMenu = true;
        POINT sp = clientPt;
        ClientToScreen(listView, &sp);
        ui.ShowGroupContextMenu(listView, manager, renderer, groupId, sp);
        return true;
    }

    bool OnDragMouseMove(HWND listView,
                         POINT clientPt,
                         DesktopGroupManager& manager) {
        if (m_mode == Mode::None) {
            return false;
        }

        int dx = clientPt.x - m_startCursor.x;
        int dy = clientPt.y - m_startCursor.y;

        if (m_mode == Mode::PendingMove) {
            int threshX = std::max(3, GetSystemMetrics(SM_CXDRAG));
            int threshY = std::max(3, GetSystemMetrics(SM_CYDRAG));
            if (abs(dx) < threshX && abs(dy) < threshY) {
                return true;
            }
            m_mode = Mode::Moving;
            m_hasMoved = true;
            manager.m_activeDragGroupIds.clear();
            for (const auto& dt : m_dragTargets) {
                manager.m_activeDragGroupIds.insert(dt.groupId);
            }
        } else if (m_mode == Mode::PendingClockMove) {
            int threshX = std::max(3, GetSystemMetrics(SM_CXDRAG));
            int threshY = std::max(3, GetSystemMetrics(SM_CYDRAG));
            if (abs(dx) < threshX && abs(dy) < threshY) {
                return true;
            }
            m_mode = Mode::MovingClock;
            m_hasMoved = true;
            manager.m_clockDragging = true;
        } else if (m_mode == Mode::PendingWidgetMove) {
            int threshX = std::max(3, GetSystemMetrics(SM_CXDRAG));
            int threshY = std::max(3, GetSystemMetrics(SM_CYDRAG));
            if (abs(dx) < threshX && abs(dy) < threshY) {
                return true;
            }
            m_mode = Mode::MovingWidget;
            m_hasMoved = true;
            manager.m_draggingWidget = m_activeWidget;
        }

        RECT client = {};
        GetClientRect(listView, &client);
        int dpi = GetWindowDpiSafe(listView);
        int minW = ScaleDpi(kMinWidth96, dpi);
        int minH = ScaleDpi(kMinHeight96, dpi);

        if (m_mode == Mode::MovingWidget) {
            std::vector<SnapGuide> prevGuides = manager.m_activeGuides;
            RECT oldRect = manager.GetWidgetRect(m_activeWidget, listView, dpi);
            RECT raw = m_startClockRect;
            OffsetRect(&raw, dx, dy);
            int snapDx = 0, snapDy = 0;
            std::vector<SnapGuide> newGuides;
            std::unordered_set<std::wstring> none;
            ComputeMagneticSnap(listView, manager, raw, none, dpi, &snapDx,
                                &snapDy, &newGuides);
            int ww = m_startClockRect.right - m_startClockRect.left;
            int wh = m_startClockRect.bottom - m_startClockRect.top;
            int nx = std::clamp(
                static_cast<int>(m_startClockRect.left) + dx + snapDx,
                static_cast<int>(client.left),
                std::max(static_cast<int>(client.left),
                         static_cast<int>(client.right) - ww));
            int ny = std::clamp(
                static_cast<int>(m_startClockRect.top) + dy + snapDy,
                static_cast<int>(client.top),
                std::max(static_cast<int>(client.top),
                         static_cast<int>(client.bottom) - wh));
            manager.SetWidgetPos(m_activeWidget, nx, ny);
            manager.m_activeGuides = std::move(newGuides);
            RECT newRect = {nx, ny, nx + ww, ny + wh};
            RECT dirty = {};
            UnionRect(&dirty, &oldRect, &newRect);
            for (const auto& sg : prevGuides) {
                RECT gr = sg.vertical
                              ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                              : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3};
                UnionRect(&dirty, &dirty, &gr);
            }
            for (const auto& sg : manager.m_activeGuides) {
                RECT gr = sg.vertical
                              ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                              : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3};
                UnionRect(&dirty, &dirty, &gr);
            }
            InflateRect(&dirty, 20, 20);
            InvalidateDesktopRect(listView, &dirty);
            UpdateWindow(listView);
            return true;
        }

        if (m_mode == Mode::ResizingWidget) {
            RECT oldRect = manager.GetWidgetRect(m_activeWidget, listView, dpi);
            bool leftSide = (m_clockResizePart == ClockHitPart::ResizeLeft ||
                             m_clockResizePart == ClockHitPart::ResizeCornerTL ||
                             m_clockResizePart == ClockHitPart::ResizeCornerBL);
            bool rightSide = (m_clockResizePart == ClockHitPart::ResizeRight ||
                              m_clockResizePart == ClockHitPart::ResizeCornerTR ||
                              m_clockResizePart == ClockHitPart::ResizeCornerBR);
            bool topSide = (m_clockResizePart == ClockHitPart::ResizeTop ||
                            m_clockResizePart == ClockHitPart::ResizeCornerTL ||
                            m_clockResizePart == ClockHitPart::ResizeCornerTR);
            bool bottomSide =
                (m_clockResizePart == ClockHitPart::ResizeBottom ||
                 m_clockResizePart == ClockHitPart::ResizeCornerBL ||
                 m_clockResizePart == ClockHitPart::ResizeCornerBR);

            RECT newRect = oldRect;
            if (m_activeWidget == WidgetKind::Todo) {
                int minTW = ScaleDpi(TodoWidgetState::kMinW96, dpi);
                int minTH = ScaleDpi(TodoWidgetState::kMinH96, dpi);
                int nl = m_startClockRect.left, nr = m_startClockRect.right;
                int nt = m_startClockRect.top, nb = m_startClockRect.bottom;
                if (leftSide)
                    nl = std::clamp(
                        static_cast<int>(m_startClockRect.left) + dx,
                        static_cast<int>(client.left), nr - minTW);
                if (rightSide)
                    nr = std::clamp(
                        static_cast<int>(m_startClockRect.right) + dx,
                        nl + minTW, static_cast<int>(client.right));
                if (topSide)
                    nt = std::clamp(
                        static_cast<int>(m_startClockRect.top) + dy,
                        static_cast<int>(client.top), nb - minTH);
                if (bottomSide)
                    nb = std::clamp(
                        static_cast<int>(m_startClockRect.bottom) + dy,
                        nt + minTH, static_cast<int>(client.bottom));
                manager.m_todo.x = nl;
                manager.m_todo.y = nt;
                manager.m_todo.width = std::clamp(
                    MulDiv(nr - nl, 96, std::max(96, dpi)),
                    TodoWidgetState::kMinW96, 900);
                manager.m_todo.height = std::clamp(
                    MulDiv(nb - nt, 96, std::max(96, dpi)),
                    TodoWidgetState::kMinH96, 900);
                manager.m_todo.hasSavedPos = true;
                newRect = {nl, nt, nr, nb};
            } else {
                SIZE baseSz =
                    (m_activeWidget == WidgetKind::Stats)
                        ? manager.m_stats.GetBaseSizePx(dpi)
                        : manager.m_focus.GetBaseSizePx(dpi);
                float bw = std::max(1.0f, static_cast<float>(baseSz.cx));
                float bh = std::max(1.0f, static_cast<float>(baseSz.cy));
                float startW = static_cast<float>(m_startClockRect.right -
                                                  m_startClockRect.left);
                float startH = static_cast<float>(m_startClockRect.bottom -
                                                  m_startClockRect.top);
                float desiredW = leftSide ? (startW - dx)
                                          : (rightSide ? (startW + dx) : startW);
                float desiredH = topSide ? (startH - dy)
                                         : (bottomSide ? (startH + dy) : startH);
                float ratio = 1.0f;
                if ((leftSide || rightSide) && (topSide || bottomSide)) {
                    ratio = (std::max(1.0f, desiredW) * bw +
                             std::max(1.0f, desiredH) * bh) /
                            (bw * bw + bh * bh);
                } else if (leftSide || rightSide) {
                    ratio = desiredW / bw;
                } else {
                    ratio = desiredH / bh;
                }
                int maxPct = 220;
                if (client.right > client.left) {
                    int maxW = leftSide
                                   ? (m_startClockRect.right - client.left)
                                   : (client.right - m_startClockRect.left);
                    maxPct = std::min(maxPct,
                                      static_cast<int>(maxW * 100.0f / bw));
                }
                if (client.bottom > client.top) {
                    int maxH = topSide
                                   ? (m_startClockRect.bottom - client.top)
                                   : (client.bottom - m_startClockRect.top);
                    maxPct = std::min(maxPct,
                                      static_cast<int>(maxH * 100.0f / bh));
                }
                maxPct = std::max(60, maxPct);
                int newPct = std::clamp(static_cast<int>(ratio * 100.0f + 0.5f),
                                        60, maxPct);
                if (m_activeWidget == WidgetKind::Stats) {
                    manager.m_stats.scalePct = newPct;
                } else {
                    manager.m_focus.scalePct = newPct;
                }
                SIZE nsz = (m_activeWidget == WidgetKind::Stats)
                               ? manager.m_stats.GetSizePx(dpi)
                               : manager.m_focus.GetSizePx(dpi);
                int nx = leftSide ? (m_startClockRect.right - nsz.cx)
                                  : m_startClockRect.left;
                int ny = topSide ? (m_startClockRect.bottom - nsz.cy)
                                 : m_startClockRect.top;
                manager.SetWidgetPos(m_activeWidget, nx, ny);
                newRect = {nx, ny, nx + nsz.cx, ny + nsz.cy};
            }
            m_hasMoved = true;
            RECT dirty = {};
            UnionRect(&dirty, &oldRect, &newRect);
            InflateRect(&dirty, ScaleDpi(24, dpi), ScaleDpi(24, dpi));
            InvalidateDesktopRect(listView, &dirty);
            UpdateWindow(listView);
            return true;
        }

        if (m_mode == Mode::ResizingClock) {
            RECT oldRect = manager.GetClockCanonicalRect(listView, dpi);
            bool leftSide = (m_clockResizePart == ClockHitPart::ResizeLeft ||
                             m_clockResizePart == ClockHitPart::ResizeCornerTL ||
                             m_clockResizePart == ClockHitPart::ResizeCornerBL);
            bool rightSide = (m_clockResizePart == ClockHitPart::ResizeRight ||
                              m_clockResizePart == ClockHitPart::ResizeCornerTR ||
                              m_clockResizePart == ClockHitPart::ResizeCornerBR);
            bool topSide = (m_clockResizePart == ClockHitPart::ResizeTop ||
                            m_clockResizePart == ClockHitPart::ResizeCornerTL ||
                            m_clockResizePart == ClockHitPart::ResizeCornerTR);
            bool bottomSide =
                (m_clockResizePart == ClockHitPart::ResizeBottom ||
                 m_clockResizePart == ClockHitPart::ResizeCornerBL ||
                 m_clockResizePart == ClockHitPart::ResizeCornerBR);

            SIZE baseSz = manager.m_clock.GetBaseSizePx(dpi);
            float bw = std::max(1.0f, static_cast<float>(baseSz.cx));
            float bh = std::max(1.0f, static_cast<float>(baseSz.cy));
            float startW = static_cast<float>(m_startClockRect.right -
                                              m_startClockRect.left);
            float startH = static_cast<float>(m_startClockRect.bottom -
                                              m_startClockRect.top);
            float desiredW = leftSide ? (startW - dx)
                                      : (rightSide ? (startW + dx) : startW);
            float desiredH = topSide ? (startH - dy)
                                     : (bottomSide ? (startH + dy) : startH);

            float ratio = 1.0f;
            if ((leftSide || rightSide) && (topSide || bottomSide)) {
                float cw = std::max(1.0f, desiredW);
                float ch = std::max(1.0f, desiredH);
                ratio = (cw * bw + ch * bh) / (bw * bw + bh * bh);
            } else if (leftSide || rightSide) {
                ratio = desiredW / bw;
            } else {
                ratio = desiredH / bh;
            }

            int maxPct = 260;
            if (client.right > client.left) {
                int maxW = leftSide
                               ? (m_startClockRect.right - client.left)
                               : (client.right - m_startClockRect.left);
                maxPct = std::min(maxPct, static_cast<int>(maxW * 100.0f / bw));
            }
            if (client.bottom > client.top) {
                int maxH = topSide
                               ? (m_startClockRect.bottom - client.top)
                               : (client.bottom - m_startClockRect.top);
                maxPct = std::min(maxPct, static_cast<int>(maxH * 100.0f / bh));
            }
            maxPct = std::max(50, maxPct);

            int newPct = std::clamp(static_cast<int>(ratio * 100.0f + 0.5f), 50,
                                    maxPct);
            manager.m_clock.fontScalePct = newPct;
            SIZE newSz = manager.m_clock.GetSizePx(dpi);

            int nx = leftSide ? (m_startClockRect.right - newSz.cx)
                              : m_startClockRect.left;
            int ny = topSide ? (m_startClockRect.bottom - newSz.cy)
                             : m_startClockRect.top;
            if (client.right > client.left) {
                nx = std::clamp(nx, static_cast<int>(client.left),
                                std::max(static_cast<int>(client.left),
                                         static_cast<int>(client.right) -
                                             static_cast<int>(newSz.cx)));
            }
            if (client.bottom > client.top) {
                ny = std::clamp(ny, static_cast<int>(client.top),
                                std::max(static_cast<int>(client.top),
                                         static_cast<int>(client.bottom) -
                                             static_cast<int>(newSz.cy)));
            }
            manager.m_clock.x = nx;
            manager.m_clock.y = ny;
            manager.m_clock.hasSavedPos = true;
            m_hasMoved = true;

            RECT newRect = {nx, ny, nx + newSz.cx, ny + newSz.cy};
            RECT dirty = {};
            UnionRect(&dirty, &oldRect, &newRect);
            InflateRect(&dirty, ScaleDpi(24, dpi), ScaleDpi(24, dpi));
            InvalidateDesktopRect(listView, &dirty);
            UpdateWindow(listView);
            return true;
        }

        if (m_mode == Mode::MovingClock) {
            std::vector<SnapGuide> prevGuides = manager.m_activeGuides;
            RECT oldRect = manager.GetClockCanonicalRect(listView, dpi);
            RECT raw = m_startClockRect;
            OffsetRect(&raw, dx, dy);

            int snapDx = 0, snapDy = 0;
            std::vector<SnapGuide> newGuides;
            std::unordered_set<std::wstring> none;
            ComputeMagneticSnap(listView, manager, raw, none, dpi, &snapDx,
                                &snapDy, &newGuides);

            int cw = m_startClockRect.right - m_startClockRect.left;
            int ch = m_startClockRect.bottom - m_startClockRect.top;
            int nx = std::clamp(
                static_cast<int>(m_startClockRect.left) + dx + snapDx,
                static_cast<int>(client.left),
                std::max(static_cast<int>(client.left),
                         static_cast<int>(client.right) - cw));
            int ny = std::clamp(
                static_cast<int>(m_startClockRect.top) + dy + snapDy,
                static_cast<int>(client.top),
                std::max(static_cast<int>(client.top),
                         static_cast<int>(client.bottom) - ch));
            manager.m_clock.x = nx;
            manager.m_clock.y = ny;
            manager.m_clock.hasSavedPos = true;
            manager.m_activeGuides = std::move(newGuides);

            RECT newRect = {nx, ny, nx + cw, ny + ch};
            RECT dirty = {};
            UnionRect(&dirty, &oldRect, &newRect);
            for (const auto& sg : prevGuides) {
                RECT gr = sg.vertical
                              ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                              : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3};
                UnionRect(&dirty, &dirty, &gr);
            }
            for (const auto& sg : manager.m_activeGuides) {
                RECT gr = sg.vertical
                              ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                              : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3};
                UnionRect(&dirty, &dirty, &gr);
            }
            InflateRect(&dirty, 20, 20);
            InvalidateDesktopRect(listView, &dirty);
            UpdateWindow(listView);
            return true;
        }

        if (m_mode == Mode::Moving) {
            bool hadGuides = !manager.m_activeGuides.empty();
            std::vector<SnapGuide> prevGuides = manager.m_activeGuides;

            RECT rawUnion = m_startUnionRect;
            OffsetRect(&rawUnion, dx, dy);

            std::unordered_set<std::wstring> excludeIds;
            for (const auto& dt : m_dragTargets) {
                excludeIds.insert(dt.groupId);
            }
            int snapDx = 0, snapDy = 0;
            std::vector<SnapGuide> newGuides;
            ComputeMagneticSnap(listView, manager, rawUnion, excludeIds, dpi,
                                &snapDx, &snapDy, &newGuides);

            int unionW = m_startUnionRect.right - m_startUnionRect.left;
            int unionH = m_startUnionRect.bottom - m_startUnionRect.top;
            int targetUL = std::clamp(
                static_cast<int>(m_startUnionRect.left) + dx + snapDx,
                static_cast<int>(client.left),
                std::max(static_cast<int>(client.left),
                         static_cast<int>(client.right) - unionW));
            int targetUT = std::clamp(
                static_cast<int>(m_startUnionRect.top) + dy + snapDy,
                static_cast<int>(client.top),
                std::max(static_cast<int>(client.top),
                         static_cast<int>(client.bottom) - unionH));
            int appliedDx = targetUL - m_startUnionRect.left;
            int appliedDy = targetUT - m_startUnionRect.top;

            manager.m_activeGuides = std::move(newGuides);

            RECT dirty = {};
            bool hasDirty = false;
            auto addDirty = [&](const RECT& r) {
                if (!hasDirty) {
                    dirty = r;
                    hasDirty = true;
                } else {
                    UnionRect(&dirty, &dirty, &r);
                }
            };

            if (hadGuides || !manager.m_activeGuides.empty()) {
                for (const auto& sg : prevGuides) {
                    addDirty(sg.vertical
                                 ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                                 : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3});
                }
                for (const auto& sg : manager.m_activeGuides) {
                    addDirty(sg.vertical
                                 ? RECT{sg.pos - 2, sg.start, sg.pos + 3, sg.end}
                                 : RECT{sg.start, sg.pos - 2, sg.end, sg.pos + 3});
                }
            }

            int lvCount = ListView_GetItemCount(listView);
            bool autoArr = IsListViewAutoArrange(listView);
            for (const auto& dt : m_dragTargets) {
                DesktopGroup* g = manager.FindById(dt.groupId);
                if (!g) {
                    continue;
                }
                addDirty(g->effectiveRect);
                int gw = dt.startRect.right - dt.startRect.left;
                int gh = dt.startRect.bottom - dt.startRect.top;
                int newX = dt.startRect.left + appliedDx;
                int newY = dt.startRect.top + appliedDy;
                g->effectiveRect = {newX, newY, newX + gw, newY + gh};
                g->x = newX;
                g->y = newY;
                addDirty(g->effectiveRect);

                if (!autoArr) {
                    for (const auto& sms : dt.members) {
                        if (sms.lvIndex >= 0 && sms.lvIndex < lvCount) {
                            ListView_SetItemPosition32(
                                listView, sms.lvIndex,
                                newX + m_startOrigin.x + sms.relX,
                                newY + m_startOrigin.y + sms.relY);
                        }
                    }
                }
            }

            if (hasDirty) {
                InflateRect(&dirty, 20, 20);
                InvalidateDesktopRect(listView, &dirty);
                UpdateWindow(listView);
            }
            return true;
        }

        DesktopGroup* g = manager.FindById(m_activeGroupId);
        if (!g) {
            CancelActiveDrag(listView, manager);
            return true;
        }
        RECT oldRect = g->effectiveRect;

        // Resize modes: auto-reflow uniform grid when autoLayout is enabled!
        int effMinW = minW;
        int effMinH = minH;
        int lvCount = ListView_GetItemCount(listView);
        int resolvedCount = 0;
        for (const auto& m : g->members) {
            if (m.resolved && m.cachedLvIndex >= 0 &&
                m.cachedLvIndex < lvCount) {
                resolvedCount++;
            }
        }

        int newR = m_startGroupRect.right;
        int newB = m_startGroupRect.bottom;
        if (g->autoLayout && resolvedCount > 0) {
            GroupGridMetrics baseGm = manager.ComputeGroupGridMetrics(
                listView, m_startGroupRect.right - m_startGroupRect.left, dpi,
                resolvedCount, !g->name.empty());
            effMinW = std::max(minW, baseGm.padX * 2 + baseGm.cellW);
            if (m_mode == Mode::ResizingRight ||
                m_mode == Mode::ResizingCorner) {
                newR = std::clamp(
                    static_cast<int>(m_startGroupRect.right) + dx,
                    static_cast<int>(m_startGroupRect.left) + effMinW,
                    static_cast<int>(client.right));
            }
            int liveW = newR - m_startGroupRect.left;
            GroupGridMetrics liveGm = manager.ComputeGroupGridMetrics(
                listView, liveW, dpi, resolvedCount, !g->name.empty());
            effMinH = std::max(
                minH,
                liveGm.padTop + liveGm.rows * liveGm.cellH + liveGm.padBottom);
            if (m_mode == Mode::ResizingBottom ||
                m_mode == Mode::ResizingCorner) {
                newB = std::clamp(
                    static_cast<int>(m_startGroupRect.bottom) + dy,
                    static_cast<int>(m_startGroupRect.top) + effMinH,
                    static_cast<int>(client.bottom));
            } else {
                // Narrowing width may add rows: grow height cleanly if needed.
                int curH = newB - m_startGroupRect.top;
                if (curH < effMinH) {
                    newB = std::min(static_cast<int>(client.bottom),
                                    static_cast<int>(m_startGroupRect.top) +
                                        effMinH);
                }
            }
        } else {
            if (!g->members.empty()) {
                int padRight = ScaleDpi(16, dpi);
                int padBottom = ScaleDpi(16, dpi);
                for (const auto& m : g->members) {
                    if (!m.resolved || m.cachedLvIndex < 0 ||
                        m.cachedLvIndex >= lvCount) {
                        continue;
                    }
                    RECT iconRc = {};
                    if (ListView_GetItemRect(listView, m.cachedLvIndex, &iconRc,
                                             LVIR_ICON)) {
                        effMinW = std::max(
                            effMinW,
                            static_cast<int>(iconRc.right -
                                             m_startGroupRect.left) +
                                padRight);
                        effMinH = std::max(
                            effMinH,
                            static_cast<int>(iconRc.bottom -
                                             m_startGroupRect.top) +
                                padBottom);
                    }
                }
            }
            if (m_mode == Mode::ResizingRight ||
                m_mode == Mode::ResizingCorner) {
                newR = std::clamp(
                    static_cast<int>(m_startGroupRect.right) + dx,
                    static_cast<int>(m_startGroupRect.left) + effMinW,
                    static_cast<int>(client.right));
            }
            if (m_mode == Mode::ResizingBottom ||
                m_mode == Mode::ResizingCorner) {
                newB = std::clamp(
                    static_cast<int>(m_startGroupRect.bottom) + dy,
                    static_cast<int>(m_startGroupRect.top) + effMinH,
                    static_cast<int>(client.bottom));
            }
        }

        m_hasMoved = true;
        g->effectiveRect = {m_startGroupRect.left, m_startGroupRect.top, newR,
                            newB};
        g->width = newR - m_startGroupRect.left;
        g->height = newB - m_startGroupRect.top;

        if (g->autoLayout && resolvedCount > 0) {
            GroupGridMetrics curGm = manager.ComputeGroupGridMetrics(
                listView, g->width, dpi, resolvedCount, !g->name.empty());
            if (curGm.cols != m_lastResizeCols ||
                curGm.gridStartX != m_lastResizeGridStartX) {
                m_lastResizeCols = curGm.cols;
                m_lastResizeGridStartX = curGm.gridStartX;
                std::vector<IconPosAnim> anims;
                manager.ReflowGroupMembers(listView, g->id, dpi, true, &anims,
                                           false);
                QueueIconPosAnims(listView, anims);
            }
        }

        RECT dirty = {};
        UnionRect(&dirty, &oldRect, &g->effectiveRect);
        InflateRect(&dirty, 10, 10);
        InvalidateDesktopRect(listView, &dirty);
        UpdateWindow(listView);
        return true;
    }

    bool OnLButtonUp(HWND listView,
                     DesktopGroupManager& manager,
                     GroupCreationUI& ui) {
        if (m_swallowNextLButtonUp) {
            m_swallowNextLButtonUp = false;
            if (m_createRenamePending) {
                std::wstring gid = std::move(m_createRenameGroupId);
                m_createRenamePending = false;
                m_createRenameGroupId.clear();
                ui.BeginRename(listView, manager, gid, true);
            }
            return true;
        }

        if (m_mode == Mode::None) {
            return false;
        }

        Mode prevMode = m_mode;
        bool didMove = m_hasMoved;
        bool bodyEmptyClick = m_startedInBodyEmpty;
        bool lockedItemClick = m_startedOnLockedItem;
        bool narrowClick = m_narrowSelectionOnClick;
        int lockedItemIndex = m_lockedItemIndex;
        bool lockedItemCtrl = m_lockedItemCtrl;
        std::wstring groupId = m_activeGroupId;
        std::vector<std::wstring> movedIds;
        for (const auto& dt : m_dragTargets) {
            movedIds.push_back(dt.groupId);
        }

        m_mode = Mode::None;
        m_activeGroupId.clear();
        m_dragTargets.clear();
        m_startedOnLockedItem = false;
        m_narrowSelectionOnClick = false;
        m_lockedItemIndex = -1;
        m_lockedItemCtrl = false;
        manager.m_activeDragGroupIds.clear();
        WidgetKind prevWidget = m_activeWidget;
        m_activeWidget = WidgetKind::None;
        manager.m_clockDragging = false;
        manager.m_clockResizing = false;
        manager.m_draggingWidget = WidgetKind::None;
        manager.m_resizingWidget = false;
        m_clockResizePart = ClockHitPart::None;
        bool hadGuides = !manager.m_activeGuides.empty();
        MoveGuidesToDying(manager);
        if (hadGuides && AnimationsEnabled()) {
            EnsureAnimTimer(listView);
        }

        if (GetCapture() == listView) {
            ReleaseCapture();
        }

        if (prevMode == Mode::PendingWidgetMove ||
            prevMode == Mode::MovingWidget ||
            prevMode == Mode::ResizingWidget) {
            if (didMove) {
                manager.SaveNow();
            } else if (prevMode == Mode::PendingWidgetMove &&
                       prevWidget == WidgetKind::Focus) {
                OpenPomodoroFullscreen(listView);
            }
            if (hadGuides) {
                InvalidateDesktopRect(listView, nullptr);
            } else if (prevWidget != WidgetKind::None) {
                int dpi = GetWindowDpiSafe(listView);
                RECT wr = manager.GetWidgetRect(prevWidget, listView, dpi);
                InflateRect(&wr, ScaleDpi(24, dpi), ScaleDpi(24, dpi));
                InvalidateDesktopRect(listView, &wr);
            }
            return true;
        }

        if (prevMode == Mode::PendingClockMove ||
            prevMode == Mode::MovingClock ||
            prevMode == Mode::ResizingClock) {
            if (didMove) {
                manager.SaveNow();
            }
            if (hadGuides) {
                InvalidateDesktopRect(listView, nullptr);
            } else {
                int dpi = GetWindowDpiSafe(listView);
                RECT cr = manager.GetClockRect(listView, dpi);
                InflateRect(&cr, ScaleDpi(24, dpi), ScaleDpi(24, dpi));
                InvalidateDesktopRect(listView, &cr);
            }
            return true;
        }

        if (prevMode == Mode::PendingMove && !didMove) {
            if (lockedItemClick && lockedItemIndex >= 0) {
                if (lockedItemCtrl) {
                    UINT st = ListView_GetItemState(listView, lockedItemIndex,
                                                    LVIS_SELECTED);
                    ListView_SetItemState(
                        listView, lockedItemIndex,
                        (st & LVIS_SELECTED) ? 0
                                             : (LVIS_SELECTED | LVIS_FOCUSED),
                        LVIS_SELECTED | LVIS_FOCUSED);
                } else {
                    ListView_SetItemState(listView, -1, 0, LVIS_SELECTED);
                    ListView_SetItemState(listView, lockedItemIndex,
                                          LVIS_SELECTED | LVIS_FOCUSED,
                                          LVIS_SELECTED | LVIS_FOCUSED);
                }
                SetFocus(listView);
            } else {
                if (narrowClick) {
                    manager.SelectSingleGroup(groupId);
                    InvalidateDesktopRect(listView, nullptr);
                }
                if (bodyEmptyClick) {
                    ListView_SetItemState(listView, -1, 0, LVIS_SELECTED);
                }
            }
        } else if (didMove) {
            int dpi = GetWindowDpiSafe(listView);
            if (prevMode == Mode::Moving) {
                for (const auto& mid : movedIds) {
                    manager.EnforceGroupLayouts(listView, mid);
                }
                SetTimer(listView, kLayoutEnforceTimerId,
                         kLayoutEnforceDelayMs, nullptr);
            } else if (prevMode == Mode::ResizingRight ||
                       prevMode == Mode::ResizingBottom ||
                       prevMode == Mode::ResizingCorner) {
                if (const DesktopGroup* rg = manager.FindById(groupId);
                    rg && rg->autoLayout) {
                    std::vector<IconPosAnim> anims;
                    manager.ReflowGroupMembers(listView, groupId, dpi, true,
                                               &anims, true);
                    QueueIconPosAnims(listView, anims);
                }
            }
            if (hadGuides) {
                InvalidateDesktopRect(listView, nullptr);
            } else if (DesktopGroup* g = manager.FindById(groupId)) {
                InvalidateDesktopRect(listView, &g->effectiveRect);
            }
            manager.SaveNow();
        } else {
            manager.FlushIfDirty();
        }

        return true;
    }

    void CancelActiveDrag(HWND listView, DesktopGroupManager& manager) {
        if (m_mode == Mode::None) {
            return;
        }
        Mode prevMode = m_mode;
        std::wstring groupId = m_activeGroupId;
        RECT restoreRect = m_startGroupRect;
        std::vector<DragGroupTarget> targets = std::move(m_dragTargets);

        m_mode = Mode::None;
        m_activeGroupId.clear();
        m_dragTargets.clear();
        m_startedOnLockedItem = false;
        m_narrowSelectionOnClick = false;
        m_lockedItemIndex = -1;
        m_lockedItemCtrl = false;
        manager.m_activeDragGroupIds.clear();
        WidgetKind prevWidget = m_activeWidget;
        m_activeWidget = WidgetKind::None;
        manager.m_clockDragging = false;
        manager.m_clockResizing = false;
        manager.m_draggingWidget = WidgetKind::None;
        manager.m_resizingWidget = false;
        m_clockResizePart = ClockHitPart::None;
        manager.m_activeGuides.clear();

        if (GetCapture() == listView) {
            ReleaseCapture();
        }

        bool autoArr = IsListViewAutoArrange(listView);
        int lvCount = ListView_GetItemCount(listView);
        if (prevMode == Mode::MovingWidget ||
            prevMode == Mode::ResizingWidget) {
            if (prevWidget == WidgetKind::Stats) {
                manager.m_stats.scalePct = m_startWidgetScalePct;
                manager.m_stats.x = m_startClockRect.left;
                manager.m_stats.y = m_startClockRect.top;
                manager.m_stats.hasSavedPos = m_startClockHasSavedPos;
            } else if (prevWidget == WidgetKind::Focus) {
                manager.m_focus.scalePct = m_startWidgetScalePct;
                manager.m_focus.x = m_startClockRect.left;
                manager.m_focus.y = m_startClockRect.top;
                manager.m_focus.hasSavedPos = m_startClockHasSavedPos;
            } else if (prevWidget == WidgetKind::Todo) {
                manager.m_todo.width = m_startTodoW;
                manager.m_todo.height = m_startTodoH;
                manager.m_todo.x = m_startClockRect.left;
                manager.m_todo.y = m_startClockRect.top;
                manager.m_todo.hasSavedPos = m_startClockHasSavedPos;
            }
            InvalidateDesktopRect(listView, nullptr);
            return;
        }
        if (prevMode == Mode::MovingClock || prevMode == Mode::ResizingClock) {
            manager.m_clock.fontScalePct = m_startClockScalePct;
            manager.m_clock.x = m_startClockRect.left;
            manager.m_clock.y = m_startClockRect.top;
            manager.m_clock.hasSavedPos = m_startClockHasSavedPos;
            InvalidateDesktopRect(listView, nullptr);
            return;
        }
        if (prevMode == Mode::Moving) {
            for (const auto& dt : targets) {
                if (DesktopGroup* g = manager.FindById(dt.groupId)) {
                    g->effectiveRect = dt.startRect;
                    g->x = dt.startRect.left;
                    g->y = dt.startRect.top;
                    g->width = dt.startRect.right - dt.startRect.left;
                    g->height = dt.startRect.bottom - dt.startRect.top;
                    if (!autoArr) {
                        for (const auto& sms : dt.members) {
                            if (sms.lvIndex >= 0 && sms.lvIndex < lvCount) {
                                ListView_SetItemPosition32(
                                    listView, sms.lvIndex, sms.startViewPos.x,
                                    sms.startViewPos.y);
                            }
                        }
                    }
                }
            }
        } else if (DesktopGroup* g = manager.FindById(groupId)) {
            g->effectiveRect = restoreRect;
            g->x = restoreRect.left;
            g->y = restoreRect.top;
            g->width = restoreRect.right - restoreRect.left;
            g->height = restoreRect.bottom - restoreRect.top;
        }
        InvalidateDesktopRect(listView, nullptr);
    }

    // ---- OLE desktop & external icon drag tracking ----

    void OnDesktopDragStart(HWND listView, DesktopGroupManager& manager) {
        if (!listView || !IsWindow(listView) || m_internalDragActive) {
            return;
        }

        m_internalDragActive = true;
        m_draggedItems.clear();
        m_pendingDrop = false;

        std::vector<ResolvedDesktopItem> allItems;
        bool exact = false;
        DesktopItemResolver::EnumerateDesktopItems(listView, &allItems, &exact);

        m_preDropParsingNames.clear();
        for (const auto& it : allItems) {
            if (!it.parsingName.empty()) {
                m_preDropParsingNames.insert(ToLowerCopy(it.parsingName));
            }
        }

        for (int item = ListView_GetNextItem(listView, -1, LVNI_SELECTED);
             item >= 0;
             item = ListView_GetNextItem(listView, item, LVNI_SELECTED)) {
            DraggedItemSnapshot snap;
            snap.lvIndex = item;
            ListView_GetItemPosition(listView, item, &snap.startViewPos);
            snap.displayName =
                DesktopItemResolver::GetListViewItemTextSafe(listView, item);
            for (const auto& resolved : allItems) {
                if (resolved.lvIndex == item) {
                    snap.parsingName = resolved.parsingName;
                    snap.displayName = resolved.displayName;
                    snap.volumeSerial = resolved.volumeSerial;
                    snap.fileId = resolved.fileId;
                    break;
                }
            }
            snap.sourceGroupId = manager.FindGroupContainingItem(
                snap.parsingName, snap.volumeSerial, snap.fileId);
            m_draggedItems.push_back(std::move(snap));
        }

        SetTimer(listView, kDragHighlightTimerId, kDragHighlightPollMs,
                 nullptr);
    }

    void OnDesktopDragEnd(HWND listView, DesktopGroupManager& manager) {
        if (!m_internalDragActive) {
            return;
        }
        m_internalDragActive = false;
        if (listView && IsWindow(listView)) {
            KillTimer(listView, kDragHighlightTimerId);
        }
        ClearDropHighlight(listView, manager);

        if (!m_draggedItems.empty() && listView && IsWindow(listView)) {
            m_pendingDrop = true;
            m_pendingDropExternal = false;
            m_dropSettleAttempts = 0;
            SetTimer(listView, kDropSettleTimerId, kDropSettleFastMs, nullptr);
        }
    }

    void UpdateDropHighlightAtScreenPt(HWND listView,
                                       POINT screenPt,
                                       DesktopGroupManager& manager) {
        if (!listView || !IsWindow(listView)) {
            return;
        }
        POINT clientPt = screenPt;
        MapWindowPoints(nullptr, listView, &clientPt, 1);

        const DesktopGroup* target =
            manager.FindTopGroupContainingPoint(clientPt);
        std::wstring newId =
            (target && !target->locked) ? target->id : std::wstring();
        if (newId != manager.m_dropHighlightGroupId) {
            std::wstring oldId = std::move(manager.m_dropHighlightGroupId);
            manager.m_dropHighlightGroupId = newId;
            if (!oldId.empty()) {
                if (const DesktopGroup* og = manager.FindById(oldId)) {
                    InvalidateDesktopRect(listView, &og->effectiveRect);
                }
            }
            if (!newId.empty()) {
                if (const DesktopGroup* ng = manager.FindById(newId)) {
                    InvalidateDesktopRect(listView, &ng->effectiveRect);
                }
            }
        }
    }

    void ClearDropHighlight(HWND listView, DesktopGroupManager& manager) {
        if (manager.m_dropHighlightGroupId.empty()) {
            return;
        }
        std::wstring oldId = std::move(manager.m_dropHighlightGroupId);
        manager.m_dropHighlightGroupId.clear();
        if (listView && IsWindow(listView)) {
            if (const DesktopGroup* og = manager.FindById(oldId)) {
                InvalidateDesktopRect(listView, &og->effectiveRect);
            }
        }
    }

    void OnDropTargetDragEnter(HWND listView,
                               POINT screenPt,
                               DesktopGroupManager& manager) {
        if (!m_internalDragActive) {
            m_externalDragActive = true;
            m_preDropParsingNames.clear();
            std::vector<ResolvedDesktopItem> allItems;
            DesktopItemResolver::EnumerateDesktopItems(listView, &allItems,
                                                       nullptr);
            for (const auto& it : allItems) {
                if (!it.parsingName.empty()) {
                    m_preDropParsingNames.insert(ToLowerCopy(it.parsingName));
                }
            }
        }
        UpdateDropHighlightAtScreenPt(listView, screenPt, manager);
    }

    void OnDropTargetDragOver(HWND listView,
                              POINT screenPt,
                              DesktopGroupManager& manager) {
        UpdateDropHighlightAtScreenPt(listView, screenPt, manager);
    }

    void OnDropTargetDragLeave(HWND listView, DesktopGroupManager& manager) {
        m_externalDragActive = false;
        ClearDropHighlight(listView, manager);
    }

    void OnDropTargetDrop(HWND listView,
                          POINT screenPt,
                          DesktopGroupManager& manager) {
        POINT clientPt = screenPt;
        MapWindowPoints(nullptr, listView, &clientPt, 1);
        const DesktopGroup* target =
            manager.FindTopGroupContainingPoint(clientPt);
        m_lastDropTargetGroupId =
            (target && !target->locked) ? target->id : std::wstring();
        m_lastDropClientPt = clientPt;
        ClearDropHighlight(listView, manager);

        if (!m_internalDragActive && m_externalDragActive) {
            m_externalDragActive = false;
            if (!m_lastDropTargetGroupId.empty()) {
                m_pendingDrop = true;
                m_pendingDropExternal = true;
                m_dropSettleAttempts = 0;
                SetTimer(listView, kDropSettleTimerId, kDropSettleExternalMs,
                         nullptr);
            }
        }
    }

    void OnDragHighlightTimer(HWND listView, DesktopGroupManager& manager) {
        if (!m_internalDragActive) {
            KillTimer(listView, kDragHighlightTimerId);
            ClearDropHighlight(listView, manager);
            return;
        }
        POINT pt = {};
        if (GetCursorPos(&pt)) {
            UpdateDropHighlightAtScreenPt(listView, pt, manager);
        }
    }

    void OnDropSettleTimer(HWND listView, DesktopGroupManager& manager) {
        KillTimer(listView, kDropSettleTimerId);
        if (!m_pendingDrop || !listView || !IsWindow(listView)) {
            m_pendingDrop = false;
            return;
        }

        m_dropSettleAttempts++;
        std::vector<ResolvedDesktopItem> currentItems;
        manager.ReconcileMembers(listView, &currentItems);
        POINT origin = GetListViewOriginSafe(listView);
        int dpi = GetWindowDpiSafe(listView);

        if (m_pendingDropExternal) {
            bool added = false;
            DesktopGroup* target = manager.FindById(m_lastDropTargetGroupId);
            if (target) {
                for (const auto& item : currentItems) {
                    if (item.lvIndex < 0 || item.parsingName.empty()) {
                        continue;
                    }
                    if (m_preDropParsingNames.count(
                            ToLowerCopy(item.parsingName))) {
                        continue;
                    }
                    POINT iconCenter = {
                        (item.iconRect.left + item.iconRect.right) / 2,
                        (item.iconRect.top + item.iconRect.bottom) / 2};
                    if (PtInRect(&target->effectiveRect, iconCenter)) {
                        manager.AssignItemToGroup(item, target->id, origin);
                        added = true;
                    }
                }
            }
            if (added) {
                manager.SaveNow();
                InvalidateDesktopRect(listView, nullptr);
                m_pendingDrop = false;
                m_preDropParsingNames.clear();
            } else if (m_dropSettleAttempts < kDropSettleMaxExternalAttempts) {
                SetTimer(listView, kDropSettleTimerId, kDropSettleExternalMs,
                         nullptr);
            } else {
                m_pendingDrop = false;
                m_preDropParsingNames.clear();
            }
            return;
        }

        // Internal desktop-to-desktop drag.
        bool anyMoved = false;
        bool membershipChanged = false;
        int headerH = ScaleDpi(kHeaderHeight96, dpi);

        for (const auto& snap : m_draggedItems) {
            const ResolvedDesktopItem* match = nullptr;
            for (const auto& item : currentItems) {
                if (!snap.parsingName.empty() && !item.parsingName.empty() &&
                    EqualsIgnoreCase(snap.parsingName, item.parsingName)) {
                    match = &item;
                    break;
                }
                if (!snap.fileId.empty() && item.fileId == snap.fileId &&
                    item.volumeSerial == snap.volumeSerial) {
                    match = &item;
                    break;
                }
            }
            if (!match || match->lvIndex < 0) {
                // Item was deleted or dropped into a folder / Recycle Bin.
                continue;
            }

            int moveDx = abs(match->viewPos.x - snap.startViewPos.x);
            int moveDy = abs(match->viewPos.y - snap.startViewPos.y);
            if (moveDx <= 2 && moveDy <= 2) {
                // Drag cancelled or item did not move on the desktop.
                continue;
            }
            anyMoved = true;

            POINT iconCenter = {
                (match->iconRect.left + match->iconRect.right) / 2,
                (match->iconRect.top + match->iconRect.bottom) / 2};
            const DesktopGroup* target =
                manager.FindTopGroupContainingPoint(iconCenter);

            if (target && !target->locked) {
                ResolvedDesktopItem adjusted = *match;
                // Keep dropped icon cleanly below the group header bar.
                int minBodyClientY =
                    target->effectiveRect.top + headerH + ScaleDpi(6, dpi);
                if (!IsListViewAutoArrange(listView) &&
                    adjusted.iconRect.top < minBodyClientY) {
                    int shiftY = minBodyClientY - adjusted.iconRect.top;
                    int maxShiftY = (target->effectiveRect.bottom -
                                     ScaleDpi(10, dpi)) -
                                    adjusted.iconRect.bottom;
                    if (maxShiftY > 0 && shiftY > maxShiftY) {
                        shiftY = maxShiftY;
                    }
                    if (shiftY > 0) {
                        adjusted.viewPos.y += shiftY;
                        ListView_SetItemPosition32(listView, adjusted.lvIndex,
                                                   adjusted.viewPos.x,
                                                   adjusted.viewPos.y);
                    }
                }
                std::vector<IconPosAnim> anims;
                manager.AssignItemToGroupAtPoint(listView, adjusted, target->id,
                                                 iconCenter, origin, dpi,
                                                 &anims);
                QueueIconPosAnims(listView, anims);
                if (!snap.sourceGroupId.empty() &&
                    snap.sourceGroupId != target->id) {
                    if (const DesktopGroup* src =
                            manager.FindById(snap.sourceGroupId);
                        src && src->autoLayout) {
                        std::vector<IconPosAnim> srcAnims;
                        manager.ReflowGroupMembers(listView, snap.sourceGroupId,
                                                   dpi, true, &srcAnims, false);
                        QueueIconPosAnims(listView, srcAnims);
                    }
                }
                membershipChanged = true;
            } else {
                // Dropped outside all groups -> return to normal desktop &
                // smoothly close gap inside the source auto-layout group.
                if (manager.RemoveItemFromAllGroups(
                        match->parsingName, match->volumeSerial,
                        match->fileId)) {
                    if (!snap.sourceGroupId.empty()) {
                        if (const DesktopGroup* src =
                                manager.FindById(snap.sourceGroupId);
                            src && src->autoLayout) {
                            std::vector<IconPosAnim> srcAnims;
                            manager.ReflowGroupMembers(listView,
                                                       snap.sourceGroupId, dpi,
                                                       true, &srcAnims, false);
                            QueueIconPosAnims(listView, srcAnims);
                        }
                    }
                    membershipChanged = true;
                }
            }
        }

        if (membershipChanged) {
            manager.SaveNow();
            InvalidateDesktopRect(listView, nullptr);
            m_pendingDrop = false;
            m_draggedItems.clear();
            m_preDropParsingNames.clear();
        } else if (!anyMoved &&
                   m_dropSettleAttempts < kDropSettleMaxInternalAttempts) {
            SetTimer(listView, kDropSettleTimerId, kDropSettleSlowMs, nullptr);
        } else {
            m_pendingDrop = false;
            m_draggedItems.clear();
            m_preDropParsingNames.clear();
        }
    }

private:
    enum class Mode {
        None,
        PendingMove,
        Moving,
        PendingClockMove,
        MovingClock,
        ResizingClock,
        PendingWidgetMove,
        MovingWidget,
        ResizingWidget,
        ResizingRight,
        ResizingBottom,
        ResizingCorner,
    };

    struct StartMemberState {
        int lvIndex = -1;
        std::wstring parsingName;
        POINT startViewPos = {};
        RECT startIconRect = {};
        int relX = 0;
        int relY = 0;
    };

    struct DragGroupTarget {
        std::wstring groupId;
        RECT startRect = {};
        std::vector<StartMemberState> members;
    };

    struct DraggedItemSnapshot {
        int lvIndex = -1;
        std::wstring parsingName;
        std::wstring displayName;
        ULONGLONG volumeSerial = 0;
        std::wstring fileId;
        POINT startViewPos = {};
        std::wstring sourceGroupId;
    };

    Mode m_mode = Mode::None;
    std::wstring m_activeGroupId;
    POINT m_startCursor = {};
    POINT m_startOrigin = {};
    RECT m_startGroupRect = {};
    RECT m_startUnionRect = {};
    bool m_startedInBodyEmpty = false;
    bool m_startedOnLockedItem = false;
    bool m_narrowSelectionOnClick = false;
    int m_lockedItemIndex = -1;
    bool m_lockedItemCtrl = false;
    bool m_hasMoved = false;
    int m_lastResizeCols = -1;
    int m_lastResizeGridStartX = -1;
    std::vector<DragGroupTarget> m_dragTargets;

    bool m_animTimerRunning = false;
    bool m_clockAnimActive = false;
    RECT m_clockAnimFrom = {};
    RECT m_clockAnimTo = {};
    DWORD m_clockAnimStart = 0;
    RECT m_startClockRect = {};
    int m_startClockScalePct = 100;
    bool m_startClockHasSavedPos = false;
    ClockHitPart m_clockResizePart = ClockHitPart::None;
    WidgetKind m_activeWidget = WidgetKind::None;
    int m_startWidgetScalePct = 100;
    int m_startTodoW = 286;
    int m_startTodoH = 180;
    std::vector<GroupRectAnim> m_groupAnims;
    std::vector<IconPosAnim> m_iconAnims;

    bool m_swallowNextLButtonUp = false;
    bool m_swallowNextRButtonUp = false;
    bool m_swallowNextContextMenu = false;
    bool m_createRenamePending = false;
    std::wstring m_createRenameGroupId;

    bool m_internalDragActive = false;
    bool m_externalDragActive = false;
    bool m_pendingDrop = false;
    bool m_pendingDropExternal = false;
    int m_dropSettleAttempts = 0;
    std::wstring m_lastDropTargetGroupId;
    POINT m_lastDropClientPt = {};
    std::vector<DraggedItemSnapshot> m_draggedItems;
    std::unordered_set<std::wstring> m_preDropParsingNames;
};

// Desktop-thread singletons for the integrated grouping subsystem.
DesktopGroupManager g_manager;
GroupRenderer g_renderer;
GroupDragHandler g_dragHandler;
GroupCreationUI g_creationUI;
PomodoroFullscreenOverlay g_pomodoroOverlay;
DesktopTaskbarAutoHider g_taskbarHider;
DesktopClearMacDock g_clearMacDock;
bool g_initialized = false;

static void OpenPomodoroFullscreen(HWND listView) {
    if (!g_pomodoroOverlay.IsOpen()) {
        g_pomodoroOverlay.Open(listView, g_manager, [listView]() {
            if (listView && IsWindow(listView)) {
                int dpi = GetWindowDpiSafe(listView);
                RECT fr = g_manager.GetFocusRect(listView, dpi);
                InflateRect(&fr, ScaleDpi(14, dpi), ScaleDpi(14, dpi));
                InvalidateDesktopRect(listView, &fr);
                if (g_manager.m_pomodoro.running) {
                    SetTimer(listView, kFocusTimerId, kFocusTickMs, nullptr);
                }
            }
        });
    } else {
        SetForegroundWindow(g_pomodoroOverlay.Hwnd());
    }
}

LRESULT CALLBACK GroupCreationUI::EditSubclassProc(HWND hWnd,
                                                   UINT uMsg,
                                                   WPARAM wParam,
                                                   LPARAM lParam,
                                                   UINT_PTR uIdSubclass,
                                                   DWORD_PTR dwRefData) {
    auto* self = reinterpret_cast<GroupCreationUI*>(dwRefData);
    if (uMsg == WM_KEYDOWN) {
        if (wParam == VK_RETURN) {
            self->CancelOrCloseEdit(true, g_manager);
            return 0;
        }
        if (wParam == VK_ESCAPE) {
            self->CancelOrCloseEdit(false, g_manager);
            return 0;
        }
    } else if (uMsg == WM_CHAR &&
               (wParam == VK_RETURN || wParam == VK_ESCAPE)) {
        return 0;  // Suppress single-line EDIT beep.
    } else if (uMsg == WM_KILLFOCUS) {
        self->CancelOrCloseEdit(true, g_manager);
    } else if (uMsg == WM_NCDESTROY) {
        RemoveWindowSubclass(hWnd, EditSubclassProc, uIdSubclass);
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void GroupCreationUI::ShowGroupContextMenu(HWND listView,
                                           DesktopGroupManager& manager,
                                           GroupRenderer& renderer,
                                           const std::wstring& groupId,
                                           POINT screenPt) {
    if (m_modalOpen) {
        return;
    }
    DesktopGroup* g = manager.FindById(groupId);
    if (!g) {
        return;
    }

    struct ColorPreset {
        PCWSTR label;
        COLORREF color;
    };
    static constexpr ColorPreset kColorPresets[] = {
        {L"Midnight Slate", RGB(30, 34, 42)},
        {L"Soft Charcoal", RGB(43, 45, 49)},
        {L"Frost White", RGB(242, 244, 248)},
        {L"Ocean Blue", RGB(24, 43, 58)},
        {L"Forest Sage", RGB(26, 43, 36)},
        {L"Warm Sand", RGB(46, 38, 32)},
        {L"Deep Plum", RGB(42, 31, 46)},
    };
    struct OpacityPreset {
        PCWSTR label;
        BYTE opacity;
    };
    static constexpr OpacityPreset kOpacityPresets[] = {
        {L"0% (Solid)", 255},
        {L"15%", 217},
        {L"25%", 191},
        {L"35%", 166},
        {L"45%", 140},
        {L"55%", 115},
        {L"70%", 77},
        {L"85%", 38},
        {L"95% (Nearly invisible)", 13},
    };
    struct RadiusPreset {
        PCWSTR label;
        int radius;
    };
    static constexpr RadiusPreset kRadiusPresets[] = {
        {L"Sharp (4 px)", 4},
        {L"Subtle (8 px)", 8},
        {L"Rounded (14 px)", 14},
        {L"Soft (20 px)", 20},
        {L"Pill (26 px)", 26},
    };

    HMENU menu = CreatePopupMenu();
    HMENU alignMenu = CreatePopupMenu();
    HMENU colorMenu = CreatePopupMenu();
    HMENU opacityMenu = CreatePopupMenu();
    HMENU radiusMenu = CreatePopupMenu();
    HMENU fontMenu = CreatePopupMenu();
    if (!menu || !alignMenu || !colorMenu || !opacityMenu || !radiusMenu ||
        !fontMenu) {
        if (menu) DestroyMenu(menu);
        if (alignMenu) DestroyMenu(alignMenu);
        if (colorMenu) DestroyMenu(colorMenu);
        if (opacityMenu) DestroyMenu(opacityMenu);
        if (radiusMenu) DestroyMenu(radiusMenu);
        if (fontMenu) DestroyMenu(fontMenu);
        return;
    }

    std::vector<std::wstring> targetIds =
        (manager.IsGroupSelected(groupId) && manager.SelectedCount() > 1)
            ? manager.SelectedGroupIdsInOrder()
            : std::vector<std::wstring>{groupId};
    bool isMulti = targetIds.size() > 1;
    bool allLocked = true;
    bool allAutoLayout = true;
    for (const auto& tid : targetIds) {
        if (const DesktopGroup* tg = manager.FindById(tid)) {
            if (!tg->locked) allLocked = false;
            if (!tg->autoLayout) allAutoLayout = false;
        }
    }

    if (isMulti) {
        std::wstring hdr =
            std::to_wstring(targetIds.size()) + L" groups selected";
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, hdr.c_str());
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    } else {
        AppendMenuW(menu, MF_STRING, kCmdRename,
                    g->name.empty() ? L"Add name" : L"Rename group");
        if (!g->name.empty()) {
            AppendMenuW(menu, MF_STRING, kCmdClearName, L"Remove name");
        }
    }
    AppendMenuW(menu, MF_STRING | (allLocked ? MF_CHECKED : 0), kCmdToggleLock,
                isMulti ? L"Lock selected groups (connect each)"
                        : L"Lock group (connect as one unit)");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // Align / Center submenu (with smooth glide animations).
    AppendMenuW(alignMenu, MF_STRING, kCmdCenterH,
                L"Center horizontally on screen");
    AppendMenuW(alignMenu, MF_STRING, kCmdCenterV,
                L"Center vertically on screen");
    AppendMenuW(alignMenu, MF_STRING, kCmdCenterBoth,
                L"Center on screen (H + V)");
    if (isMulti) {
        AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(alignMenu, MF_STRING, kCmdAlignLeft, L"Align left edges");
        AppendMenuW(alignMenu, MF_STRING, kCmdAlignRight, L"Align right edges");
        AppendMenuW(alignMenu, MF_STRING, kCmdAlignTop, L"Align top edges");
        AppendMenuW(alignMenu, MF_STRING, kCmdAlignBottom,
                    L"Align bottom edges");
        if (targetIds.size() >= 3) {
            AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(alignMenu, MF_STRING, kCmdDistributeH,
                        L"Distribute horizontally");
            AppendMenuW(alignMenu, MF_STRING, kCmdDistributeV,
                        L"Distribute vertically");
        }
        AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(alignMenu, MF_STRING, kCmdMatchSize, L"Match size");
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(alignMenu),
                L"Align & center");

    for (UINT i = 0; i < ARRAYSIZE(kColorPresets); i++) {
        UINT flags = MF_STRING |
                     (g->bgColor == kColorPresets[i].color ? MF_CHECKED : 0);
        AppendMenuW(colorMenu, flags, kCmdColorPresetBase + i,
                    kColorPresets[i].label);
    }
    AppendMenuW(colorMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(colorMenu, MF_STRING, kCmdColorCustom, L"Custom color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(colorMenu),
                L"Background color");

    int closestOpIdx = 0;
    int bestOpDiff = 999;
    for (int i = 0; i < static_cast<int>(ARRAYSIZE(kOpacityPresets)); i++) {
        int diff = abs(static_cast<int>(g->opacity) -
                       static_cast<int>(kOpacityPresets[i].opacity));
        if (diff < bestOpDiff) {
            bestOpDiff = diff;
            closestOpIdx = i;
        }
    }
    for (UINT i = 0; i < ARRAYSIZE(kOpacityPresets); i++) {
        UINT flags =
            MF_STRING | (static_cast<int>(i) == closestOpIdx ? MF_CHECKED : 0);
        AppendMenuW(opacityMenu, flags, kCmdOpacityPresetBase + i,
                    kOpacityPresets[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opacityMenu),
                L"Transparency");

    for (UINT i = 0; i < ARRAYSIZE(kRadiusPresets); i++) {
        UINT flags =
            MF_STRING | (g->cornerRadius == kRadiusPresets[i].radius
                             ? MF_CHECKED
                             : 0);
        AppendMenuW(radiusMenu, flags, kCmdRadiusPresetBase + i,
                    kRadiusPresets[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(radiusMenu),
                L"Corner radius");
    BuildFontSubmenu(fontMenu, g->fontFamily, kCmdGroupFontPresetBase,
                     kCmdGroupFontCustom, true, kCmdGroupFontDefault);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fontMenu), L"Font");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    bool autoArrange = IsListViewAutoArrange(listView);
    AppendMenuW(menu, MF_STRING | (allAutoLayout ? MF_CHECKED : 0),
                kCmdToggleAutoLayout, L"Auto-arrange icons in uniform grid");
    AppendMenuW(menu, MF_STRING | (autoArrange ? MF_GRAYED : 0), kCmdOrganize,
                L"Organize icons inside");
    AppendMenuW(menu, MF_STRING | (autoArrange || allLocked ? MF_GRAYED : 0),
                kCmdSortByName, L"Sort icons A-Z");
    AppendMenuW(menu, MF_STRING | (isMulti || g->locked ? MF_GRAYED : 0),
                kCmdAutoFit, L"Auto-fit to icons");
    if (autoArrange) {
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0,
                    L"Note: disable Auto arrange icons to pin icons");
    }

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdNewGroup, L"New group");
    if (!manager.m_clock.enabled) {
        AppendMenuW(menu, MF_STRING, kCmdToggleClock, L"Show clock widget");
    }
    std::wstring delLabel =
        isMulti ? (L"Delete " + std::to_wstring(targetIds.size()) +
                   L" selected groups (keep icons)")
                : L"Delete group (keep icons)";
    AppendMenuW(menu, MF_STRING, kCmdDelete, delLabel.c_str());

    m_modalOpen = true;
    SetForegroundWindow(listView);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                screenPt.x, screenPt.y, listView, nullptr);
    PostMessageW(listView, WM_NULL, 0, 0);
    DestroyMenu(menu);  // Also destroys attached submenus.
    m_modalOpen = false;

    if (cmd == 0) {
        return;
    }

    int dpi = GetWindowDpiSafe(listView);
    auto applyAlign = [&](GroupAlignMode mode) {
        std::vector<GroupRectAnim> gAnims;
        std::vector<IconPosAnim> iAnims;
        manager.AlignOrCenterGroups(listView, targetIds, mode, dpi, &gAnims,
                                    &iAnims);
        for (const auto& ga : gAnims) {
            g_dragHandler.QueueGroupRectAnim(listView, manager, ga);
        }
        g_dragHandler.QueueIconPosAnims(listView, iAnims);
    };

    if (cmd == kCmdRename) {
        BeginRename(listView, manager, groupId, true);
    } else if (cmd == kCmdClearName) {
        manager.RenameGroup(groupId, L"");
        if (const DesktopGroup* cg = manager.FindById(groupId);
            cg && cg->autoLayout) {
            std::vector<IconPosAnim> iAnims;
            manager.ReflowGroupMembers(listView, groupId, dpi, true, &iAnims,
                                       false);
            g_dragHandler.QueueIconPosAnims(listView, iAnims);
        }
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdToggleLock) {
        bool newLocked = !allLocked;
        for (const auto& tid : targetIds) {
            manager.SetGroupLocked(tid, newLocked);
            if (newLocked) {
                manager.EnforceGroupLayouts(listView, tid);
            }
        }
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdToggleAutoLayout) {
        bool newAuto = !allAutoLayout;
        std::vector<IconPosAnim> iAnims;
        for (const auto& tid : targetIds) {
            manager.SetGroupAutoLayout(tid, newAuto);
            if (newAuto) {
                manager.ReflowGroupMembers(listView, tid, dpi, true, &iAnims,
                                           true);
            }
        }
        g_dragHandler.QueueIconPosAnims(listView, iAnims);
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdOrganize) {
        std::vector<IconPosAnim> iAnims;
        for (const auto& tid : targetIds) {
            manager.OrganizeGroupIcons(listView, tid, dpi, &iAnims);
        }
        g_dragHandler.QueueIconPosAnims(listView, iAnims);
    } else if (cmd == kCmdSortByName) {
        std::vector<IconPosAnim> iAnims;
        for (const auto& tid : targetIds) {
            manager.SortGroupMembersByName(listView, tid, dpi, &iAnims);
        }
        g_dragHandler.QueueIconPosAnims(listView, iAnims);
    } else if (cmd == kCmdAutoFit) {
        RECT before = {};
        if (const DesktopGroup* ag = manager.FindById(groupId)) {
            before = ag->effectiveRect;
        }
        manager.AutoFitGroup(listView, groupId, dpi);
        if (const DesktopGroup* ag = manager.FindById(groupId)) {
            if (!EqualRect(&before, &ag->effectiveRect)) {
                GroupRectAnim ga;
                ga.groupId = groupId;
                ga.from = before;
                ga.to = ag->effectiveRect;
                ga.startTick = GetTickCount();
                ga.durationMs = kAnimMoveMs;
                g_dragHandler.QueueGroupRectAnim(listView, manager, ga);
            }
        }
    } else if (cmd == kCmdCenterH) {
        applyAlign(GroupAlignMode::CenterH);
    } else if (cmd == kCmdCenterV) {
        applyAlign(GroupAlignMode::CenterV);
    } else if (cmd == kCmdCenterBoth) {
        applyAlign(GroupAlignMode::CenterBoth);
    } else if (cmd == kCmdAlignLeft) {
        applyAlign(GroupAlignMode::AlignLeft);
    } else if (cmd == kCmdAlignRight) {
        applyAlign(GroupAlignMode::AlignRight);
    } else if (cmd == kCmdAlignTop) {
        applyAlign(GroupAlignMode::AlignTop);
    } else if (cmd == kCmdAlignBottom) {
        applyAlign(GroupAlignMode::AlignBottom);
    } else if (cmd == kCmdDistributeH) {
        applyAlign(GroupAlignMode::DistributeH);
    } else if (cmd == kCmdDistributeV) {
        applyAlign(GroupAlignMode::DistributeV);
    } else if (cmd == kCmdMatchSize) {
        applyAlign(GroupAlignMode::MatchSize);
    } else if (cmd == kCmdDelete) {
        manager.DeleteGroups(targetIds);
        if (!manager.m_dyingVisuals.empty()) {
            g_dragHandler.EnsureAnimTimer(listView);
        }
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdNewGroup) {
        if (DesktopGroup* created = manager.CreateGroup(listView, dpi)) {
            manager.SelectSingleGroup(created->id);
            g_dragHandler.QueueSpawnPop(listView, manager, created->id);
            InvalidateDesktopRect(listView, &created->effectiveRect);
            BeginRename(listView, manager, created->id, true);
        }
    } else if (cmd == kCmdToggleClock) {
        manager.m_clock.enabled = true;
        manager.SaveNow();
        SYSTEMTIME st = {};
        GetLocalTime(&st);
        bool perSec = (manager.m_clock.showSeconds ||
                       manager.m_clock.style == ClockStyle::AnalogGlass);
        UINT ms = perSec
                      ? static_cast<UINT>(1000 - st.wMilliseconds + 15)
                      : static_cast<UINT>((60 - st.wSecond) * 1000 -
                                          st.wMilliseconds + 25);
        SetTimer(listView, kClockTimerId, ms, nullptr);
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdColorCustom) {
        DesktopGroup* cg = manager.FindById(groupId);
        if (cg) {
            static COLORREF customColors[16] = {};
            CHOOSECOLORW cc = {};
            cc.lStructSize = sizeof(cc);
            cc.hwndOwner = listView;
            cc.rgbResult = cg->bgColor;
            cc.lpCustColors = customColors;
            cc.Flags = CC_FULLOPEN | CC_RGBINIT;
            m_modalOpen = true;
            BOOL picked = ChooseColorW(&cc);
            m_modalOpen = false;
            if (picked) {
                bool light = IsLightColor(cc.rgbResult);
                for (const auto& tid : targetIds) {
                    if (DesktopGroup* cg2 = manager.FindById(tid)) {
                        cg2->bgColor = cc.rgbResult;
                        cg2->borderColor =
                            light ? RGB(0, 0, 0) : RGB(255, 255, 255);
                        cg2->borderOpacity = light ? 38 : 48;
                    }
                }
                manager.SaveNow();
                InvalidateDesktopRect(listView, nullptr);
            }
        }
    } else if (cmd >= kCmdColorPresetBase &&
               cmd < kCmdColorPresetBase + ARRAYSIZE(kColorPresets)) {
        COLORREF pickedColor = kColorPresets[cmd - kCmdColorPresetBase].color;
        bool light = IsLightColor(pickedColor);
        for (const auto& tid : targetIds) {
            if (DesktopGroup* cg = manager.FindById(tid)) {
                cg->bgColor = pickedColor;
                cg->borderColor = light ? RGB(0, 0, 0) : RGB(255, 255, 255);
                cg->borderOpacity = light ? 38 : 48;
            }
        }
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd >= kCmdOpacityPresetBase &&
               cmd < kCmdOpacityPresetBase + ARRAYSIZE(kOpacityPresets)) {
        BYTE op = kOpacityPresets[cmd - kCmdOpacityPresetBase].opacity;
        for (const auto& tid : targetIds) {
            if (DesktopGroup* cg = manager.FindById(tid)) {
                cg->opacity = op;
            }
        }
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd >= kCmdRadiusPresetBase &&
               cmd < kCmdRadiusPresetBase + ARRAYSIZE(kRadiusPresets)) {
        int rad = kRadiusPresets[cmd - kCmdRadiusPresetBase].radius;
        for (const auto& tid : targetIds) {
            if (DesktopGroup* cg = manager.FindById(tid)) {
                cg->cornerRadius = rad;
            }
        }
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdGroupFontDefault) {
        for (const auto& tid : targetIds) {
            if (DesktopGroup* cg = manager.FindById(tid)) {
                cg->fontFamily.clear();
            }
        }
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd >= kCmdGroupFontPresetBase &&
               cmd < kCmdGroupFontPresetBase + ARRAYSIZE(kInstalledFontPresets)) {
        PCWSTR fam = kInstalledFontPresets[cmd - kCmdGroupFontPresetBase];
        for (const auto& tid : targetIds) {
            if (DesktopGroup* cg = manager.FindById(tid)) {
                cg->fontFamily = fam;
            }
        }
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdGroupFontCustom) {
        std::wstring picked;
        m_modalOpen = true;
        bool ok = PromptInstalledFont(listView, g->fontFamily, FW_MEDIUM,
                                      &picked);
        m_modalOpen = false;
        if (ok) {
            for (const auto& tid : targetIds) {
                if (DesktopGroup* cg = manager.FindById(tid)) {
                    cg->fontFamily = picked;
                }
            }
            manager.SaveNow();
            InvalidateDesktopRect(listView, nullptr);
        }
    }
}

void GroupCreationUI::ShowPlusContextMenu(HWND listView,
                                          DesktopGroupManager& manager,
                                          POINT screenPt) {
    if (m_modalOpen) {
        return;
    }
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    bool autoArrange = IsListViewAutoArrange(listView);
    AppendMenuW(menu, MF_STRING, kCmdNewGroup, L"New group");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (manager.m_clock.enabled ? MF_CHECKED : 0),
                kCmdToggleClock, L"Show clock widget");
    AppendMenuW(menu, MF_STRING | (manager.m_stats.enabled ? MF_CHECKED : 0),
                kCmdToggleStats, L"Show system stats (CPU/RAM/Disk)");
    AppendMenuW(menu, MF_STRING | (manager.m_focus.enabled ? MF_CHECKED : 0),
                kCmdToggleFocus, L"Show focus timer bar");
    AppendMenuW(menu, MF_STRING | (manager.m_todo.enabled ? MF_CHECKED : 0),
                kCmdToggleTodo, L"Show daily to-do widget");
    AppendMenuW(menu, MF_STRING, kCmdOpenPomodoro,
                L"Open full-screen Pomodoro");
    HMENU tbMenu = CreatePopupMenu();
    AppendMenuW(tbMenu,
                MF_STRING |
                    (manager.m_autoHideTaskbarOnDesktop ? MF_CHECKED : 0),
                kCmdToggleTaskbarAutoHide, L"Auto-hide on desktop");
    AppendMenuW(tbMenu, MF_SEPARATOR, 0, nullptr);
    static constexpr PCWSTR kTbStyles[] = {
        L"Style: Normal (native)",
        L"Style: Floating rounded dock",
        L"Style: Translucent acrylic glass",
        L"Style: Floating glass dock",
        L"Style: OS26 Liquid Glass (Clear MacDock)",
    };
    for (UINT i = 0; i < ARRAYSIZE(kTbStyles); i++) {
        AppendMenuW(
            tbMenu,
            MF_STRING |
                (manager.m_desktopTaskbarStyle == static_cast<int>(i)
                     ? MF_CHECKED
                     : 0),
            kCmdTaskbarStyleBase + i, kTbStyles[i]);
    }
    AppendMenuW(tbMenu, MF_SEPARATOR, 0, nullptr);
    static constexpr PCWSTR kTbWidths[] = {
        L"Dock size: Mini (macOS)",
        L"Dock size: Compact",
        L"Dock size: Medium",
        L"Dock size: Wide",
    };
    for (UINT i = 0; i < ARRAYSIZE(kTbWidths); i++) {
        AppendMenuW(
            tbMenu,
            MF_STRING |
                (manager.m_desktopTaskbarWidthMode == static_cast<int>(i)
                     ? MF_CHECKED
                     : 0),
            kCmdTaskbarWidthBase + i, kTbWidths[i]);
    }
    AppendMenuW(tbMenu, MF_SEPARATOR, 0, nullptr);
    static constexpr struct { PCWSTR label; int px; } kTbLifts[] = {
        {L"Lift: Low (8 px)", 8},
        {L"Lift: macOS (18 px)", 18},
        {L"Lift: High (28 px)", 28},
        {L"Lift: Extra high (40 px)", 40},
    };
    for (UINT i = 0; i < ARRAYSIZE(kTbLifts); i++) {
        AppendMenuW(
            tbMenu,
            MF_STRING |
                (manager.m_desktopTaskbarLiftPx == kTbLifts[i].px
                     ? MF_CHECKED
                     : 0),
            kCmdTaskbarLiftBase + i, kTbLifts[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(tbMenu),
                L"Desktop taskbar");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (manager.Groups().empty() ? MF_GRAYED : 0),
                kCmdCenterAll, L"Center all groups on screen");
    AppendMenuW(menu, MF_STRING | (autoArrange ? MF_GRAYED : 0),
                kCmdOrganizeAll, L"Organize icons in all groups");
    AppendMenuW(menu, MF_STRING, kCmdRefreshAll, L"Refresh group members");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdFontEverywhere,
                L"Change font everywhere...");
    AppendMenuW(menu, MF_STRING, kCmdFontResetAll,
                L"Reset all fonts to default");
    if (autoArrange) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0,
                    L"Note: disable Auto arrange icons to pin icons");
    }

    m_modalOpen = true;
    SetForegroundWindow(listView);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                screenPt.x, screenPt.y, listView, nullptr);
    PostMessageW(listView, WM_NULL, 0, 0);
    DestroyMenu(menu);
    m_modalOpen = false;

    int dpi = GetWindowDpiSafe(listView);
    if (cmd == kCmdNewGroup) {
        if (DesktopGroup* created = manager.CreateGroup(listView, dpi)) {
            manager.SelectSingleGroup(created->id);
            g_dragHandler.QueueSpawnPop(listView, manager, created->id);
            InvalidateDesktopRect(listView, &created->effectiveRect);
            BeginRename(listView, manager, created->id, true);
        }
    } else if (cmd == kCmdToggleClock) {
        manager.m_clock.enabled = !manager.m_clock.enabled;
        manager.SaveNow();
        if (manager.m_clock.enabled) {
            SYSTEMTIME st = {};
            GetLocalTime(&st);
            bool perSec = (manager.m_clock.showSeconds ||
                           manager.m_clock.style == ClockStyle::AnalogGlass);
            UINT ms = perSec
                          ? static_cast<UINT>(1000 - st.wMilliseconds + 15)
                          : static_cast<UINT>((60 - st.wSecond) * 1000 -
                                              st.wMilliseconds + 25);
            SetTimer(listView, kClockTimerId, ms, nullptr);
        } else {
            KillTimer(listView, kClockTimerId);
        }
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdToggleStats) {
        manager.m_stats.enabled = !manager.m_stats.enabled;
        manager.SaveNow();
        if (manager.m_stats.enabled) {
            manager.m_statsSampler.Sample(manager.m_statsData);
            SetTimer(listView, kStatsTimerId, kStatsPollMs, nullptr);
        } else {
            KillTimer(listView, kStatsTimerId);
        }
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdToggleFocus) {
        manager.m_focus.enabled = !manager.m_focus.enabled;
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdToggleTodo) {
        manager.m_todo.enabled = !manager.m_todo.enabled;
        manager.SaveNow();
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdOpenPomodoro) {
        OpenPomodoroFullscreen(listView);
    } else if (cmd == kCmdToggleTaskbarAutoHide) {
        manager.m_autoHideTaskbarOnDesktop =
            !manager.m_autoHideTaskbarOnDesktop;
        manager.SaveNow();
        if (manager.m_autoHideTaskbarOnDesktop ||
            manager.m_desktopTaskbarStyle != 0) {
            SetTimer(listView, kTaskbarTimerId, kTaskbarPollMs, nullptr);
        } else {
            KillTimer(listView, kTaskbarTimerId);
            g_clearMacDock.Update(listView, manager, false, false);
            g_taskbarHider.RestoreAll();
        }
    } else if (cmd >= kCmdTaskbarStyleBase &&
               cmd < kCmdTaskbarStyleBase + 5) {
        manager.m_desktopTaskbarStyle =
            static_cast<int>(cmd - kCmdTaskbarStyleBase);
        manager.SaveNow();
        if (manager.m_autoHideTaskbarOnDesktop ||
            manager.m_desktopTaskbarStyle != 0) {
            bool wantDock = false;
            bool hasAppsNow = false;
            g_taskbarHider.Update(manager.m_autoHideTaskbarOnDesktop,
                                  manager.m_desktopTaskbarStyle,
                                  manager.m_desktopTaskbarWidthMode,
                                  manager.m_desktopTaskbarLiftPx,
                                  g_pomodoroOverlay.IsOpen(), &wantDock,
                                  g_clearMacDock.IsForceRevealNativeActive(),
                                  manager.m_dock.fullWidthInApps, &hasAppsNow);
            g_clearMacDock.Update(listView, manager, wantDock,
                                  manager.m_desktopTaskbarStyle == 4 &&
                                      !g_pomodoroOverlay.IsOpen(),
                                  hasAppsNow && manager.m_dock.fullWidthInApps);
            SetTimer(listView, kTaskbarTimerId, kTaskbarPollMs, nullptr);
        } else {
            KillTimer(listView, kTaskbarTimerId);
            g_clearMacDock.Update(listView, manager, false, false);
            g_taskbarHider.RestoreAll();
        }
    } else if (cmd >= kCmdTaskbarWidthBase &&
               cmd < kCmdTaskbarWidthBase + 4) {
        manager.m_desktopTaskbarWidthMode =
            static_cast<int>(cmd - kCmdTaskbarWidthBase);
        manager.SaveNow();
        bool wantDock = false;
        bool hasAppsNow = false;
        g_taskbarHider.Update(manager.m_autoHideTaskbarOnDesktop,
                              manager.m_desktopTaskbarStyle,
                              manager.m_desktopTaskbarWidthMode,
                              manager.m_desktopTaskbarLiftPx,
                              g_pomodoroOverlay.IsOpen(), &wantDock,
                              g_clearMacDock.IsForceRevealNativeActive(),
                              manager.m_dock.fullWidthInApps, &hasAppsNow);
        g_clearMacDock.Update(listView, manager, wantDock,
                              manager.m_desktopTaskbarStyle == 4 &&
                                  !g_pomodoroOverlay.IsOpen(),
                              hasAppsNow && manager.m_dock.fullWidthInApps);
    } else if (cmd >= kCmdTaskbarLiftBase &&
               cmd < kCmdTaskbarLiftBase + 4) {
        static constexpr int kLiftVals[4] = {8, 18, 28, 40};
        manager.m_desktopTaskbarLiftPx =
            kLiftVals[cmd - kCmdTaskbarLiftBase];
        manager.m_dock.liftPx = std::clamp(manager.m_desktopTaskbarLiftPx, 4, 48);
        manager.SaveNow();
        bool wantDock = false;
        bool hasAppsNow = false;
        g_taskbarHider.Update(manager.m_autoHideTaskbarOnDesktop,
                              manager.m_desktopTaskbarStyle,
                              manager.m_desktopTaskbarWidthMode,
                              manager.m_desktopTaskbarLiftPx,
                              g_pomodoroOverlay.IsOpen(), &wantDock,
                              g_clearMacDock.IsForceRevealNativeActive(),
                              manager.m_dock.fullWidthInApps, &hasAppsNow);
        g_clearMacDock.Update(listView, manager, wantDock,
                              manager.m_desktopTaskbarStyle == 4 &&
                                  !g_pomodoroOverlay.IsOpen(),
                              hasAppsNow && manager.m_dock.fullWidthInApps);
    } else if (cmd == kCmdCenterAll) {
        std::vector<std::wstring> ids;
        for (const auto& g : manager.Groups()) {
            ids.push_back(g.id);
        }
        std::vector<GroupRectAnim> gAnims;
        std::vector<IconPosAnim> iAnims;
        manager.AlignOrCenterGroups(listView, ids, GroupAlignMode::CenterBoth,
                                    dpi, &gAnims, &iAnims);
        for (const auto& ga : gAnims) {
            g_dragHandler.QueueGroupRectAnim(listView, manager, ga);
        }
        g_dragHandler.QueueIconPosAnims(listView, iAnims);
    } else if (cmd == kCmdOrganizeAll) {
        std::vector<IconPosAnim> iAnims;
        std::vector<std::wstring> ids;
        for (const auto& g : manager.Groups()) {
            ids.push_back(g.id);
        }
        for (const auto& id : ids) {
            manager.OrganizeGroupIcons(listView, id, dpi, &iAnims);
        }
        g_dragHandler.QueueIconPosAnims(listView, iAnims);
    } else if (cmd == kCmdRefreshAll) {
        manager.ReconcileMembers(listView);
        manager.RecomputeEffectiveRects(listView, dpi);
        InvalidateDesktopRect(listView, nullptr);
    } else if (cmd == kCmdFontEverywhere) {
        std::wstring picked;
        m_modalOpen = true;
        bool ok = PromptInstalledFont(listView, manager.m_clock.fontFamily,
                                      FW_BOLD, &picked);
        m_modalOpen = false;
        if (ok) {
            manager.m_clock.fontFamily = picked;
            manager.m_stats.fontFamily = picked;
            manager.m_todo.fontFamily = picked;
            manager.m_focus.fontFamily = picked;
            manager.m_dock.fontFamily = picked;
            for (auto& g : manager.Groups()) {
                g.fontFamily = picked;
            }
            manager.SaveNow();
            if (manager.m_desktopTaskbarStyle == 4) {
                g_clearMacDock.Update(listView, manager, true,
                                      !g_pomodoroOverlay.IsOpen(),
                                      g_clearMacDock.IsFullWidthActive());
            }
            InvalidateDesktopRect(listView, nullptr);
        }
    } else if (cmd == kCmdFontResetAll) {
        manager.m_clock.fontFamily = L"Segoe UI Variable Display";
        manager.m_stats.fontFamily.clear();
        manager.m_todo.fontFamily.clear();
        manager.m_focus.fontFamily = L"Segoe UI Variable Display";
        manager.m_dock.fontFamily.clear();
        for (auto& g : manager.Groups()) {
            g.fontFamily.clear();
        }
        manager.SaveNow();
        if (manager.m_desktopTaskbarStyle == 4) {
            g_clearMacDock.Update(listView, manager, true,
                                  !g_pomodoroOverlay.IsOpen(),
                                  g_clearMacDock.IsFullWidthActive());
        }
        InvalidateDesktopRect(listView, nullptr);
    }
}

void GroupCreationUI::ShowClockContextMenu(HWND listView,
                                           DesktopGroupManager& manager,
                                           POINT screenPt) {
    if (m_modalOpen) {
        return;
    }
    DesktopClockState& ck = manager.m_clock;

    struct ThemePreset { PCWSTR label; COLORREF color; };
    static constexpr ThemePreset kThemes[] = {
        {L"Dark Glass", RGB(24, 27, 34)},
        {L"Light Frost", RGB(244, 246, 250)},
        {L"Midnight Blue", RGB(18, 32, 52)},
        {L"Deep Forest", RGB(18, 36, 30)},
        {L"Warm Charcoal", RGB(40, 36, 34)},
        {L"Soft Plum", RGB(44, 28, 52)},
    };
    struct OpPreset { PCWSTR label; BYTE op; };
    static constexpr OpPreset kOps[] = {
        {L"0% (Solid)", 255},
        {L"20%", 204},
        {L"35%", 166},
        {L"50%", 128},
        {L"65%", 89},
        {L"80%", 51},
        {L"95% (Ultra clear)", 13},
    };
    struct ScalePreset { PCWSTR label; int pct; };
    static constexpr ScalePreset kScales[] = {
        {L"Tiny (65%)", 65},
        {L"Small (84%)", 84},
        {L"Normal (100%)", 100},
        {L"Large (125%)", 125},
        {L"Extra Large (155%)", 155},
        {L"Huge (190%)", 190},
        {L"Giant (230%)", 230},
    };
    struct WeightPreset { PCWSTR label; int weight; };
    static constexpr WeightPreset kWeights[] = {
        {L"Thin", FW_THIN},
        {L"Light", FW_LIGHT},
        {L"Regular", FW_NORMAL},
        {L"Medium", FW_MEDIUM},
        {L"SemiBold", FW_SEMIBOLD},
        {L"Bold", FW_BOLD},
    };
    struct ColorOpt { PCWSTR label; COLORREF color; };
    static constexpr ColorOpt kTextColors[] = {
        {L"Pure White", RGB(255, 255, 255)},
        {L"Soft Cream", RGB(255, 244, 224)},
        {L"Obsidian Dark", RGB(18, 20, 26)},
        {L"Ice Blue", RGB(160, 222, 255)},
        {L"Mint", RGB(150, 242, 202)},
        {L"Coral", RGB(255, 132, 102)},
        {L"Soft Gold", RGB(255, 218, 128)},
        {L"Lavender", RGB(208, 184, 255)},
    };
    static constexpr ColorOpt kAccentColors[] = {
        {L"macOS Coral", RGB(255, 107, 74)},
        {L"Sky Blue", RGB(96, 205, 255)},
        {L"Emerald", RGB(80, 220, 150)},
        {L"Soft Gold", RGB(255, 208, 96)},
        {L"Rose Pink", RGB(255, 118, 168)},
        {L"Lavender", RGB(184, 156, 255)},
        {L"Pure White", RGB(255, 255, 255)},
    };
    struct RadOpt { PCWSTR label; int rad; };
    static constexpr RadOpt kRads[] = {
        {L"Sharp (0 px)", 0},
        {L"Subtle (8 px)", 8},
        {L"Rounded (16 px)", 16},
        {L"Squircle (22 px)", 22},
        {L"Soft (30 px)", 30},
        {L"Pill (40 px)", 40},
    };

    HMENU menu = CreatePopupMenu();
    HMENU styleMenu = CreatePopupMenu();
    HMENU sizeMenu = CreatePopupMenu();
    HMENU fontMenu = CreatePopupMenu();
    HMENU weightMenu = CreatePopupMenu();
    HMENU textColMenu = CreatePopupMenu();
    HMENU accentColMenu = CreatePopupMenu();
    HMENU dateColMenu = CreatePopupMenu();
    HMENU themeMenu = CreatePopupMenu();
    HMENU opMenu = CreatePopupMenu();
    HMENU radMenu = CreatePopupMenu();
    HMENU alignMenu = CreatePopupMenu();
    if (!menu || !styleMenu || !sizeMenu || !fontMenu || !weightMenu ||
        !textColMenu || !accentColMenu || !dateColMenu || !themeMenu ||
        !opMenu || !radMenu || !alignMenu) {
        for (HMENU hm : {menu, styleMenu, sizeMenu, fontMenu, weightMenu,
                         textColMenu, accentColMenu, dateColMenu, themeMenu,
                         opMenu, radMenu, alignMenu}) {
            if (hm) DestroyMenu(hm);
        }
        return;
    }

    const WCHAR* styleLabels[3] = {L"Digital Glass", L"Analog Dial",
                                   L"Floating Minimal"};
    for (int i = 0; i < 3; i++) {
        AppendMenuW(styleMenu,
                    MF_STRING | (static_cast<int>(ck.style) == i ? MF_CHECKED : 0),
                    kCmdClockStyleBase + i, styleLabels[i]);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(styleMenu),
                L"Clock style");

    // Size & free scaling submenu (also Ctrl+Wheel over the clock!).
    std::wstring curSizeHdr =
        L"Current scale: " + std::to_wstring(ck.fontScalePct) + L"%";
    AppendMenuW(sizeMenu, MF_STRING | MF_GRAYED, 0, curSizeHdr.c_str());
    AppendMenuW(sizeMenu, MF_STRING, kCmdClockScaleUp, L"Increase size (+12%)");
    AppendMenuW(sizeMenu, MF_STRING, kCmdClockScaleDown,
                L"Decrease size (-12%)");
    AppendMenuW(sizeMenu, MF_SEPARATOR, 0, nullptr);
    for (UINT i = 0; i < ARRAYSIZE(kScales); i++) {
        AppendMenuW(sizeMenu,
                    MF_STRING | (ck.fontScalePct == kScales[i].pct ? MF_CHECKED : 0),
                    kCmdClockScalePresetBase + i, kScales[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(sizeMenu),
                L"Font / clock size");

    // Font family submenu + full ChooseFontW picker.
    BuildFontSubmenu(fontMenu, ck.fontFamily, kCmdClockFontPresetBase,
                     kCmdClockFontCustom, false, 0);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fontMenu), L"Font");

    for (UINT i = 0; i < ARRAYSIZE(kWeights); i++) {
        AppendMenuW(weightMenu,
                    MF_STRING | (ck.fontWeight == kWeights[i].weight ? MF_CHECKED
                                                                     : 0),
                    kCmdClockWeightBase + i, kWeights[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(weightMenu),
                L"Font weight");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // Colors: Time/Hands, Accent, Date.
    AppendMenuW(textColMenu,
                MF_STRING | (!ck.useCustomTextColor ? MF_CHECKED : 0),
                kCmdClockTextColorAuto, L"Auto (matches theme)");
    AppendMenuW(textColMenu, MF_SEPARATOR, 0, nullptr);
    for (UINT i = 0; i < ARRAYSIZE(kTextColors); i++) {
        AppendMenuW(textColMenu,
                    MF_STRING | (ck.useCustomTextColor &&
                                         ck.textColor == kTextColors[i].color
                                     ? MF_CHECKED
                                     : 0),
                    kCmdClockTextColorBase + i, kTextColors[i].label);
    }
    AppendMenuW(textColMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(textColMenu, MF_STRING, kCmdClockTextColorCustom,
                L"Custom text color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(textColMenu),
                L"Time / hands color");

    for (UINT i = 0; i < ARRAYSIZE(kAccentColors); i++) {
        AppendMenuW(accentColMenu,
                    MF_STRING | (ck.accentColor == kAccentColors[i].color
                                     ? MF_CHECKED
                                     : 0),
                    kCmdClockAccentBase + i, kAccentColors[i].label);
    }
    AppendMenuW(accentColMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(accentColMenu, MF_STRING, kCmdClockAccentCustom,
                L"Custom accent color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(accentColMenu),
                L"Accent color (AM/PM & seconds)");

    AppendMenuW(dateColMenu,
                MF_STRING | (!ck.useCustomDateColor ? MF_CHECKED : 0),
                kCmdClockDateColorAuto, L"Auto (muted)");
    AppendMenuW(dateColMenu, MF_STRING, kCmdClockDateColorMatch,
                L"Match time color");
    AppendMenuW(dateColMenu, MF_STRING, kCmdClockDateColorCustom,
                L"Custom date color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(dateColMenu),
                L"Date color");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // Background controls (can completely disable background!).
    AppendMenuW(menu,
                MF_STRING | (ck.showBackground &&
                                     ck.style != ClockStyle::MinimalFloating
                                 ? MF_CHECKED
                                 : 0),
                kCmdClockToggleBg, L"Show background card");
    AppendMenuW(menu, MF_STRING | (ck.showTextShadow ? MF_CHECKED : 0),
                kCmdClockToggleShadow, L"Soft text shadow");

    for (UINT i = 0; i < ARRAYSIZE(kThemes); i++) {
        AppendMenuW(themeMenu,
                    MF_STRING | (ck.bgColor == kThemes[i].color ? MF_CHECKED : 0),
                    kCmdClockThemeBase + i, kThemes[i].label);
    }
    AppendMenuW(themeMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(themeMenu, MF_STRING, kCmdClockThemeCustom,
                L"Custom background color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(themeMenu),
                L"Background color");

    int bestOp = 0, bestDiff = 999;
    for (int i = 0; i < static_cast<int>(ARRAYSIZE(kOps)); i++) {
        int d = abs(static_cast<int>(ck.opacity) - static_cast<int>(kOps[i].op));
        if (d < bestDiff) { bestDiff = d; bestOp = i; }
    }
    for (UINT i = 0; i < ARRAYSIZE(kOps); i++) {
        AppendMenuW(opMenu,
                    MF_STRING | (static_cast<int>(i) == bestOp ? MF_CHECKED : 0),
                    kCmdClockOpacityBase + i, kOps[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opMenu),
                L"Background transparency");

    for (UINT i = 0; i < ARRAYSIZE(kRads); i++) {
        AppendMenuW(radMenu,
                    MF_STRING | (ck.cornerRadius == kRads[i].rad ? MF_CHECKED
                                                                 : 0),
                    kCmdClockRadiusBase + i, kRads[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(radMenu),
                L"Corner radius");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (ck.is24Hour ? MF_CHECKED : 0), kCmdClock24h,
                L"24-hour clock");
    AppendMenuW(menu, MF_STRING | (ck.showSeconds ? MF_CHECKED : 0),
                kCmdClockSeconds, L"Show seconds");
    AppendMenuW(menu, MF_STRING | (ck.showDate ? MF_CHECKED : 0), kCmdClockDate,
                L"Show date");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 0,
                L"Center horizontally");
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 1,
                L"Center vertically");
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 2,
                L"Center on screen");
    AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 3, L"Top left");
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 4, L"Top right");
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 5, L"Bottom left");
    AppendMenuW(alignMenu, MF_STRING, kCmdClockAlignBase + 6, L"Bottom right");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(alignMenu),
                L"Align & center");

    AppendMenuW(menu, MF_STRING | (ck.locked ? MF_CHECKED : 0), kCmdClockLock,
                L"Lock position");
    AppendMenuW(menu, MF_STRING, kCmdClockReset, L"Reset clock to defaults");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdClockHide, L"Hide clock widget");

    m_modalOpen = true;
    SetForegroundWindow(listView);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                screenPt.x, screenPt.y, listView, nullptr);
    PostMessageW(listView, WM_NULL, 0, 0);
    DestroyMenu(menu);
    m_modalOpen = false;
    if (cmd == 0) {
        return;
    }

    int dpi = GetWindowDpiSafe(listView);
    RECT before = manager.GetClockCanonicalRect(listView, dpi);

    auto pickColor = [&](COLORREF initial, COLORREF* out) -> bool {
        static COLORREF customCols[16] = {};
        CHOOSECOLORW cc = {};
        cc.lStructSize = sizeof(cc);
        cc.hwndOwner = listView;
        cc.rgbResult = initial;
        cc.lpCustColors = customCols;
        cc.Flags = CC_FULLOPEN | CC_RGBINIT;
        m_modalOpen = true;
        BOOL ok = ChooseColorW(&cc);
        m_modalOpen = false;
        if (ok && out) {
            *out = cc.rgbResult;
            return true;
        }
        return false;
    };

    auto rescheduleClock = [&]() {
        if (!ck.enabled) {
            KillTimer(listView, kClockTimerId);
            return;
        }
        SYSTEMTIME st = {};
        GetLocalTime(&st);
        bool perSec = (ck.showSeconds || ck.style == ClockStyle::AnalogGlass);
        UINT ms = perSec
                      ? static_cast<UINT>(1000 - st.wMilliseconds + 15)
                      : static_cast<UINT>((60 - st.wSecond) * 1000 -
                                          st.wMilliseconds + 25);
        SetTimer(listView, kClockTimerId, ms, nullptr);
    };

    if (cmd >= kCmdClockStyleBase && cmd < kCmdClockStyleBase + 3) {
        ck.style = static_cast<ClockStyle>(cmd - kCmdClockStyleBase);
        if (ck.style == ClockStyle::DigitalGlass ||
            ck.style == ClockStyle::AnalogGlass) {
            ck.showBackground = true;
        }
        rescheduleClock();
        manager.SaveNow();
        RECT after = manager.GetClockCanonicalRect(listView, dpi);
        g_dragHandler.QueueClockRectAnim(listView, manager, before, after);
    } else if (cmd == kCmdClockScaleUp) {
        ck.fontScalePct = std::clamp(ck.fontScalePct + 12, 50, 260);
        manager.SaveNow();
        RECT after = manager.GetClockCanonicalRect(listView, dpi);
        g_dragHandler.QueueClockRectAnim(listView, manager, before, after);
    } else if (cmd == kCmdClockScaleDown) {
        ck.fontScalePct = std::clamp(ck.fontScalePct - 12, 50, 260);
        manager.SaveNow();
        RECT after = manager.GetClockCanonicalRect(listView, dpi);
        g_dragHandler.QueueClockRectAnim(listView, manager, before, after);
    } else if (cmd >= kCmdClockScalePresetBase &&
               cmd < kCmdClockScalePresetBase + ARRAYSIZE(kScales)) {
        ck.fontScalePct = kScales[cmd - kCmdClockScalePresetBase].pct;
        manager.SaveNow();
        RECT after = manager.GetClockCanonicalRect(listView, dpi);
        g_dragHandler.QueueClockRectAnim(listView, manager, before, after);
    } else if (cmd >= kCmdClockFontPresetBase &&
               cmd < kCmdClockFontPresetBase + ARRAYSIZE(kInstalledFontPresets)) {
        ck.fontFamily = kInstalledFontPresets[cmd - kCmdClockFontPresetBase];
        manager.SaveNow();
    } else if (cmd == kCmdClockFontCustom) {
        std::wstring picked;
        int pickedWeight = ck.fontWeight;
        m_modalOpen = true;
        bool ok = PromptInstalledFont(listView, ck.fontFamily, ck.fontWeight,
                                      &picked, &pickedWeight);
        m_modalOpen = false;
        if (ok) {
            ck.fontFamily = std::move(picked);
            ck.fontWeight = pickedWeight;
            manager.SaveNow();
        }
    } else if (cmd >= kCmdClockWeightBase &&
               cmd < kCmdClockWeightBase + ARRAYSIZE(kWeights)) {
        ck.fontWeight = kWeights[cmd - kCmdClockWeightBase].weight;
        manager.SaveNow();
    } else if (cmd == kCmdClockTextColorAuto) {
        ck.useCustomTextColor = false;
        manager.SaveNow();
    } else if (cmd >= kCmdClockTextColorBase &&
               cmd < kCmdClockTextColorBase + ARRAYSIZE(kTextColors)) {
        ck.useCustomTextColor = true;
        ck.textColor = kTextColors[cmd - kCmdClockTextColorBase].color;
        manager.SaveNow();
    } else if (cmd == kCmdClockTextColorCustom) {
        COLORREF picked = ck.textColor;
        if (pickColor(picked, &picked)) {
            ck.useCustomTextColor = true;
            ck.textColor = picked;
            manager.SaveNow();
        }
    } else if (cmd >= kCmdClockAccentBase &&
               cmd < kCmdClockAccentBase + ARRAYSIZE(kAccentColors)) {
        ck.accentColor = kAccentColors[cmd - kCmdClockAccentBase].color;
        manager.SaveNow();
    } else if (cmd == kCmdClockAccentCustom) {
        COLORREF picked = ck.accentColor;
        if (pickColor(picked, &picked)) {
            ck.accentColor = picked;
            manager.SaveNow();
        }
    } else if (cmd == kCmdClockDateColorAuto) {
        ck.useCustomDateColor = false;
        manager.SaveNow();
    } else if (cmd == kCmdClockDateColorMatch) {
        ck.useCustomDateColor = true;
        ck.dateColor = ck.useCustomTextColor
                           ? ck.textColor
                           : (IsLightColor(ck.bgColor) && ck.showBackground
                                  ? RGB(18, 20, 26)
                                  : RGB(246, 248, 252));
        manager.SaveNow();
    } else if (cmd == kCmdClockDateColorCustom) {
        COLORREF picked = ck.dateColor;
        if (pickColor(picked, &picked)) {
            ck.useCustomDateColor = true;
            ck.dateColor = picked;
            manager.SaveNow();
        }
    } else if (cmd == kCmdClockToggleBg) {
        ck.showBackground = !ck.showBackground;
        if (ck.showBackground && ck.style == ClockStyle::MinimalFloating) {
            ck.style = ClockStyle::DigitalGlass;
        }
        manager.SaveNow();
    } else if (cmd == kCmdClockToggleShadow) {
        ck.showTextShadow = !ck.showTextShadow;
        manager.SaveNow();
    } else if (cmd >= kCmdClockThemeBase &&
               cmd < kCmdClockThemeBase + ARRAYSIZE(kThemes)) {
        ck.bgColor = kThemes[cmd - kCmdClockThemeBase].color;
        manager.SaveNow();
    } else if (cmd == kCmdClockThemeCustom) {
        COLORREF picked = ck.bgColor;
        if (pickColor(picked, &picked)) {
            ck.bgColor = picked;
            manager.SaveNow();
        }
    } else if (cmd >= kCmdClockOpacityBase &&
               cmd < kCmdClockOpacityBase + ARRAYSIZE(kOps)) {
        ck.opacity = kOps[cmd - kCmdClockOpacityBase].op;
        manager.SaveNow();
    } else if (cmd >= kCmdClockRadiusBase &&
               cmd < kCmdClockRadiusBase + ARRAYSIZE(kRads)) {
        ck.cornerRadius = kRads[cmd - kCmdClockRadiusBase].rad;
        manager.SaveNow();
    } else if (cmd == kCmdClock24h) {
        ck.is24Hour = !ck.is24Hour;
        manager.SaveNow();
    } else if (cmd == kCmdClockSeconds) {
        ck.showSeconds = !ck.showSeconds;
        rescheduleClock();
        manager.SaveNow();
    } else if (cmd == kCmdClockDate) {
        ck.showDate = !ck.showDate;
        manager.SaveNow();
    } else if (cmd == kCmdClockLock) {
        ck.locked = !ck.locked;
        manager.SaveNow();
    } else if (cmd == kCmdClockReset) {
        ck = DesktopClockState{};
        ck.is24Hour = SystemUses24HourClock();
        ck.enabled = true;
        rescheduleClock();
        manager.SaveNow();
    } else if (cmd == kCmdClockHide) {
        ck.enabled = false;
        KillTimer(listView, kClockTimerId);
        manager.SaveNow();
    } else if (cmd >= kCmdClockAlignBase && cmd < kCmdClockAlignBase + 7) {
        RECT wa = manager.GetPrimaryWorkAreaInClient(listView);
        SIZE sz = ck.GetSizePx(dpi);
        int margin = ScaleDpi(28, dpi);
        int waCx = (wa.left + wa.right) / 2;
        int waCy = (wa.top + wa.bottom) / 2;
        int nx = before.left, ny = before.top;
        switch (cmd - kCmdClockAlignBase) {
            case 0: nx = waCx - sz.cx / 2; break;
            case 1: ny = waCy - sz.cy / 2; break;
            case 2: nx = waCx - sz.cx / 2; ny = waCy - sz.cy / 2; break;
            case 3: nx = wa.left + margin; ny = wa.top + margin; break;
            case 4: nx = wa.right - margin - sz.cx; ny = wa.top + margin; break;
            case 5: nx = wa.left + margin; ny = wa.bottom - margin - sz.cy; break;
            case 6:
                nx = wa.right - margin - sz.cx;
                ny = wa.bottom - margin - sz.cy;
                break;
        }
        ck.x = nx;
        ck.y = ny;
        ck.hasSavedPos = true;
        manager.SaveNow();
        RECT after = manager.GetClockCanonicalRect(listView, dpi);
        g_dragHandler.QueueClockRectAnim(listView, manager, before, after);
    }

    InvalidateDesktopRect(listView, nullptr);
}

// ---------------------------------------------------------------------------
// Desktop IDropTarget vtable hooks (live highlight + external file drops)
// ---------------------------------------------------------------------------

using IDropTarget_DragEnter_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*,
                                                            IDataObject*,
                                                            DWORD,
                                                            POINTL,
                                                            DWORD*);
using IDropTarget_DragOver_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*,
                                                           DWORD,
                                                           POINTL,
                                                           DWORD*);
using IDropTarget_DragLeave_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*);
using IDropTarget_Drop_t = HRESULT(STDMETHODCALLTYPE*)(IDropTarget*,
                                                       IDataObject*,
                                                       DWORD,
                                                       POINTL,
                                                       DWORD*);

struct DropTargetHookSlot {
    void* vtableDragEnter = nullptr;
    IDropTarget_DragEnter_t origDragEnter = nullptr;
    IDropTarget_DragOver_t origDragOver = nullptr;
    IDropTarget_DragLeave_t origDragLeave = nullptr;
    IDropTarget_Drop_t origDrop = nullptr;
};

DropTargetHookSlot g_dropHookSlots[2] = {};
std::atomic<IDropTarget*> g_desktopDropTargets[2] = {{nullptr}, {nullptr}};
DWORD g_lastDropHookAttemptTick = 0;

static bool IsDesktopDropTarget(IDropTarget* self) {
    return self && (self == g_desktopDropTargets[0].load() ||
                    self == g_desktopDropTargets[1].load());
}

static void TrackDesktopDropTargetPtr(IDropTarget* target) {
    if (!target) {
        return;
    }
    if (g_desktopDropTargets[0].load() == target ||
        g_desktopDropTargets[1].load() == target) {
        return;
    }
    IDropTarget* expected = nullptr;
    if (!g_desktopDropTargets[0].compare_exchange_strong(expected, target)) {
        expected = nullptr;
        g_desktopDropTargets[1].compare_exchange_strong(expected, target);
    }
}

static HRESULT STDMETHODCALLTYPE DropTarget_DragEnter_HookImpl(
    IDropTarget* self,
    IDataObject* dataObj,
    DWORD keyState,
    POINTL pt,
    DWORD* effect,
    IDropTarget_DragEnter_t orig) {
    if (g_settings.enable_groups && IsDesktopDropTarget(self)) {
        HWND lv = g_desktopListView.load();
        if (lv && IsWindow(lv)) {
            g_dragHandler.OnDropTargetDragEnter(lv, {pt.x, pt.y}, g_manager);
        }
    }
    return orig(self, dataObj, keyState, pt, effect);
}

static HRESULT STDMETHODCALLTYPE DropTarget_DragOver_HookImpl(
    IDropTarget* self,
    DWORD keyState,
    POINTL pt,
    DWORD* effect,
    IDropTarget_DragOver_t orig) {
    if (g_settings.enable_groups && IsDesktopDropTarget(self)) {
        HWND lv = g_desktopListView.load();
        if (lv && IsWindow(lv)) {
            g_dragHandler.OnDropTargetDragOver(lv, {pt.x, pt.y}, g_manager);
        }
    }
    return orig(self, keyState, pt, effect);
}

static HRESULT STDMETHODCALLTYPE DropTarget_DragLeave_HookImpl(
    IDropTarget* self,
    IDropTarget_DragLeave_t orig) {
    if (g_settings.enable_groups && IsDesktopDropTarget(self)) {
        HWND lv = g_desktopListView.load();
        if (lv && IsWindow(lv)) {
            g_dragHandler.OnDropTargetDragLeave(lv, g_manager);
        }
    }
    return orig(self);
}

static HRESULT STDMETHODCALLTYPE DropTarget_Drop_HookImpl(
    IDropTarget* self,
    IDataObject* dataObj,
    DWORD keyState,
    POINTL pt,
    DWORD* effect,
    IDropTarget_Drop_t orig) {
    HRESULT hr = orig(self, dataObj, keyState, pt, effect);
    if (g_settings.enable_groups && IsDesktopDropTarget(self)) {
        HWND lv = g_desktopListView.load();
        if (lv && IsWindow(lv)) {
            g_dragHandler.OnDropTargetDrop(lv, {pt.x, pt.y}, g_manager);
        }
    }
    return hr;
}

static HRESULT STDMETHODCALLTYPE DropTarget_DragEnter_0(
    IDropTarget* self, IDataObject* d, DWORD k, POINTL pt, DWORD* e) {
    return DropTarget_DragEnter_HookImpl(self, d, k, pt, e,
                                         g_dropHookSlots[0].origDragEnter);
}
static HRESULT STDMETHODCALLTYPE DropTarget_DragOver_0(
    IDropTarget* self, DWORD k, POINTL pt, DWORD* e) {
    return DropTarget_DragOver_HookImpl(self, k, pt, e,
                                        g_dropHookSlots[0].origDragOver);
}
static HRESULT STDMETHODCALLTYPE DropTarget_DragLeave_0(IDropTarget* self) {
    return DropTarget_DragLeave_HookImpl(self, g_dropHookSlots[0].origDragLeave);
}
static HRESULT STDMETHODCALLTYPE DropTarget_Drop_0(
    IDropTarget* self, IDataObject* d, DWORD k, POINTL pt, DWORD* e) {
    return DropTarget_Drop_HookImpl(self, d, k, pt, e,
                                    g_dropHookSlots[0].origDrop);
}

static HRESULT STDMETHODCALLTYPE DropTarget_DragEnter_1(
    IDropTarget* self, IDataObject* d, DWORD k, POINTL pt, DWORD* e) {
    return DropTarget_DragEnter_HookImpl(self, d, k, pt, e,
                                         g_dropHookSlots[1].origDragEnter);
}
static HRESULT STDMETHODCALLTYPE DropTarget_DragOver_1(
    IDropTarget* self, DWORD k, POINTL pt, DWORD* e) {
    return DropTarget_DragOver_HookImpl(self, k, pt, e,
                                        g_dropHookSlots[1].origDragOver);
}
static HRESULT STDMETHODCALLTYPE DropTarget_DragLeave_1(IDropTarget* self) {
    return DropTarget_DragLeave_HookImpl(self, g_dropHookSlots[1].origDragLeave);
}
static HRESULT STDMETHODCALLTYPE DropTarget_Drop_1(
    IDropTarget* self, IDataObject* d, DWORD k, POINTL pt, DWORD* e) {
    return DropTarget_Drop_HookImpl(self, d, k, pt, e,
                                    g_dropHookSlots[1].origDrop);
}

static bool HookDropTargetVtable(IDropTarget* target, bool applyNow) {
    if (!target || g_lateHooksClosed ||
        InterlockedCompareExchange(&g_isUnloading, 0, 0) != 0) {
        return false;
    }

    TrackDesktopDropTargetPtr(target);

    void** vtable = *reinterpret_cast<void***>(target);
    if (!vtable || !vtable[3] || !vtable[4] || !vtable[5] || !vtable[6]) {
        return false;
    }

    void* fnEnter = vtable[3];
    if (g_dropHookSlots[0].vtableDragEnter == fnEnter ||
        g_dropHookSlots[1].vtableDragEnter == fnEnter) {
        return false;
    }

    int slot = !g_dropHookSlots[0].vtableDragEnter   ? 0
               : !g_dropHookSlots[1].vtableDragEnter ? 1
                                                     : -1;
    if (slot < 0) {
        return false;
    }

    DropTargetHookSlot& s = g_dropHookSlots[slot];
    s.vtableDragEnter = fnEnter;

    BOOL ok = TRUE;
    if (slot == 0) {
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_DragEnter_t>(vtable[3]),
            DropTarget_DragEnter_0, &s.origDragEnter);
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_DragOver_t>(vtable[4]),
            DropTarget_DragOver_0, &s.origDragOver);
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_DragLeave_t>(vtable[5]),
            DropTarget_DragLeave_0, &s.origDragLeave);
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_Drop_t>(vtable[6]),
            DropTarget_Drop_0, &s.origDrop);
    } else {
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_DragEnter_t>(vtable[3]),
            DropTarget_DragEnter_1, &s.origDragEnter);
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_DragOver_t>(vtable[4]),
            DropTarget_DragOver_1, &s.origDragOver);
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_DragLeave_t>(vtable[5]),
            DropTarget_DragLeave_1, &s.origDragLeave);
        ok &= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<IDropTarget_Drop_t>(vtable[6]),
            DropTarget_Drop_1, &s.origDrop);
    }

    if (ok && applyNow) {
        Wh_ApplyHookOperations();
        Wh_Log(L"Groups: hooked desktop IDropTarget (slot %d)", slot);
    }
    return ok != FALSE;
}

static void EnsureDesktopDropTargetHooks(HWND listView, bool applyNow) {
    if (!g_settings.enable_groups || !listView || g_lateHooksClosed ||
        InterlockedCompareExchange(&g_isUnloading, 0, 0) != 0) {
        return;
    }

    DWORD now = GetTickCount();
    if (applyNow && g_lastDropHookAttemptTick != 0 &&
        now - g_lastDropHookAttemptTick < 2000) {
        return;
    }
    g_lastDropHookAttemptTick = now ? now : 1;

    // Explorer registers its OLE drop target on either ListView or DefView.
    HWND candidates[2] = {listView, GetParent(listView)};
    bool needApply = false;
    for (HWND h : candidates) {
        if (!h || !IsWindow(h)) {
            continue;
        }
        auto* target = reinterpret_cast<IDropTarget*>(
            GetPropW(h, L"OleDropTargetInterface"));
        if (target && HookDropTargetVtable(target, false)) {
            needApply = true;
        }
    }
    if (needApply && applyNow) {
        Wh_ApplyHookOperations();
        Wh_Log(L"Groups: applied desktop IDropTarget hooks");
    }
}

using RegisterDragDrop_t = decltype(&RegisterDragDrop);
RegisterDragDrop_t RegisterDragDrop_Original = nullptr;

HRESULT WINAPI RegisterDragDrop_Hook(HWND hwnd, IDropTarget* pDropTarget) {
    HRESULT hr = RegisterDragDrop_Original(hwnd, pDropTarget);
    if (SUCCEEDED(hr) && g_settings.enable_groups && pDropTarget && hwnd) {
        HWND desktop = g_desktopListView.load();
        HWND defView = g_desktopDefView.load();
        if (hwnd == desktop || hwnd == defView || IsDesktopFolderView(hwnd)) {
            HookDropTargetVtable(pDropTarget, true);
        }
    }
    return hr;
}

// ---------------------------------------------------------------------------
// Desktop UI-thread entry points called from subclasses & DoDragDrop hook
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Free icon placement (disables Windows desktop grid snapping while enabled)
// ---------------------------------------------------------------------------

constexpr PCWSTR kOrigSnapToGridValue = L"orig_snap_to_grid";
bool g_restoringSnapToGrid = false;
bool g_lvSnapCleared = false;
bool g_fvSnapCleared = false;
int g_origSnapToGrid = -1;  // -1 unknown, 0 off, 1 on

static void EnsureFreeIconPlacement(HWND listView) {
    if (!g_settings.enable_groups || !g_settings.free_icon_placement ||
        !listView || !IsWindow(listView)) {
        return;
    }

    // 1. Disable Explorer's cached FWF_SNAPTOGRID flag via IFolderView2 so
    //    mouse drops also stop snapping to grid cells.
    if (!g_fvSnapCleared) {
        ComPtr<IFolderView2> fv2;
        if (DesktopItemResolver::AcquireDesktopFolderView2(listView, &fv2) &&
            fv2) {
            DWORD flags = 0;
            if (SUCCEEDED(fv2->GetCurrentFolderFlags(&flags))) {
                if (g_origSnapToGrid == -1) {
                    int stored = Wh_GetIntValue(kOrigSnapToGridValue, -1);
                    if (stored == 0 || stored == 1) {
                        g_origSnapToGrid = stored;
                    } else {
                        g_origSnapToGrid = (flags & FWF_SNAPTOGRID) ? 1 : 0;
                        Wh_SetIntValue(kOrigSnapToGridValue, g_origSnapToGrid);
                    }
                }
                if (flags & FWF_SNAPTOGRID) {
                    HRESULT hr = fv2->SetCurrentFolderFlags(FWF_SNAPTOGRID, 0);
                    Wh_Log(L"Groups: disabled FWF_SNAPTOGRID (hr=0x%08lX)", hr);
                }
                g_fvSnapCleared = true;
            }
        }
    }

    // 2. Always clear LVS_EX_SNAPTOGRID directly on SysListView32 so
    //    LVM_SETITEMPOSITION32 places icons at exact free pixel coordinates.
    DWORD exStyle = ListView_GetExtendedListViewStyle(listView);
    if (g_origSnapToGrid == -1) {
        int stored = Wh_GetIntValue(kOrigSnapToGridValue, -1);
        if (stored == 0 || stored == 1) {
            g_origSnapToGrid = stored;
        } else {
            g_origSnapToGrid = (exStyle & LVS_EX_SNAPTOGRID) ? 1 : 0;
            // Don't persist yet until IFolderView2 reads the authoritative
            // desktop flag (avoids clobbering on a non-desktop view).
        }
    }
    if (exStyle & LVS_EX_SNAPTOGRID) {
        SendMessageW(listView, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_SNAPTOGRID,
                     0);
        Wh_Log(L"Groups: cleared LVS_EX_SNAPTOGRID on desktop ListView");
    }
    g_lvSnapCleared = true;
}

static void RestoreDesktopGridSnapping(HWND listView) {
    int orig = g_origSnapToGrid;
    if (orig == -1) {
        orig = Wh_GetIntValue(kOrigSnapToGridValue, -1);
    }

    g_restoringSnapToGrid = true;
    if (orig == 1 && listView && IsWindow(listView)) {
        ComPtr<IFolderView2> fv2;
        if (DesktopItemResolver::AcquireDesktopFolderView2(listView, &fv2) &&
            fv2) {
            fv2->SetCurrentFolderFlags(FWF_SNAPTOGRID, FWF_SNAPTOGRID);
        }
        SendMessageW(listView, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_SNAPTOGRID,
                     LVS_EX_SNAPTOGRID);
        Wh_Log(L"Groups: restored original desktop Snap-to-Grid setting");
    }
    if (orig == 0 || orig == 1) {
        Wh_SetIntValue(kOrigSnapToGridValue, -1);
    }
    g_restoringSnapToGrid = false;
    g_origSnapToGrid = -1;
    g_lvSnapCleared = false;
    g_fvSnapCleared = false;
}

void GroupCreationUI::ShowStatsContextMenu(HWND listView,
                                           DesktopGroupManager& manager,
                                           POINT screenPt) {
    if (m_modalOpen) return;
    HMENU menu = CreatePopupMenu();
    HMENU styleMenu = CreatePopupMenu();
    HMENU bgMenu = CreatePopupMenu();
    HMENU opMenu = CreatePopupMenu();
    HMENU radMenu = CreatePopupMenu();
    HMENU fontMenu = CreatePopupMenu();
    HMENU alignMenu = CreatePopupMenu();
    if (!menu || !styleMenu || !bgMenu || !opMenu || !radMenu || !fontMenu ||
        !alignMenu) {
        if (menu) DestroyMenu(menu);
        if (styleMenu) DestroyMenu(styleMenu);
        if (bgMenu) DestroyMenu(bgMenu);
        if (opMenu) DestroyMenu(opMenu);
        if (radMenu) DestroyMenu(radMenu);
        if (fontMenu) DestroyMenu(fontMenu);
        if (alignMenu) DestroyMenu(alignMenu);
        return;
    }
    auto& st = manager.m_stats;
    AppendMenuW(styleMenu, MF_STRING | (st.style == 0 ? MF_CHECKED : 0), 2001,
                L"Circular rings");
    AppendMenuW(styleMenu, MF_STRING | (st.style == 1 ? MF_CHECKED : 0), 2002,
                L"Horizontal bars");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(styleMenu), L"Style");
    AppendMenuW(menu, MF_STRING | (st.showDisk ? MF_CHECKED : 0), 2003,
                L"Show system drive");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (st.showBackground ? MF_CHECKED : 0), 2004,
                L"Show background card");

    struct ColOpt { PCWSTR label; COLORREF color; };
    static constexpr ColOpt kBgs[] = {
        {L"Obsidian Dark", RGB(24, 27, 34)},
        {L"Midnight Slate", RGB(30, 34, 42)},
        {L"Frosted Light", RGB(242, 245, 250)},
        {L"Deep Ocean", RGB(18, 36, 52)},
        {L"Forest Glass", RGB(20, 42, 34)},
    };
    for (UINT i = 0; i < ARRAYSIZE(kBgs); i++) {
        AppendMenuW(bgMenu, MF_STRING | (st.bgColor == kBgs[i].color ? MF_CHECKED : 0),
                    2020 + i, kBgs[i].label);
    }
    AppendMenuW(bgMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(bgMenu, MF_STRING, 2029, L"Custom color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(bgMenu),
                L"Background color");

    static constexpr struct { PCWSTR label; BYTE op; } kOps[] = {
        {L"20%", 51}, {L"40%", 102}, {L"60%", 152}, {L"80%", 204}, {L"100%", 255}};
    for (UINT i = 0; i < ARRAYSIZE(kOps); i++) {
        AppendMenuW(opMenu, MF_STRING | (abs(st.opacity - kOps[i].op) < 18 ? MF_CHECKED : 0),
                    2030 + i, kOps[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opMenu),
                L"Transparency");

    static constexpr int kRads[] = {0, 10, 18, 26};
    for (UINT i = 0; i < ARRAYSIZE(kRads); i++) {
        std::wstring lbl = std::to_wstring(kRads[i]) + L" px";
        AppendMenuW(radMenu, MF_STRING | (st.cornerRadius == kRads[i] ? MF_CHECKED : 0),
                    2040 + i, lbl.c_str());
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(radMenu),
                L"Corner radius");
    BuildFontSubmenu(fontMenu, st.fontFamily, 2071, 2079, true, 2070);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fontMenu), L"Font");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, 2050, L"Center horizontally");
    AppendMenuW(alignMenu, MF_STRING, 2051, L"Center vertically");
    AppendMenuW(alignMenu, MF_STRING, 2052, L"Center on screen");
    AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, 2053, L"Top left");
    AppendMenuW(alignMenu, MF_STRING, 2054, L"Top right");
    AppendMenuW(alignMenu, MF_STRING, 2055, L"Bottom left");
    AppendMenuW(alignMenu, MF_STRING, 2056, L"Bottom right");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(alignMenu),
                L"Align & center");

    AppendMenuW(menu, MF_STRING | (st.locked ? MF_CHECKED : 0), 2060,
                L"Lock position");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 2061, L"Hide system stats");

    m_modalOpen = true;
    SetForegroundWindow(listView);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                screenPt.x, screenPt.y, listView, nullptr);
    PostMessageW(listView, WM_NULL, 0, 0);
    DestroyMenu(menu);
    m_modalOpen = false;
    if (!cmd) return;

    int dpi = GetWindowDpiSafe(listView);
    if (cmd == 2001) st.style = 0;
    else if (cmd == 2002) st.style = 1;
    else if (cmd == 2003) st.showDisk = !st.showDisk;
    else if (cmd == 2004) st.showBackground = !st.showBackground;
    else if (cmd >= 2020 && cmd < 2020 + ARRAYSIZE(kBgs)) st.bgColor = kBgs[cmd - 2020].color;
    else if (cmd == 2029) {
        static COLORREF custom[16] = {};
        CHOOSECOLORW cc = {};
        cc.lStructSize = sizeof(cc);
        cc.hwndOwner = listView;
        cc.lpCustColors = custom;
        cc.rgbResult = st.bgColor;
        cc.Flags = CC_FULLOPEN | CC_RGBINIT;
        if (ChooseColorW(&cc)) { st.bgColor = cc.rgbResult; st.showBackground = true; }
        else return;
    } else if (cmd >= 2030 && cmd < 2030 + ARRAYSIZE(kOps)) st.opacity = kOps[cmd - 2030].op;
    else if (cmd >= 2040 && cmd < 2040 + ARRAYSIZE(kRads)) st.cornerRadius = kRads[cmd - 2040];
    else if (cmd == 2070) st.fontFamily.clear();
    else if (cmd >= 2071 && cmd < 2071 + ARRAYSIZE(kInstalledFontPresets))
        st.fontFamily = kInstalledFontPresets[cmd - 2071];
    else if (cmd == 2079) {
        std::wstring picked;
        m_modalOpen = true;
        bool ok = PromptInstalledFont(listView, st.fontFamily, FW_BOLD, &picked);
        m_modalOpen = false;
        if (ok) st.fontFamily = std::move(picked);
        else return;
    }
    else if (cmd >= 2050 && cmd <= 2056) {
        manager.AlignWidget(WidgetKind::Stats, listView, cmd - 2050, dpi);
        InvalidateDesktopRect(listView, nullptr);
        return;
    } else if (cmd == 2060) st.locked = !st.locked;
    else if (cmd == 2061) {
        st.enabled = false;
        KillTimer(listView, kStatsTimerId);
    }
    manager.SaveNow();
    InvalidateDesktopRect(listView, nullptr);
}

void GroupCreationUI::ShowTodoContextMenu(HWND listView,
                                          DesktopGroupManager& manager,
                                          POINT screenPt,
                                          int rowIdx) {
    if (m_modalOpen) return;
    HMENU menu = CreatePopupMenu();
    HMENU bgMenu = CreatePopupMenu();
    HMENU opMenu = CreatePopupMenu();
    HMENU accMenu = CreatePopupMenu();
    HMENU fontMenu = CreatePopupMenu();
    HMENU alignMenu = CreatePopupMenu();
    if (!menu || !bgMenu || !opMenu || !accMenu || !fontMenu || !alignMenu) {
        if (menu) DestroyMenu(menu);
        if (bgMenu) DestroyMenu(bgMenu);
        if (opMenu) DestroyMenu(opMenu);
        if (accMenu) DestroyMenu(accMenu);
        if (fontMenu) DestroyMenu(fontMenu);
        if (alignMenu) DestroyMenu(alignMenu);
        return;
    }
    auto& td = manager.m_todo;
    AppendMenuW(menu, MF_STRING, 3001, L"Add task");
    if (rowIdx >= 0 && rowIdx < static_cast<int>(td.items.size())) {
        AppendMenuW(menu, MF_STRING, 3002,
                    td.items[rowIdx].done ? L"Mark undone" : L"Mark done");
        AppendMenuW(menu, MF_STRING, 3003, L"Edit task");
        AppendMenuW(menu, MF_STRING, 3004, L"Delete task");
    }
    bool anyDone = false;
    for (const auto& it : td.items) if (it.done) { anyDone = true; break; }
    AppendMenuW(menu, MF_STRING | (anyDone ? 0 : MF_GRAYED), 3005,
                L"Clear completed tasks");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3006,
                td.title.empty() ? L"Add header title" : L"Rename header");
    if (!td.title.empty()) {
        AppendMenuW(menu, MF_STRING, 3007, L"Remove header title");
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (td.showBackground ? MF_CHECKED : 0), 3008,
                L"Show background card");

    struct ColOpt { PCWSTR label; COLORREF color; };
    static constexpr ColOpt kBgs[] = {
        {L"Obsidian Dark", RGB(24, 27, 34)},
        {L"Midnight Slate", RGB(30, 34, 42)},
        {L"Frosted Light", RGB(242, 245, 250)},
        {L"Deep Ocean", RGB(18, 36, 52)},
        {L"Forest Glass", RGB(20, 42, 34)},
    };
    for (UINT i = 0; i < ARRAYSIZE(kBgs); i++) {
        AppendMenuW(bgMenu, MF_STRING | (td.bgColor == kBgs[i].color ? MF_CHECKED : 0),
                    3020 + i, kBgs[i].label);
    }
    AppendMenuW(bgMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(bgMenu, MF_STRING, 3029, L"Custom color...");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(bgMenu),
                L"Background color");

    static constexpr struct { PCWSTR label; BYTE op; } kOps[] = {
        {L"20%", 51}, {L"40%", 102}, {L"60%", 152}, {L"80%", 204}, {L"100%", 255}};
    for (UINT i = 0; i < ARRAYSIZE(kOps); i++) {
        AppendMenuW(opMenu, MF_STRING | (abs(td.opacity - kOps[i].op) < 18 ? MF_CHECKED : 0),
                    3030 + i, kOps[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opMenu),
                L"Transparency");

    static constexpr ColOpt kAccs[] = {
        {L"Sky Blue", RGB(120, 198, 255)},
        {L"Mint", RGB(122, 224, 168)},
        {L"Coral", RGB(255, 118, 86)},
        {L"Indigo", RGB(136, 154, 255)},
        {L"Gold", RGB(255, 210, 110)},
    };
    for (UINT i = 0; i < ARRAYSIZE(kAccs); i++) {
        AppendMenuW(accMenu, MF_STRING | (td.accentColor == kAccs[i].color ? MF_CHECKED : 0),
                    3040 + i, kAccs[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(accMenu),
                L"Accent color");
    BuildFontSubmenu(fontMenu, td.fontFamily, 3071, 3079, true, 3070);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fontMenu), L"Font");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, 3050, L"Center horizontally");
    AppendMenuW(alignMenu, MF_STRING, 3051, L"Center vertically");
    AppendMenuW(alignMenu, MF_STRING, 3052, L"Center on screen");
    AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, 3053, L"Top left");
    AppendMenuW(alignMenu, MF_STRING, 3054, L"Top right");
    AppendMenuW(alignMenu, MF_STRING, 3055, L"Bottom left");
    AppendMenuW(alignMenu, MF_STRING, 3056, L"Bottom right");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(alignMenu),
                L"Align & center");

    AppendMenuW(menu, MF_STRING | (td.locked ? MF_CHECKED : 0), 3060,
                L"Lock position");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3061, L"Hide to-do widget");

    m_modalOpen = true;
    SetForegroundWindow(listView);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                screenPt.x, screenPt.y, listView, nullptr);
    PostMessageW(listView, WM_NULL, 0, 0);
    DestroyMenu(menu);
    m_modalOpen = false;
    if (!cmd) return;

    int dpi = GetWindowDpiSafe(listView);
    if (cmd == 3001) { BeginTodoEdit(listView, manager, 1); return; }
    else if (cmd == 3002 && rowIdx >= 0) manager.ToggleTodoItem(static_cast<size_t>(rowIdx));
    else if (cmd == 3003 && rowIdx >= 0 && rowIdx < static_cast<int>(td.items.size())) {
        BeginTodoEdit(listView, manager, 2, td.items[rowIdx].id);
        return;
    } else if (cmd == 3004 && rowIdx >= 0) manager.DeleteTodoItem(static_cast<size_t>(rowIdx));
    else if (cmd == 3005) manager.ClearCompletedTodos();
    else if (cmd == 3006) { BeginTodoEdit(listView, manager, 3); return; }
    else if (cmd == 3007) td.title.clear();
    else if (cmd == 3008) td.showBackground = !td.showBackground;
    else if (cmd >= 3020 && cmd < 3020 + ARRAYSIZE(kBgs)) td.bgColor = kBgs[cmd - 3020].color;
    else if (cmd == 3029) {
        static COLORREF custom[16] = {};
        CHOOSECOLORW cc = {};
        cc.lStructSize = sizeof(cc);
        cc.hwndOwner = listView;
        cc.lpCustColors = custom;
        cc.rgbResult = td.bgColor;
        cc.Flags = CC_FULLOPEN | CC_RGBINIT;
        if (ChooseColorW(&cc)) { td.bgColor = cc.rgbResult; td.showBackground = true; }
        else return;
    } else if (cmd >= 3030 && cmd < 3030 + ARRAYSIZE(kOps)) td.opacity = kOps[cmd - 3030].op;
    else if (cmd >= 3040 && cmd < 3040 + ARRAYSIZE(kAccs)) td.accentColor = kAccs[cmd - 3040].color;
    else if (cmd == 3070) td.fontFamily.clear();
    else if (cmd >= 3071 && cmd < 3071 + ARRAYSIZE(kInstalledFontPresets))
        td.fontFamily = kInstalledFontPresets[cmd - 3071];
    else if (cmd == 3079) {
        std::wstring picked;
        m_modalOpen = true;
        bool ok = PromptInstalledFont(listView, td.fontFamily, FW_BOLD, &picked);
        m_modalOpen = false;
        if (ok) td.fontFamily = std::move(picked);
        else return;
    }
    else if (cmd >= 3050 && cmd <= 3056) {
        manager.AlignWidget(WidgetKind::Todo, listView, cmd - 3050, dpi);
        InvalidateDesktopRect(listView, nullptr);
        return;
    } else if (cmd == 3060) td.locked = !td.locked;
    else if (cmd == 3061) td.enabled = false;
    manager.SaveNow();
    InvalidateDesktopRect(listView, nullptr);
}

void GroupCreationUI::ShowFocusContextMenu(HWND listView,
                                           DesktopGroupManager& manager,
                                           POINT screenPt) {
    if (m_modalOpen) return;
    HMENU menu = CreatePopupMenu();
    HMENU modeMenu = CreatePopupMenu();
    HMENU durMenu = CreatePopupMenu();
    HMENU bgMenu = CreatePopupMenu();
    HMENU opMenu = CreatePopupMenu();
    HMENU fontMenu = CreatePopupMenu();
    HMENU alignMenu = CreatePopupMenu();
    if (!menu || !modeMenu || !durMenu || !bgMenu || !opMenu || !fontMenu ||
        !alignMenu) {
        if (menu) DestroyMenu(menu);
        if (modeMenu) DestroyMenu(modeMenu);
        if (durMenu) DestroyMenu(durMenu);
        if (bgMenu) DestroyMenu(bgMenu);
        if (opMenu) DestroyMenu(opMenu);
        if (fontMenu) DestroyMenu(fontMenu);
        if (alignMenu) DestroyMenu(alignMenu);
        return;
    }
    auto& fw = manager.m_focus;
    auto& rt = manager.m_pomodoro;
    AppendMenuW(menu, MF_STRING, 4001, L"Open full-screen Pomodoro");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 4002, rt.running ? L"Pause timer" : L"Start timer");
    AppendMenuW(menu, MF_STRING, 4003, L"Reset timer");
    AppendMenuW(menu, MF_STRING, 4004, L"Skip to next phase");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuW(modeMenu, MF_STRING | (rt.phase == PomodoroPhase::Focus ? MF_CHECKED : 0),
                4010, L"Focus");
    AppendMenuW(modeMenu, MF_STRING | (rt.phase == PomodoroPhase::ShortBreak ? MF_CHECKED : 0),
                4011, L"Short Break");
    AppendMenuW(modeMenu, MF_STRING | (rt.phase == PomodoroPhase::LongBreak ? MF_CHECKED : 0),
                4012, L"Long Break");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(modeMenu), L"Mode");

    static constexpr int kDurs[] = {15, 25, 35, 45, 50, 60};
    for (UINT i = 0; i < ARRAYSIZE(kDurs); i++) {
        std::wstring lbl = std::to_wstring(kDurs[i]) + L" minutes";
        AppendMenuW(durMenu, MF_STRING | (fw.focusMinutes == kDurs[i] ? MF_CHECKED : 0),
                    4020 + i, lbl.c_str());
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(durMenu),
                L"Focus duration");

    AppendMenuW(menu, MF_STRING | (fw.playChime ? MF_CHECKED : 0), 4005,
                L"Play chime on finish");
    AppendMenuW(menu, MF_STRING | (fw.autoAdvance ? MF_CHECKED : 0), 4006,
                L"Auto-start next session");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (fw.showBackground ? MF_CHECKED : 0), 4007,
                L"Show background card");
    AppendMenuW(menu, MF_STRING | (fw.lightMode ? MF_CHECKED : 0), 4008,
                L"Light mode (full-screen)");

    struct ColOpt { PCWSTR label; COLORREF color; };
    static constexpr ColOpt kBgs[] = {
        {L"Obsidian Dark", RGB(24, 27, 34)},
        {L"Midnight Slate", RGB(30, 34, 42)},
        {L"Frosted Light", RGB(242, 245, 250)},
        {L"Deep Indigo", RGB(22, 26, 48)},
    };
    for (UINT i = 0; i < ARRAYSIZE(kBgs); i++) {
        AppendMenuW(bgMenu, MF_STRING | (fw.bgColor == kBgs[i].color ? MF_CHECKED : 0),
                    4030 + i, kBgs[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(bgMenu),
                L"Background color");

    static constexpr struct { PCWSTR label; BYTE op; } kOps[] = {
        {L"20%", 51}, {L"40%", 102}, {L"60%", 152}, {L"80%", 204}, {L"100%", 255}};
    for (UINT i = 0; i < ARRAYSIZE(kOps); i++) {
        AppendMenuW(opMenu, MF_STRING | (abs(fw.opacity - kOps[i].op) < 18 ? MF_CHECKED : 0),
                    4040 + i, kOps[i].label);
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opMenu),
                L"Transparency");
    BuildFontSubmenu(fontMenu, fw.fontFamily, 4071, 4079, true, 4070);
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fontMenu), L"Font");

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, 4050, L"Center horizontally");
    AppendMenuW(alignMenu, MF_STRING, 4051, L"Center vertically");
    AppendMenuW(alignMenu, MF_STRING, 4052, L"Center on screen");
    AppendMenuW(alignMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(alignMenu, MF_STRING, 4053, L"Top left");
    AppendMenuW(alignMenu, MF_STRING, 4054, L"Top right");
    AppendMenuW(alignMenu, MF_STRING, 4055, L"Bottom left");
    AppendMenuW(alignMenu, MF_STRING, 4056, L"Bottom right");
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(alignMenu),
                L"Align & center");

    AppendMenuW(menu, MF_STRING | (fw.locked ? MF_CHECKED : 0), 4060,
                L"Lock position");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 4061, L"Hide focus timer bar");

    m_modalOpen = true;
    SetForegroundWindow(listView);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                screenPt.x, screenPt.y, listView, nullptr);
    PostMessageW(listView, WM_NULL, 0, 0);
    DestroyMenu(menu);
    m_modalOpen = false;
    if (!cmd) return;

    int dpi = GetWindowDpiSafe(listView);
    ULONGLONG now = GetTickCount64();
    if (cmd == 4001) { OpenPomodoroFullscreen(listView); return; }
    else if (cmd == 4002) {
        rt.ToggleRun(now);
        if (rt.running) SetTimer(listView, kFocusTimerId, kFocusTickMs, nullptr);
    } else if (cmd == 4003) rt.Reset(fw, now);
    else if (cmd == 4004) rt.AdvancePhase(fw, now, false);
    else if (cmd == 4005) fw.playChime = !fw.playChime;
    else if (cmd == 4006) fw.autoAdvance = !fw.autoAdvance;
    else if (cmd == 4007) fw.showBackground = !fw.showBackground;
    else if (cmd == 4008) fw.lightMode = !fw.lightMode;
    else if (cmd == 4010) rt.SetPhase(PomodoroPhase::Focus, fw, true, now);
    else if (cmd == 4011) rt.SetPhase(PomodoroPhase::ShortBreak, fw, true, now);
    else if (cmd == 4012) rt.SetPhase(PomodoroPhase::LongBreak, fw, true, now);
    else if (cmd >= 4020 && cmd < 4020 + ARRAYSIZE(kDurs)) {
        fw.focusMinutes = kDurs[cmd - 4020];
        if (rt.phase == PomodoroPhase::Focus && !rt.running) {
            rt.Reset(fw, now);
        }
    } else if (cmd >= 4030 && cmd < 4030 + ARRAYSIZE(kBgs)) fw.bgColor = kBgs[cmd - 4030].color;
    else if (cmd >= 4040 && cmd < 4040 + ARRAYSIZE(kOps)) fw.opacity = kOps[cmd - 4040].op;
    else if (cmd == 4070) fw.fontFamily.clear();
    else if (cmd >= 4071 && cmd < 4071 + ARRAYSIZE(kInstalledFontPresets))
        fw.fontFamily = kInstalledFontPresets[cmd - 4071];
    else if (cmd == 4079) {
        std::wstring picked;
        m_modalOpen = true;
        bool ok = PromptInstalledFont(listView, fw.fontFamily, FW_BOLD, &picked);
        m_modalOpen = false;
        if (ok) fw.fontFamily = std::move(picked);
        else return;
    }
    else if (cmd >= 4050 && cmd <= 4056) {
        manager.AlignWidget(WidgetKind::Focus, listView, cmd - 4050, dpi);
        InvalidateDesktopRect(listView, nullptr);
        return;
    } else if (cmd == 4060) fw.locked = !fw.locked;
    else if (cmd == 4061) fw.enabled = false;
    manager.SaveNow();
    InvalidateDesktopRect(listView, nullptr);
}

static void ScheduleNextClockTick(HWND listView) {
    if (!g_settings.enable_groups || !g_manager.m_clock.enabled ||
        !listView || !IsWindow(listView)) {
        if (listView && IsWindow(listView)) {
            KillTimer(listView, kClockTimerId);
        }
        return;
    }
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    bool perSecond = (g_manager.m_clock.showSeconds ||
                      g_manager.m_clock.style == ClockStyle::AnalogGlass);
    UINT delayMs =
        perSecond
            ? static_cast<UINT>(1000 - st.wMilliseconds + 15)
            : static_cast<UINT>((60 - st.wSecond) * 1000 - st.wMilliseconds +
                                25);
    SetTimer(listView, kClockTimerId, delayMs, nullptr);
}

static void EnsureInitialized(HWND listView) {
    if (!g_settings.enable_groups) {
        return;
    }
    if (!g_initialized) {
        g_initialized = true;
        g_manager.Initialize();
        if (listView && IsWindow(listView)) {
            EnsureFreeIconPlacement(listView);
            int dpi = GetWindowDpiSafe(listView);
            g_manager.RecomputeEffectiveRects(listView, dpi);
            SetTimer(listView, kReconcileTimerId, kReconcileStartupMs, nullptr);
            ScheduleNextClockTick(listView);
            if (g_manager.m_stats.enabled) {
                SetTimer(listView, kStatsTimerId, kStatsPollMs, nullptr);
            }
            if (g_manager.m_pomodoro.running) {
                SetTimer(listView, kFocusTimerId, kFocusTickMs, nullptr);
            }
            if (g_manager.m_autoHideTaskbarOnDesktop ||
                g_manager.m_desktopTaskbarStyle != 0) {
                SetTimer(listView, kTaskbarTimerId, kTaskbarPollMs, nullptr);
            }
        }
    }
}

static void OnPrePaint(HWND listView, HDC hdc, const RECT& paintRect) {
    if (!g_settings.enable_groups || g_isRenderingDragImage || !listView ||
        !hdc) {
        return;
    }
    EnsureInitialized(listView);
    EnsureDesktopDropTargetHooks(listView, true);
    g_manager.RecomputeEffectiveRects(listView, GetWindowDpiSafe(listView));
    g_renderer.PaintAll(listView, hdc, paintRect, g_manager);
}

static void OnReconcileTimer(HWND listView) {
    if (!g_settings.enable_groups || !listView || !IsWindow(listView)) {
        return;
    }
    EnsureInitialized(listView);
    if (!g_fvSnapCleared || !g_lvSnapCleared) {
        EnsureFreeIconPlacement(listView);
    }
    if (g_manager.NeedsReconcile(listView)) {
        g_manager.ReconcileMembers(listView);
        g_manager.RecomputeEffectiveRects(listView, GetWindowDpiSafe(listView));
        if (!g_dragHandler.IsActive() &&
            !g_dragHandler.IsOleDragOrSettleActive()) {
            g_manager.EnforceGroupLayouts(listView);
        }
        InvalidateDesktopRect(listView, nullptr);
    }
    // Keep checking lazily for external renames / creations / refreshes.
    SetTimer(listView, kReconcileTimerId, kReconcileIdleMs, nullptr);
}

static void OnDesktopLayoutChanged(HWND listView) {
    if (!g_settings.enable_groups || !listView || !IsWindow(listView)) {
        return;
    }
    EnsureInitialized(listView);
    g_fvSnapCleared = false;
    g_lvSnapCleared = false;
    EnsureFreeIconPlacement(listView);
    g_renderer.Clear();
    g_clearMacDock.InvalidateBackdrop();
    g_manager.RecomputeEffectiveRects(listView, GetWindowDpiSafe(listView));
    SetTimer(listView, kReconcileTimerId, kReconcileStartupMs, nullptr);
    InvalidateDesktopRect(listView, nullptr);
}

static void OnDesktopRecreated(HWND listView) {
    g_desktopDropTargets[0] = nullptr;
    g_desktopDropTargets[1] = nullptr;
    g_lastDropHookAttemptTick = 0;
    g_fvSnapCleared = false;
    g_lvSnapCleared = false;
    if (!g_settings.enable_groups || !listView) {
        return;
    }
    if (g_initialized &&
        GetWindowThreadProcessId(listView, nullptr) == GetCurrentThreadId()) {
        EnsureFreeIconPlacement(listView);
        g_renderer.Clear();
        g_manager.RecomputeEffectiveRects(listView, GetWindowDpiSafe(listView));
        SetTimer(listView, kReconcileTimerId, kReconcileStartupMs, nullptr);
    }
}

static void OnUninitOnDesktopThread(HWND listView, bool restoreGrid) {
    if (listView && IsWindow(listView)) {
        KillTimer(listView, kReconcileTimerId);
        KillTimer(listView, kDropSettleTimerId);
        KillTimer(listView, kDragHighlightTimerId);
        KillTimer(listView, kLayoutEnforceTimerId);
        KillTimer(listView, kAnimTimerId);
        KillTimer(listView, kClockTimerId);
        KillTimer(listView, kStatsTimerId);
        KillTimer(listView, kFocusTimerId);
        KillTimer(listView, kTaskbarTimerId);
    }
    g_clearMacDock.DestroyAndUnregister();
    g_taskbarHider.RestoreAll();
    g_pomodoroOverlay.DestroyAndUnregister();
    g_dragHandler.Reset(listView, g_manager);
    g_creationUI.Cleanup();
    g_manager.FlushIfDirty();
    if (restoreGrid) {
        RestoreDesktopGridSnapping(listView);
    }
    g_renderer.Clear();
    g_desktopDropTargets[0] = nullptr;
    g_desktopDropTargets[1] = nullptr;
    g_initialized = false;
}

}  // namespace DesktopGroups

// ---------------------------------------------------------------------------
// Desktop subclass
// ---------------------------------------------------------------------------

// Areas covered by the selected (dragged) items, with room for the glow.
static std::vector<RECT> GetSelectedItemRects(HWND listView) {
    std::vector<RECT> rects;

    for (int item = ListView_GetNextItem(listView, -1, LVNI_SELECTED);
         item >= 0;
         item = ListView_GetNextItem(listView, item, LVNI_SELECTED)) {
        RECT rect = {};
        if (ListView_GetItemRect(listView, item, &rect, LVIR_BOUNDS)) {
            InflateRect(&rect, 16, 16);
            rects.push_back(rect);
        }
    }

    return rects;
}

// Repaints the given areas right away instead of waiting for the low-priority
// WM_PAINT, which can lag noticeably while the system is busy. Only the
// desktop's own thread may paint synchronously.
static void RepaintDesktopAreas(HWND listView, const std::vector<RECT>& rects) {
    for (const RECT& rect : rects) {
        InvalidateRect(listView, &rect, FALSE);
    }

    if (!rects.empty() &&
        GetWindowThreadProcessId(listView, nullptr) == GetCurrentThreadId()) {
        UpdateWindow(listView);
    }
}

// Desktop thread only.
static void BeginHidingDraggedOriginals(HWND listView) {
    if (!g_settings.solid_drag || !g_desktopDragActive ||
        g_hideDraggedOriginals) {
        return;
    }

    g_draggedItemRects = GetSelectedItemRects(listView);

    g_draggedItemLabels.clear();
    for (int item = ListView_GetNextItem(listView, -1, LVNI_SELECTED);
         item >= 0;
         item = ListView_GetNextItem(listView, item, LVNI_SELECTED)) {
        WCHAR label[MAX_PATH] = {};
        LVITEMW lvItem = {};
        lvItem.iSubItem = 0;
        lvItem.pszText = label;
        lvItem.cchTextMax = ARRAYSIZE(label);
        SendMessageW(listView, LVM_GETITEMTEXTW, item,
                     reinterpret_cast<LPARAM>(&lvItem));
        if (label[0]) {
            g_draggedItemLabels.push_back(label);
        }
    }

    g_hideDraggedOriginals = true;
    RepaintDesktopAreas(listView, g_draggedItemRects);
}

// Desktop thread only. Repaints the old spots and, after a move, the new ones.
static void EndHidingDraggedOriginals(HWND listView) {
    if (!g_hideDraggedOriginals.exchange(false)) {
        return;
    }

    if (!IsWindow(listView)) {
        g_draggedItemRects.clear();
        g_draggedItemLabels.clear();
        return;
    }

    g_draggedItemLabels.clear();

    std::vector<RECT> rects = std::move(g_draggedItemRects);
    g_draggedItemRects.clear();

    for (const RECT& rect : GetSelectedItemRects(listView)) {
        rects.push_back(rect);
    }

    RepaintDesktopAreas(listView, rects);
}

static bool AnyDesktopDrawingFeatureEnabled() {
    return g_settings.hide_text || g_settings.hide_all_text ||
           g_settings.hide_arrows || g_settings.hide_shields ||
           g_settings.icon_glow || g_settings.solid_drag ||
           g_settings.enable_groups;
}

// Runs a message with the desktop-drawing hooks active, as if the desktop
// ListView were painting.
static LRESULT DefSubclassProcAsDesktopDrawing(HWND listView,
                                               bool isDragImage,
                                               HWND hWnd,
                                               UINT uMsg,
                                               WPARAM wParam,
                                               LPARAM lParam) {
    bool previous = g_isDrawingDesktop;
    HWND previousHwnd = g_drawingDesktopHwnd;
    bool previousDragImage = g_isRenderingDragImage;
    int previousPaintingItem = g_paintingItem;

    g_isDrawingDesktop = true;
    g_drawingDesktopHwnd = listView;
    g_isRenderingDragImage = isDragImage || previousDragImage;
    g_paintingItem = -1;

    LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);

    if (isDragImage && g_settings.solid_drag) {
        // The drag image window may be set up before DoDragDrop starts.
        DWORD tick = GetTickCount();
        g_desktopDragPendingTick = tick ? tick : 1;
    }

    g_isDrawingDesktop = previous;
    g_drawingDesktopHwnd = previousHwnd;
    g_isRenderingDragImage = previousDragImage;
    g_paintingItem = previousPaintingItem;
    return result;
}

static bool IsDragImageMessage(UINT uMsg) {
    return (g_dragImageMessage && uMsg == g_dragImageMessage) ||
           uMsg == LVM_CREATEDRAGIMAGE;
}

// Subclass of the desktop's SHELLDLL_DefView. dwRefData is the ListView.
LRESULT CALLBACK DesktopDefViewSubclass(HWND hWnd,
                                        UINT uMsg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        DWORD_PTR refData) {
    if (IsDragImageMessage(uMsg) && AnyDesktopDrawingFeatureEnabled()) {
        return DefSubclassProcAsDesktopDrawing(
            reinterpret_cast<HWND>(refData), true, hWnd, uMsg, wParam,
            lParam);
    }

    // Track which item the ListView is about to draw and paint desktop icon
    // groups behind icons during CDDS_PREPAINT. DefView still handles the
    // notification as usual.
    if (uMsg == WM_NOTIFY && lParam && g_isDrawingDesktop &&
        (g_settings.icon_glow || g_settings.solid_drag ||
         g_settings.enable_groups)) {
        auto* header = reinterpret_cast<NMHDR*>(lParam);
        HWND listView = reinterpret_cast<HWND>(refData);
        if (header->hwndFrom == listView && header->code == NM_CUSTOMDRAW) {
            auto* customDraw = reinterpret_cast<NMLVCUSTOMDRAW*>(lParam);

            if (customDraw->nmcd.dwDrawStage == CDDS_PREPAINT) {
                g_paintingItem = -1;
                LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                if (g_settings.enable_groups && !g_isRenderingDragImage &&
                    customDraw->nmcd.hdc) {
                    DesktopGroups::OnPrePaint(listView, customDraw->nmcd.hdc,
                                              customDraw->nmcd.rc);
                }
                return result | CDRF_NOTIFYITEMDRAW;
            }

            if (customDraw->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                g_paintingItem =
                    static_cast<int>(customDraw->nmcd.dwItemSpec);
            }
        }
    }

    if (uMsg == WM_NCDESTROY) {
        HWND expected = hWnd;
        g_desktopDefView.compare_exchange_strong(expected, nullptr);
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK DesktopListSubclass(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR) {

    if (IsDragImageMessage(uMsg) && AnyDesktopDrawingFeatureEnabled()) {
        return DefSubclassProcAsDesktopDrawing(
            hWnd, true, hWnd, uMsg, wParam, lParam);
    }

    // Desktop icon groups interaction (move, resize, "+", rename, menus).
    if (g_settings.enable_groups) {
        DesktopGroups::EnsureInitialized(hWnd);

        // Keep icon movement completely free from Windows' desktop grid while
        // free_icon_placement is enabled (original setting is restored on unload).
        if (g_settings.free_icon_placement &&
            !DesktopGroups::g_restoringSnapToGrid) {
            if (uMsg == LVM_SETEXTENDEDLISTVIEWSTYLE &&
                (wParam == 0 || (wParam & LVS_EX_SNAPTOGRID))) {
                lParam &= ~static_cast<LPARAM>(LVS_EX_SNAPTOGRID);
            } else if (uMsg == LVM_ARRANGE && wParam == LVA_SNAPTOGRID) {
                return TRUE;
            }
        }

        if (uMsg == WM_CTLCOLOREDIT) {
            if (HBRUSH br = DesktopGroups::g_creationUI.HandleCtlColorEdit(
                    reinterpret_cast<HDC>(wParam),
                    reinterpret_cast<HWND>(lParam))) {
                return reinterpret_cast<LRESULT>(br);
            }
        } else if (uMsg == WM_SETCURSOR) {
            if (LOWORD(lParam) == HTCLIENT &&
                DesktopGroups::g_dragHandler.OnSetCursor(
                    hWnd, DesktopGroups::g_manager)) {
                return TRUE;
            }
        } else if (uMsg == WM_LBUTTONDOWN) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (DesktopGroups::g_dragHandler.OnLButtonDown(
                    hWnd, pt, wParam, DesktopGroups::g_manager,
                    DesktopGroups::g_renderer, DesktopGroups::g_creationUI)) {
                return 0;
            }
        } else if (uMsg == WM_LBUTTONDBLCLK) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (DesktopGroups::g_dragHandler.OnLButtonDblClk(
                    hWnd, pt, DesktopGroups::g_manager,
                    DesktopGroups::g_creationUI)) {
                return 0;
            }
        } else if (uMsg == WM_LBUTTONUP) {
            if (DesktopGroups::g_dragHandler.OnLButtonUp(
                    hWnd, DesktopGroups::g_manager,
                    DesktopGroups::g_creationUI)) {
                return 0;
            }
        } else if (uMsg == WM_RBUTTONDOWN) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (DesktopGroups::g_dragHandler.OnRButtonDown(
                    hWnd, pt, DesktopGroups::g_manager,
                    DesktopGroups::g_renderer, DesktopGroups::g_creationUI)) {
                return 0;
            }
        } else if (uMsg == WM_RBUTTONUP) {
            if (DesktopGroups::g_dragHandler.ConsumeSwallowRButtonUp()) {
                return 0;
            }
        } else if (uMsg == WM_CONTEXTMENU) {
            if (DesktopGroups::g_dragHandler.ConsumeSwallowContextMenu()) {
                return 0;
            }
        } else if (uMsg == WM_CAPTURECHANGED) {
            if (DesktopGroups::g_dragHandler.IsActive()) {
                DesktopGroups::g_dragHandler.CancelActiveDrag(
                    hWnd, DesktopGroups::g_manager);
            }
        } else if (uMsg == WM_KEYDOWN && wParam == VK_ESCAPE) {
            if (DesktopGroups::g_dragHandler.IsActive()) {
                DesktopGroups::g_dragHandler.CancelActiveDrag(
                    hWnd, DesktopGroups::g_manager);
                return 0;
            }
            if (DesktopGroups::g_manager.SelectedCount() > 0) {
                DesktopGroups::g_manager.ClearSelection();
                DesktopGroups::InvalidateDesktopRect(hWnd, nullptr);
                return 0;
            }
        } else if (uMsg == WM_KEYDOWN && wParam == VK_DELETE) {
            if (!DesktopGroups::g_creationUI.EditHwnd() &&
                ListView_GetSelectedCount(hWnd) == 0 &&
                DesktopGroups::g_manager.SelectedCount() > 0) {
                auto ids =
                    DesktopGroups::g_manager.SelectedGroupIdsInOrder();
                DesktopGroups::g_manager.DeleteGroups(ids);
                if (!DesktopGroups::g_manager.m_dyingVisuals.empty()) {
                    DesktopGroups::g_dragHandler.EnsureAnimTimer(hWnd);
                }
                DesktopGroups::InvalidateDesktopRect(hWnd, nullptr);
                return 0;
            }
        } else if (uMsg == WM_MOUSEWHEEL &&
                   (GET_KEYSTATE_WPARAM(wParam) & MK_CONTROL)) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            MapWindowPoints(nullptr, hWnd, &pt, 1);
            int dpi = DesktopGroups::GetWindowDpiSafe(hWnd);
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            int step = delta > 0 ? 8 : -8;
            if (DesktopGroups::g_manager.m_clock.enabled) {
                RECT cr = DesktopGroups::g_manager.GetClockRect(hWnd, dpi);
                if (PtInRect(&cr, pt)) {
                    DesktopGroups::g_manager.m_clock.fontScalePct = std::clamp(
                        DesktopGroups::g_manager.m_clock.fontScalePct + step,
                        50, 260);
                    DesktopGroups::g_manager.SaveNow();
                    DesktopGroups::InvalidateDesktopRect(hWnd, nullptr);
                    return 0;
                }
            }
            if (DesktopGroups::g_manager.m_stats.enabled) {
                RECT sr = DesktopGroups::g_manager.GetStatsRect(hWnd, dpi);
                if (PtInRect(&sr, pt)) {
                    DesktopGroups::g_manager.m_stats.scalePct = std::clamp(
                        DesktopGroups::g_manager.m_stats.scalePct + step, 60,
                        220);
                    DesktopGroups::g_manager.SaveNow();
                    DesktopGroups::InvalidateDesktopRect(hWnd, nullptr);
                    return 0;
                }
            }
            if (DesktopGroups::g_manager.m_focus.enabled) {
                RECT fr = DesktopGroups::g_manager.GetFocusRect(hWnd, dpi);
                if (PtInRect(&fr, pt)) {
                    DesktopGroups::g_manager.m_focus.scalePct = std::clamp(
                        DesktopGroups::g_manager.m_focus.scalePct + step, 60,
                        220);
                    DesktopGroups::g_manager.SaveNow();
                    DesktopGroups::InvalidateDesktopRect(hWnd, nullptr);
                    return 0;
                }
            }
        } else if (uMsg == WM_MOUSEMOVE) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (DesktopGroups::g_dragHandler.IsActive()) {
                DesktopGroups::g_dragHandler.OnDragMouseMove(
                    hWnd, pt, DesktopGroups::g_manager);
                return 0;
            }
            DesktopGroups::g_dragHandler.OnMouseMoveHover(
                hWnd, pt, DesktopGroups::g_manager);
            if (!g_settings.hide_text && !g_settings.hide_all_text &&
                !g_trackingDesktopMouseLeave) {
                TRACKMOUSEEVENT track = {};
                track.cbSize = sizeof(track);
                track.dwFlags = TME_LEAVE;
                track.hwndTrack = hWnd;
                g_trackingDesktopMouseLeave =
                    TrackMouseEvent(&track) != FALSE;
            }
        } else if (uMsg == WM_MOUSELEAVE) {
            DesktopGroups::g_dragHandler.OnMouseLeave(
                hWnd, DesktopGroups::g_manager);
            if (!g_settings.hide_text && !g_settings.hide_all_text) {
                g_trackingDesktopMouseLeave = false;
            }
        } else if (uMsg == WM_DISPLAYCHANGE || uMsg == WM_DPICHANGED ||
                   uMsg == WM_SIZE) {
            DesktopGroups::OnDesktopLayoutChanged(hWnd);
        } else if (uMsg == WM_SETTINGCHANGE &&
                   (wParam == SPI_SETWORKAREA || wParam == SPI_SETICONMETRICS ||
                    wParam == 0)) {
            DesktopGroups::OnDesktopLayoutChanged(hWnd);
        } else if (uMsg == WM_KEYDOWN && wParam == VK_F5) {
            SetTimer(hWnd, DesktopGroups::kReconcileTimerId,
                     DesktopGroups::kReconcileStartupMs, nullptr);
        } else if (uMsg == WM_TIMER) {
            if (wParam == DesktopGroups::kReconcileTimerId) {
                DesktopGroups::OnReconcileTimer(hWnd);
                return 0;
            }
            if (wParam == DesktopGroups::kDropSettleTimerId) {
                DesktopGroups::g_dragHandler.OnDropSettleTimer(
                    hWnd, DesktopGroups::g_manager);
                return 0;
            }
            if (wParam == DesktopGroups::kDragHighlightTimerId) {
                DesktopGroups::g_dragHandler.OnDragHighlightTimer(
                    hWnd, DesktopGroups::g_manager);
                return 0;
            }
            if (wParam == DesktopGroups::kLayoutEnforceTimerId) {
                KillTimer(hWnd, DesktopGroups::kLayoutEnforceTimerId);
                if (!DesktopGroups::g_dragHandler.IsActive() &&
                    !DesktopGroups::g_dragHandler.IsOleDragOrSettleActive()) {
                    DesktopGroups::g_manager.EnforceGroupLayouts(hWnd);
                }
                return 0;
            }
            if (wParam == DesktopGroups::kAnimTimerId) {
                DesktopGroups::g_dragHandler.OnAnimTimer(
                    hWnd, DesktopGroups::g_manager);
                return 0;
            }
            if (wParam == DesktopGroups::kClockTimerId) {
                if (DesktopGroups::g_manager.m_clock.enabled) {
                    int dpi = DesktopGroups::GetWindowDpiSafe(hWnd);
                    RECT cr = DesktopGroups::g_manager.GetClockRect(hWnd, dpi);
                    InflateRect(&cr, DesktopGroups::ScaleDpi(14, dpi),
                                DesktopGroups::ScaleDpi(14, dpi));
                    DesktopGroups::InvalidateDesktopRect(hWnd, &cr);
                }
                DesktopGroups::ScheduleNextClockTick(hWnd);
                return 0;
            }
            if (wParam == DesktopGroups::kStatsTimerId) {
                if (DesktopGroups::g_manager.m_stats.enabled) {
                    DesktopGroups::g_manager.m_statsSampler.Sample(
                        DesktopGroups::g_manager.m_statsData);
                    int dpi = DesktopGroups::GetWindowDpiSafe(hWnd);
                    RECT sr = DesktopGroups::g_manager.GetStatsRect(hWnd, dpi);
                    InflateRect(&sr, DesktopGroups::ScaleDpi(14, dpi),
                                DesktopGroups::ScaleDpi(14, dpi));
                    DesktopGroups::InvalidateDesktopRect(hWnd, &sr);
                } else {
                    KillTimer(hWnd, DesktopGroups::kStatsTimerId);
                }
                return 0;
            }
            if (wParam == DesktopGroups::kFocusTimerId) {
                if (!DesktopGroups::g_pomodoroOverlay.IsOpen()) {
                    bool completed = false;
                    bool ticked = DesktopGroups::g_manager.m_pomodoro.Tick(
                        GetTickCount64(), DesktopGroups::g_manager.m_focus,
                        &completed);
                    if ((ticked || completed) &&
                        DesktopGroups::g_manager.m_focus.enabled) {
                        int dpi = DesktopGroups::GetWindowDpiSafe(hWnd);
                        RECT fr =
                            DesktopGroups::g_manager.GetFocusRect(hWnd, dpi);
                        InflateRect(&fr, DesktopGroups::ScaleDpi(14, dpi),
                                    DesktopGroups::ScaleDpi(14, dpi));
                        DesktopGroups::InvalidateDesktopRect(hWnd, &fr);
                    }
                }
                if (!DesktopGroups::g_manager.m_pomodoro.running) {
                    KillTimer(hWnd, DesktopGroups::kFocusTimerId);
                }
                return 0;
            }
            if (wParam == DesktopGroups::kTaskbarTimerId) {
                bool wantDock = false;
                bool hasAppsNow = false;
                bool anim = DesktopGroups::g_taskbarHider.Update(
                    DesktopGroups::g_manager.m_autoHideTaskbarOnDesktop,
                    DesktopGroups::g_manager.m_desktopTaskbarStyle,
                    DesktopGroups::g_manager.m_desktopTaskbarWidthMode,
                    DesktopGroups::g_manager.m_desktopTaskbarLiftPx,
                    DesktopGroups::g_pomodoroOverlay.IsOpen(), &wantDock,
                    DesktopGroups::g_clearMacDock.IsForceRevealNativeActive(),
                    DesktopGroups::g_manager.m_dock.fullWidthInApps,
                    &hasAppsNow);
                DesktopGroups::g_clearMacDock.Update(
                    hWnd, DesktopGroups::g_manager, wantDock,
                    DesktopGroups::g_manager.m_desktopTaskbarStyle == 4 &&
                        !DesktopGroups::g_pomodoroOverlay.IsOpen(),
                    hasAppsNow &&
                        DesktopGroups::g_manager.m_dock.fullWidthInApps);
                UINT nextMs = anim ? 16 : DesktopGroups::kTaskbarPollMs;
                if (DesktopGroups::g_manager.m_autoHideTaskbarOnDesktop ||
                    DesktopGroups::g_manager.m_desktopTaskbarStyle != 0) {
                    SetTimer(hWnd, DesktopGroups::kTaskbarTimerId, nextMs,
                             nullptr);
                } else {
                    KillTimer(hWnd, DesktopGroups::kTaskbarTimerId);
                }
                return 0;
            }
        }
    }

    if ((g_settings.hide_text || g_settings.hide_all_text) &&
        uMsg == WM_MOUSEMOVE) {
        if (!g_trackingDesktopMouseLeave) {
            TRACKMOUSEEVENT track = {};
            track.cbSize = sizeof(track);
            track.dwFlags = TME_LEAVE;
            track.hwndTrack = hWnd;
            g_trackingDesktopMouseLeave =
                TrackMouseEvent(&track) != FALSE;
        }

        POINT point = {static_cast<short>(LOWORD(lParam)),
                        static_cast<short>(HIWORD(lParam))};
        LVHITTESTINFO hit = {};
        hit.pt = point;
        int hovered = static_cast<int>(SendMessageW(
            hWnd, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)));
        if (hovered != g_hoveredDesktopItem) {
            g_hoveredDesktopItem = hovered;
        }
        // Refresh the hover label while the pointer moves over the desktop.
        BOOL erase = (!g_settings.enable_groups ||
                      DesktopGroups::IsListViewDoubleBuffered(hWnd))
                         ? FALSE
                         : TRUE;
        InvalidateRect(hWnd, nullptr, erase);
    } else if ((g_settings.hide_text || g_settings.hide_all_text) &&
               uMsg == WM_MOUSELEAVE) {
        g_trackingDesktopMouseLeave = false;
        if (g_hoveredDesktopItem != -1) {
            g_hoveredDesktopItem = -1;
            BOOL erase = (!g_settings.enable_groups ||
                          DesktopGroups::IsListViewDoubleBuffered(hWnd))
                             ? FALSE
                             : TRUE;
            InvalidateRect(hWnd, nullptr, erase);
        }
    }

    if ((uMsg == WM_PAINT || uMsg == WM_PRINTCLIENT) &&
        AnyDesktopDrawingFeatureEnabled()) {

        EnsureDesktopDrawHooks(hWnd);

        if (g_settings.hide_text && !g_settings.hide_all_text) {
            UpdateShortcutCache(hWnd);
        }

        if (g_settings.hide_shields &&
            ShieldIconCacheNeedsRefresh(hWnd)) {
            // Check again shortly if the rebuild ran or was throttled:
            // Explorer may still be swapping placeholder icons for real ones,
            // and without the check a stale map would only be fixed by the
            // next repaint (e.g. hovering an icon). After a failure, retrying
            // right away won't help, so wait for the next paint instead.
            if (UpdateShieldedShortcutIconCache(hWnd) !=
                ShieldRebuildResult::Failed) {
                SetTimer(hWnd, kShieldRefreshTimerId, kShieldRefreshRetryMs,
                         nullptr);
            }
        }

        return DefSubclassProcAsDesktopDrawing(
            hWnd, false, hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == WM_TIMER && wParam == kGlowFadeTimerId) {
        OnGlowFadeTimer(hWnd);
        return 0;
    }

    if (uMsg == WM_TIMER && wParam == kShieldRefreshTimerId) {
        KillTimer(hWnd, kShieldRefreshTimerId);

        if (g_settings.hide_shields &&
            InterlockedCompareExchange(&g_isUnloading, 0, 0) == 0 &&
            ShieldIconCacheNeedsRefresh(hWnd)) {
            switch (UpdateShieldedShortcutIconCache(hWnd)) {
                case ShieldRebuildResult::Rebuilt:
                    InvalidateRect(hWnd, nullptr, FALSE);
                    break;
                case ShieldRebuildResult::Skipped:
                    SetTimer(hWnd, kShieldRefreshTimerId,
                             kShieldRefreshRetryMs, nullptr);
                    break;
                case ShieldRebuildResult::Failed:
                    break;
            }
        }

        return 0;
    }

    if (g_hideDraggedMessage && uMsg == g_hideDraggedMessage) {
        BeginHidingDraggedOriginals(hWnd);
        return 0;
    }

    if (g_uninitMessage && uMsg == g_uninitMessage) {
        // Runs on the desktop thread, between paints, so nothing is using the
        // caches while they're freed.
        KillTimer(hWnd, kShieldRefreshTimerId);
        StopGlowFades(hWnd);
        DesktopGroups::OnUninitOnDesktopThread(hWnd, true);
        ClearShieldedShortcutIconCache();
        ClearShortcutFileCaches();
        return 0;
    }

    if (uMsg == WM_NCDESTROY) {
        KillTimer(hWnd, kShieldRefreshTimerId);
        StopGlowFades(hWnd);
        DesktopGroups::OnUninitOnDesktopThread(hWnd, false);

        HWND expected = hWnd;
        g_desktopListView.compare_exchange_strong(expected, nullptr);
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Text drawing hooks
// ---------------------------------------------------------------------------

// Whether drawn text is (a possibly ellipsized form of) a dragged label.
static bool MatchesDraggedLabel(LPCWSTR text, int cch) {
    if (!text || g_draggedItemLabels.empty()) {
        return false;
    }

    std::wstring drawn(text, cch < 0 ? wcslen(text) : static_cast<size_t>(cch));
    if (drawn.empty()) {
        return false;
    }

    // Long labels may be drawn shortened, ending with "..." or "\u2026".
    std::wstring prefix;
    if (drawn.size() > 3 && drawn.compare(drawn.size() - 3, 3, L"...") == 0) {
        prefix = drawn.substr(0, drawn.size() - 3);
    } else if (drawn.back() == L'\u2026') {
        prefix = drawn.substr(0, drawn.size() - 1);
    }

    for (const std::wstring& label : g_draggedItemLabels) {
        if (label == drawn ||
            (!prefix.empty() && label.compare(0, prefix.size(), prefix) == 0)) {
            return true;
        }
    }

    return false;
}

// The label of an item being dragged from the desktop, at its original spot.
static bool IsDraggedOriginalLabel(const RECT* rect, LPCWSTR text, int cch) {
    if (!ShouldHideDraggedOriginals()) {
        return false;
    }

    if (MatchesDraggedLabel(text, cch)) {
        return true;
    }

    return rect &&
           IsSelectedDesktopItemAt(g_drawingDesktopHwnd,
                                   (rect->left + rect->right) / 2,
                                   (rect->top + rect->bottom) / 2);
}

using DrawTextW_t = decltype(&DrawTextW);
DrawTextW_t DrawTextW_Original = nullptr;

static int CallRawDrawTextW(HDC hdc,
                            LPCWSTR text,
                            int cchText,
                            LPRECT rect,
                            UINT format) {
    if (DrawTextW_Original) {
        return DrawTextW_Original(hdc, text, cchText, rect, format);
    }
    return DrawTextW(hdc, text, cchText, rect, format);
}

int WINAPI DrawTextW_Hook(
    HDC hdc,
    LPCWSTR text,
    int cchText,
    LPRECT rect,
    UINT format) {

    if (g_isDrawingDesktop && text) {
        std::wstring hoveredName;
        if (!(format & DT_CALCRECT) && rect &&
            GetHoveredDesktopLabel(text, cchText, hoveredName)) {
            // Draw a compact, modern label directly in the existing desktop
            // label area. No popup window is created, so the wallpaper and
            // desktop composition remain untouched.
            const int savedDc = SaveDC(hdc);
            const int dpi = GetDeviceCaps(hdc, LOGPIXELSY);
            const int padX = MulDiv(12, dpi, 96);
            const int padY = MulDiv(7, dpi, 96);
            const int fontHeight = -MulDiv(10, dpi, 72);
            HFONT font = CreateFontW(fontHeight, 0, 0, 0, FW_MEDIUM,
                                     FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                     CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS,
                                     L"Segoe UI");
            HGDIOBJ oldFont = font ? SelectObject(hdc, font) : nullptr;

            SIZE extent = {};
            GetTextExtentPoint32W(hdc, hoveredName.c_str(),
                                  static_cast<int>(hoveredName.size()), &extent);
            const int boxWidth = extent.cx + padX * 2;
            const int boxHeight = extent.cy + padY * 2;
            const int centerX = (rect->left + rect->right) / 2;
            // Nudge the label slightly downward to leave a little more
            // breathing room between the icon and its hover box.
            const int verticalGap = MulDiv(6, dpi, 96);
            const int centerY = (rect->top + rect->bottom) / 2 + verticalGap;
            RECT box = { centerX - boxWidth / 2, centerY - boxHeight / 2,
                         centerX + boxWidth / 2, centerY + boxHeight / 2 };

            HBRUSH background = CreateSolidBrush(RGB(31, 34, 42));
            HPEN border = CreatePen(PS_SOLID, 1, RGB(82, 88, 101));
            HGDIOBJ oldBrush = SelectObject(hdc, background);
            HGDIOBJ oldPen = SelectObject(hdc, border);
            const int radius = MulDiv(9, dpi, 96);
            RoundRect(hdc, box.left, box.top, box.right, box.bottom,
                      radius, radius);
            SelectObject(hdc, oldBrush);
            SelectObject(hdc, oldPen);
            DeleteObject(background);
            DeleteObject(border);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(245, 247, 250));
            RECT textRect = box;
            InflateRect(&textRect, -padX / 2, 0);
            DrawTextW_Original(hdc, hoveredName.c_str(), -1, &textRect,
                               DT_SINGLELINE | DT_CENTER | DT_VCENTER |
                               DT_NOPREFIX);

            if (savedDc) RestoreDC(hdc, savedDc);
            else if (oldFont) SelectObject(hdc, oldFont);
            if (font) DeleteObject(font);
            return 1;
        }
        if (ShouldHideLabel(text, cchText) ||
            (!(format & DT_CALCRECT) && IsDraggedOriginalLabel(rect, text, cchText)))
            return DrawTextW_Original(hdc, L"", 0, rect, format);
    }
    return DrawTextW_Original(hdc, text, cchText, rect, format);
}

using DrawThemeTextEx_t = HRESULT(WINAPI*)(
    HTHEME,
    HDC,
    int,
    int,
    LPCWSTR,
    int,
    DWORD,
    LPRECT,
    const void*);

DrawThemeTextEx_t DrawThemeTextEx_Original = nullptr;

HRESULT WINAPI DrawThemeTextEx_Hook(
    HTHEME theme,
    HDC hdc,
    int partId,
    int stateId,
    LPCWSTR text,
    int cchText,
    DWORD flags,
    LPRECT rect,
    const void* options) {

    if (g_isDrawingDesktop &&
        text &&
        (ShouldHideLabel(text, cchText) ||
         (!(flags & DT_CALCRECT) &&
          IsDraggedOriginalLabel(rect, text, cchText)))) {
        return DrawThemeTextEx_Original(
            theme,
            hdc,
            partId,
            stateId,
            L"",
            0,
            flags,
            rect,
            options);
    }

    return DrawThemeTextEx_Original(
        theme,
        hdc,
        partId,
        stateId,
        text,
        cchText,
        flags,
        rect,
        options);
}

// ---------------------------------------------------------------------------
// Hover/selection box removal
//
// The white box behind hovered/selected desktop icons is the ListView theme's
// LVP_LISTITEM part. Skip it while the desktop is painting; File Explorer
// windows are never affected.
// ---------------------------------------------------------------------------

static bool ShouldSkipThemeBackground(int partId, int stateId) {
    if (!g_isDrawingDesktop || !g_settings.icon_glow ||
        partId != LVP_LISTITEM) {
        return false;
    }

    return stateId == LISS_HOT || stateId == LISS_SELECTED ||
           stateId == LISS_SELECTEDNOTFOCUS || stateId == LISS_HOTSELECTED;
}

using DrawThemeBackground_t =
    HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, LPCRECT);
DrawThemeBackground_t DrawThemeBackground_Original = nullptr;

HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme,
                                        HDC hdc,
                                        int partId,
                                        int stateId,
                                        LPCRECT rect,
                                        LPCRECT clipRect) {
    if (ShouldSkipThemeBackground(partId, stateId)) {
        return S_OK;
    }

    return DrawThemeBackground_Original(
        theme, hdc, partId, stateId, rect, clipRect);
}

using DrawThemeBackgroundEx_t =
    HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, const void*);
DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original = nullptr;

HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME theme,
                                          HDC hdc,
                                          int partId,
                                          int stateId,
                                          LPCRECT rect,
                                          const void* options) {
    if (ShouldSkipThemeBackground(partId, stateId)) {
        return S_OK;
    }

    return DrawThemeBackgroundEx_Original(
        theme, hdc, partId, stateId, rect, options);
}

// The dotted keyboard-focus rectangle (shown after pressing a key) used to sit
// under the selection box. With the box removed it stands out on its own, so
// it's hidden on the desktop too while the glow is on.
using DrawFocusRect_t = decltype(&DrawFocusRect);
DrawFocusRect_t DrawFocusRect_Original = nullptr;

BOOL WINAPI DrawFocusRect_Hook(HDC hdc, const RECT* rect) {
    if (g_isDrawingDesktop && g_settings.icon_glow) {
        return TRUE;
    }

    return DrawFocusRect_Original(hdc, rect);
}

// ---------------------------------------------------------------------------
// Solid drag
//
// While icons are dragged, the shell shows them in a layered "SysDragImage"
// window drawn semi-transparent. For drags that start on the desktop, force
// that window fully opaque, and hide the originals while the drag runs.
// ---------------------------------------------------------------------------

static bool IsDesktopDragImageTime() {
    if (g_desktopDragActive) {
        return true;
    }

    DWORD pending = g_desktopDragPendingTick;
    return pending && GetTickCount() - pending < kDragPendingWindowMs;
}

static bool IsDragImageWindow(HWND hWnd) {
    WCHAR className[32] = {};
    return hWnd && GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
           wcscmp(className, L"SysDragImage") == 0;
}

static bool ShouldMakeDragWindowSolid(HWND hWnd) {
    return g_settings.solid_drag && IsDesktopDragImageTime() &&
           IsDragImageWindow(hWnd);
}

// Called after an API that may have shown the drag image window. Once it's
// visible during a desktop drag, hide the originals in the same moment.
static void OnDragImageWindowMaybeShown(HWND hWnd) {
    if (!g_settings.solid_drag || !g_desktopDragActive ||
        g_hideDraggedOriginals || !IsDragImageWindow(hWnd) ||
        !IsWindowVisible(hWnd)) {
        return;
    }

    HWND listView = g_desktopListView;
    if (!listView) {
        return;
    }

    if (GetWindowThreadProcessId(listView, nullptr) == GetCurrentThreadId()) {
        BeginHidingDraggedOriginals(listView);
    } else {
        PostMessageW(listView, g_hideDraggedMessage, 0, 0);
    }
}

volatile LONG g_solidDragLogCount = 0;

static void LogSolidDrag(const WCHAR* api, BYTE originalAlpha) {
    if (InterlockedIncrement(&g_solidDragLogCount) <= 10) {
        Wh_Log(L"Solid drag: %s on SysDragImage, alpha %u -> 255",
               api,
               originalAlpha);
    }
}

using UpdateLayeredWindow_t = decltype(&UpdateLayeredWindow);
UpdateLayeredWindow_t UpdateLayeredWindow_Original = nullptr;

BOOL WINAPI UpdateLayeredWindow_Hook(HWND hWnd,
                                     HDC hdcDst,
                                     POINT* pptDst,
                                     SIZE* psize,
                                     HDC hdcSrc,
                                     POINT* pptSrc,
                                     COLORREF crKey,
                                     BLENDFUNCTION* pblend,
                                     DWORD dwFlags) {
    BOOL result;

    if (pblend && (dwFlags & ULW_ALPHA) && ShouldMakeDragWindowSolid(hWnd)) {
        BLENDFUNCTION blend = *pblend;
        LogSolidDrag(L"UpdateLayeredWindow", blend.SourceConstantAlpha);
        blend.SourceConstantAlpha = 255;
        result = UpdateLayeredWindow_Original(hWnd, hdcDst, pptDst, psize,
                                              hdcSrc, pptSrc, crKey, &blend,
                                              dwFlags);
    } else {
        result = UpdateLayeredWindow_Original(hWnd, hdcDst, pptDst, psize,
                                              hdcSrc, pptSrc, crKey, pblend,
                                              dwFlags);
    }

    OnDragImageWindowMaybeShown(hWnd);
    return result;
}

using UpdateLayeredWindowIndirect_t = decltype(&UpdateLayeredWindowIndirect);
UpdateLayeredWindowIndirect_t UpdateLayeredWindowIndirect_Original = nullptr;

BOOL WINAPI UpdateLayeredWindowIndirect_Hook(
    HWND hWnd,
    const UPDATELAYEREDWINDOWINFO* info) {
    if (info && info->pblend && (info->dwFlags & ULW_ALPHA) &&
        ShouldMakeDragWindowSolid(hWnd)) {
        UPDATELAYEREDWINDOWINFO copy = *info;
        BLENDFUNCTION blend = *info->pblend;
        LogSolidDrag(L"UpdateLayeredWindowIndirect",
                     blend.SourceConstantAlpha);
        blend.SourceConstantAlpha = 255;
        copy.pblend = &blend;
        BOOL result = UpdateLayeredWindowIndirect_Original(hWnd, &copy);
        OnDragImageWindowMaybeShown(hWnd);
        return result;
    }

    BOOL result = UpdateLayeredWindowIndirect_Original(hWnd, info);
    OnDragImageWindowMaybeShown(hWnd);
    return result;
}

using SetLayeredWindowAttributes_t = decltype(&SetLayeredWindowAttributes);
SetLayeredWindowAttributes_t SetLayeredWindowAttributes_Original = nullptr;

BOOL WINAPI SetLayeredWindowAttributes_Hook(HWND hWnd,
                                            COLORREF crKey,
                                            BYTE bAlpha,
                                            DWORD dwFlags) {
    if ((dwFlags & LWA_ALPHA) && ShouldMakeDragWindowSolid(hWnd)) {
        LogSolidDrag(L"SetLayeredWindowAttributes", bAlpha);
        bAlpha = 255;
    }

    return SetLayeredWindowAttributes_Original(hWnd, crKey, bAlpha, dwFlags);
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original = nullptr;

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int cmdShow) {
    if (cmdShow != SW_HIDE &&
        DesktopGroups::DesktopTaskbarAutoHider::ShouldSuppressNativeShow(
            hWnd)) {
        return ShowWindow_Original(hWnd, SW_HIDE);
    }
    BOOL result = ShowWindow_Original(hWnd, cmdShow);
    if (g_settings.solid_drag) {
        OnDragImageWindowMaybeShown(hWnd);
    }
    return result;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original = nullptr;

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND insertAfter,
                              int x,
                              int y,
                              int cx,
                              int cy,
                              UINT flags) {
    if (DesktopGroups::DesktopTaskbarAutoHider::ShouldSuppressNativeShow(
            hWnd)) {
        flags = (flags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW | SWP_NOMOVE;
    }
    BOOL result =
        SetWindowPos_Original(hWnd, insertAfter, x, y, cx, cy, flags);

    if (g_settings.solid_drag && (flags & SWP_SHOWWINDOW)) {
        OnDragImageWindowMaybeShown(hWnd);
    }

    return result;
}

using DoDragDrop_t = decltype(&DoDragDrop);
DoDragDrop_t DoDragDrop_Original = nullptr;

HRESULT WINAPI DoDragDrop_Hook(IDataObject* dataObject,
                               IDropSource* dropSource,
                               DWORD okEffects,
                               DWORD* effect) {
    HWND desktop = g_desktopListView;
    bool onDesktopThread =
        desktop &&
        GetWindowThreadProcessId(desktop, nullptr) == GetCurrentThreadId();
    bool solidFromDesktop =
        g_settings.solid_drag && onDesktopThread && !g_desktopDragActive;
    bool groupTrackFromDesktop =
        g_settings.enable_groups && onDesktopThread && !g_desktopDragActive;

    if (!solidFromDesktop && !groupTrackFromDesktop) {
        return DoDragDrop_Original(dataObject, dropSource, okEffects, effect);
    }

    if (groupTrackFromDesktop) {
        DesktopGroups::EnsureInitialized(desktop);
        DesktopGroups::EnsureDesktopDropTargetHooks(desktop, true);
        DesktopGroups::g_dragHandler.OnDesktopDragStart(
            desktop, DesktopGroups::g_manager);
    }

    if (solidFromDesktop) {
        Wh_Log(L"Solid drag: desktop drag started");

        g_desktopDragActive = true;

        // The drag image window may already be visible; otherwise the originals
        // are hidden when it shows up (see OnDragImageWindowMaybeShown).
        HWND dragImage = nullptr;
        while ((dragImage = FindWindowExW(nullptr, dragImage, L"SysDragImage",
                                          nullptr))) {
            DWORD pid = 0;
            if (GetWindowThreadProcessId(dragImage, &pid) &&
                pid == GetCurrentProcessId() && IsWindowVisible(dragImage)) {
                BeginHidingDraggedOriginals(desktop);
                break;
            }
        }
    }

    HRESULT hr = DoDragDrop_Original(dataObject, dropSource, okEffects, effect);

    if (solidFromDesktop) {
        g_desktopDragActive = false;
        g_desktopDragPendingTick = 0;

        // Bring the originals back (or draw them at their new spots) right away.
        EndHidingDraggedOriginals(desktop);
    }

    if (groupTrackFromDesktop) {
        DesktopGroups::g_dragHandler.OnDesktopDragEnd(
            desktop, DesktopGroups::g_manager);
    }

    return hr;
}

// ---------------------------------------------------------------------------
// Attaching to the desktop windows
// ---------------------------------------------------------------------------

// Subclasses the desktop ListView and its SHELLDLL_DefView parent, and
// remembers both so they can be detached on unload.
static void AttachToDesktopListView(HWND listView) {
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            listView,
            DesktopListSubclass,
            0)) {
        g_desktopListView = listView;
    }

    HWND defView = GetParent(listView);
    WCHAR className[32] = {};
    if (defView &&
        GetClassNameW(defView, className, ARRAYSIZE(className)) &&
        wcscmp(className, L"SHELLDLL_DefView") == 0 &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(
            defView,
            DesktopDefViewSubclass,
            reinterpret_cast<DWORD_PTR>(listView))) {
        g_desktopDefView = defView;
    }
}

// ---------------------------------------------------------------------------
// Catch desktop ListView recreation
// ---------------------------------------------------------------------------

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;

HWND WINAPI CreateWindowExW_Hook(
    DWORD exStyle,
    LPCWSTR className,
    LPCWSTR windowName,
    DWORD style,
    int x,
    int y,
    int width,
    int height,
    HWND parent,
    HMENU menu,
    HINSTANCE instance,
    PVOID param) {

    HWND hWnd = CreateWindowExW_Original(
        exStyle,
        className,
        windowName,
        style,
        x,
        y,
        width,
        height,
        parent,
        menu,
        instance,
        param);

    if (hWnd && IsDesktopFolderView(hWnd)) {
        ClearShieldedShortcutIconCache();
        DesktopGroups::OnDesktopRecreated(hWnd);
        AttachToDesktopListView(hWnd);
    }

    return hWnd;
}

// ---------------------------------------------------------------------------
// Settings / lifecycle
// ---------------------------------------------------------------------------

static void LoadSettings() {
    g_settings.hide_text =
        Wh_GetIntSetting(L"hide_text") != 0;

    g_settings.hide_all_text =
        Wh_GetIntSetting(L"hide_all_text") != 0;

    g_settings.hide_arrows =
        Wh_GetIntSetting(L"hide_arrows") != 0;

    g_settings.hide_shields =
        Wh_GetIntSetting(L"hide_admin_shields") != 0;

    g_settings.icon_glow =
        Wh_GetIntSetting(L"icon_glow") != 0;

    g_settings.solid_drag =
        Wh_GetIntSetting(L"solid_drag") != 0;

    g_settings.enable_groups =
        Wh_GetIntSetting(L"enable_groups") != 0;

    g_settings.free_icon_placement =
        Wh_GetIntSetting(L"free_icon_placement") != 0;

    g_settings.show_plus_button =
        Wh_GetIntSetting(L"show_plus_button") != 0;

    g_settings.show_clock =
        Wh_GetIntSetting(L"show_clock") != 0;

    {
        auto corner =
            WindhawkUtils::StringSetting::make(L"plus_button_corner");
        if (wcscmp(corner.get(), L"top_left") == 0) {
            g_settings.plus_button_corner = 0;
        } else if (wcscmp(corner.get(), L"bottom_left") == 0) {
            g_settings.plus_button_corner = 2;
        } else if (wcscmp(corner.get(), L"bottom_right") == 0) {
            g_settings.plus_button_corner = 3;
        } else {
            g_settings.plus_button_corner = 1;
        }
    }

    {
        auto hex = WindhawkUtils::StringSetting::make(L"group_bg_color");
        COLORREF color = RGB(30, 34, 42);
        DesktopGroups::ParseHexColorString(hex.get(), &color);
        g_settings.group_bg_color = color;
    }

    g_settings.group_opacity =
        std::clamp(Wh_GetIntSetting(L"group_opacity"), 10, 255);

    g_settings.group_corner_radius =
        std::clamp(Wh_GetIntSetting(L"group_corner_radius"),
                   DesktopGroups::kMinCornerRadius,
                   DesktopGroups::kMaxCornerRadius);

    {
        auto tbMode =
            WindhawkUtils::StringSetting::make(L"desktop_taskbar_mode");
        if (wcscmp(tbMode.get(), L"from_menu") == 0) {
            g_settings.desktop_taskbar_mode = 0;
        } else if (wcscmp(tbMode.get(), L"normal") == 0) {
            g_settings.desktop_taskbar_mode = 2;
        } else {
            g_settings.desktop_taskbar_mode = 1;  // clear_mac_dock default
        }
    }
}

BOOL Wh_ModInit() {
    InterlockedExchange(&g_isUnloading, 0);
    LoadSettings();

    g_uninitMessage =
        RegisterWindowMessageW(L"DesktopShortcutCleaner_Uninit");
    g_dragImageMessage = RegisterWindowMessageW(L"ShellGetDragImage");
    g_hideDraggedMessage =
        RegisterWindowMessageW(L"DesktopShortcutCleaner_HideDragged");

    WindhawkUtils::SetFunctionHook(
        CreateWindowExW,
        CreateWindowExW_Hook,
        &CreateWindowExW_Original);

    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        if (auto proc = reinterpret_cast<DrawTextW_t>(
                GetProcAddress(user32, "DrawTextW"))) {
            WindhawkUtils::SetFunctionHook(
                proc,
                DrawTextW_Hook,
                &DrawTextW_Original);
        }
    }

    // When Explorer starts, the mod may load before uxtheme.dll does.
    HMODULE uxThemeModule = GetModuleHandleW(L"uxtheme.dll");
    if (!uxThemeModule) {
        uxThemeModule = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32);
    }

    if (HMODULE uxTheme = uxThemeModule) {
        if (auto proc = reinterpret_cast<DrawThemeTextEx_t>(
                GetProcAddress(uxTheme, "DrawThemeTextEx"))) {
            WindhawkUtils::SetFunctionHook(
                proc,
                DrawThemeTextEx_Hook,
                &DrawThemeTextEx_Original);
        }
    }

    if (g_settings.icon_glow) {
        if (HMODULE uxTheme = uxThemeModule) {
            if (auto proc = reinterpret_cast<DrawThemeBackground_t>(
                    GetProcAddress(uxTheme, "DrawThemeBackground"))) {
                WindhawkUtils::SetFunctionHook(
                    proc,
                    DrawThemeBackground_Hook,
                    &DrawThemeBackground_Original);
            }

            if (auto proc = reinterpret_cast<DrawThemeBackgroundEx_t>(
                    GetProcAddress(uxTheme, "DrawThemeBackgroundEx"))) {
                WindhawkUtils::SetFunctionHook(
                    proc,
                    DrawThemeBackgroundEx_Hook,
                    &DrawThemeBackgroundEx_Original);
            }
        }

        WindhawkUtils::SetFunctionHook(
            DrawFocusRect,
            DrawFocusRect_Hook,
            &DrawFocusRect_Original);
    }

    if (g_settings.solid_drag) {
        WindhawkUtils::SetFunctionHook(
            UpdateLayeredWindow,
            UpdateLayeredWindow_Hook,
            &UpdateLayeredWindow_Original);

        WindhawkUtils::SetFunctionHook(
            UpdateLayeredWindowIndirect,
            UpdateLayeredWindowIndirect_Hook,
            &UpdateLayeredWindowIndirect_Original);

        WindhawkUtils::SetFunctionHook(
            SetLayeredWindowAttributes,
            SetLayeredWindowAttributes_Hook,
            &SetLayeredWindowAttributes_Original);
    }

    if (g_settings.solid_drag || g_settings.enable_groups) {
        WindhawkUtils::SetFunctionHook(
            ShowWindow,
            ShowWindow_Hook,
            &ShowWindow_Original);

        WindhawkUtils::SetFunctionHook(
            SetWindowPos,
            SetWindowPos_Hook,
            &SetWindowPos_Original);
    }

    if (g_settings.solid_drag || g_settings.enable_groups) {
        if (HMODULE ole32 = LoadLibraryW(L"ole32.dll")) {
            if (auto proc = reinterpret_cast<DoDragDrop_t>(
                    GetProcAddress(ole32, "DoDragDrop"))) {
                WindhawkUtils::SetFunctionHook(
                    proc,
                    DoDragDrop_Hook,
                    &DoDragDrop_Original);
            }
            if (g_settings.enable_groups) {
                if (auto proc =
                        reinterpret_cast<DesktopGroups::RegisterDragDrop_t>(
                            GetProcAddress(ole32, "RegisterDragDrop"))) {
                    WindhawkUtils::SetFunctionHook(
                        proc,
                        DesktopGroups::RegisterDragDrop_Hook,
                        &DesktopGroups::RegisterDragDrop_Original);
                }
            }
        }
    }

    // If the desktop already exists (the mod was enabled while Explorer was
    // running), finish the setup now. Otherwise Explorer is just starting:
    // EnsureDesktopDrawHooks does it on the desktop's first paint.
    if (HWND desktop = GetDesktopFolderView()) {
        if (g_settings.hide_arrows || g_settings.hide_shields) {
            ResolveLinkOverlayMask();
        }

        if (NeedsImageListDrawHook()) {
            if (IImageList_Draw_t drawTarget = GetImageListDrawFunction(
                    ListView_GetImageList(desktop, LVSIL_NORMAL))) {
                RegisterImageListDrawHook(drawTarget);
            }
        }

        if (g_settings.enable_groups) {
            DesktopGroups::EnsureDesktopDropTargetHooks(desktop, false);
        }
    } else {
        Wh_Log(L"Desktop not created yet; icon drawing will be hooked on its "
               L"first paint");
    }

    return TRUE;
}

void Wh_ModBeforeUninit() {
    // Wh_ApplyHookOperations can't be called after this returns.
    g_lateHooksClosed = true;
}

void Wh_ModAfterInit() {
    HWND desktop = GetDesktopFolderView();
    if (!desktop) {
        Wh_Log(L"Desktop ListView not found yet");
        return;
    }

    AttachToDesktopListView(desktop);
    Wh_Log(L"Desktop Shortcut Cleaner v1.5.1 attached (enable_groups=%d tbMode=%d)",
           g_settings.enable_groups ? 1 : 0, g_settings.desktop_taskbar_mode);

    // The repaint builds the shield map on the desktop thread.
    InvalidateRect(desktop, nullptr, TRUE);
    UpdateWindow(desktop);
}

void Wh_ModUninit() {
    InterlockedExchange(&g_isUnloading, 1);

    if (HWND defView = g_desktopDefView.exchange(nullptr)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            defView,
            DesktopDefViewSubclass);
    }

    HWND desktop = g_desktopListView.exchange(nullptr);
    if (!desktop) {
        return;
    }

    // Kill the retry timer and free the caches on the desktop thread, then
    // remove the subclass from the exact window that was subclassed.
    SendMessageW(desktop, g_uninitMessage, 0, 0);

    WindhawkUtils::RemoveWindowSubclassFromAnyThread(
        desktop,
        DesktopListSubclass);

    InvalidateRect(desktop, nullptr, TRUE);
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}
