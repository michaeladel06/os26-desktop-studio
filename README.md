# OS26 Desktop Studio — Glass Dock, Groups, Widgets & Cleaner

An all-in-one **Windhawk** mod for **Windows 11 (`x86-64`)** running inside `explorer.exe` that transforms your desktop and taskbar into a smooth, modern, macOS/OS26-inspired Liquid Glass workspace — without touching File Explorer windows.

Built on top of **Desktop Shortcut Cleaner** (MIT, by ELSEGuy / adapted from kivsak's *Hide Desktop Icon Text and Shortcut Arrows*), keeping `@id desktop-shortcut-cleaner` for seamless upgrades and zero loss of saved layouts. Now at **`v1.9.0`**.

![OS26 Desktop Studio Preview](assets/preview.png)

---

## Preview

### OS26 Liquid Glass Floating Dock (Pure Desktop)
![OS26 Liquid Glass Dock Themes](assets/clear-macdock-themes.png)

### OS26 Liquid Glass Full-Width Taskbar (Inside Apps)
![OS26 Full-Width Taskbar Themes](assets/fullwidth-taskbar.png)

| Live Preview Cards (`DWM`) | Background Apps Tray (`^`) |
| :---: | :---: |
| ![Dock Live Preview Popup](assets/dock-hover-preview.png) | ![Background Tray Overflow Popup](assets/dock-tray-popup.png) |

### Desktop Icon Groups
![Desktop Icon Groups](assets/desktop-groups.png)

### Frosted Glass Widgets & Custom Installed Fonts
| Light Glass Widgets (Focus, To-Do, Stats) | Per-Widget Installed Fonts |
| :---: | :---: |
| ![Light Glass Widgets](assets/widgets-light.png) | ![Custom Installed Fonts Preview](assets/widgets-custom-fonts.png) |

### Full-Screen 3D Split-Flap Pomodoro Timer
| Dark Mode | Light Mode |
| :---: | :---: |
| ![Pomodoro Dark Mode](assets/pomodoro-dark.png) | ![Pomodoro Light Mode](assets/pomodoro-light.png) |

---

## Features

### 1. OS26 Liquid Glass Dock & Full-Width Taskbar
- **Pure Desktop → Floating MacDock**: two sleek OS26 Liquid Glass capsules (`Dock` + `Status & Control Pill`) with real cached 2-pass blurred desktop backdrop and zero `DWMWCP_ROUND` square-corner glitches.
- **Inside Apps → Full-Width Edge-to-Edge Taskbar**: seamlessly expands across the monitor width flush against the bottom edge (matching the native reserved work area with zero double-AppBar wallpaper gap), adds a crisp compact live **Clock & Date**, active app tile highlight, and auto-hides during fullscreen games / `F11` videos.
- **3 Built-in Glass Themes**: `OS26 Light Liquid Glass` (default), `OS26 Smoked Crystal Glass`, `OS26 Dark Obsidian`.
- **Smart Toggle Behavior**: clicking any app icon, `Recycle Bin`, `Start`, `Search`, `Quick Settings`, or `Notifications` opens/activates it on first click and minimizes/closes it on the second click (with `WM_LBUTTONDOWN` foreground snapshotting).
- **Live DWM Window Preview Popup**: hovering over running app icons opens a rounded Acrylic popup with live `DwmRegisterThumbnail` streams (up to 4 windows side-by-side), click-to-activate, and red **`×`** close buttons.
- **Authentic Right-Click Context Menus**: `Start` → genuine `Win+X` Quick Link menu; apps & `Recycle Bin` → open window switcher, native **`Window ▸`** (`GetSystemMenu`), `New window`, `Run as administrator`, `Open file location`, `Properties` (or `Empty Recycle Bin`), full live Explorer **`More options (Shell) ▸`** (`IContextMenu` / `IContextMenu2` / `IContextMenu3`), `Close window(s)`, and `Dock settings ▸`.
- **Background Apps Tray Arrow (`^`)**: modern 4-column popup combining classic same-process Win32 tray toolbars and Windows 11 `NotifyIconSettings` cross-referenced with live running processes, plus a one-click **`Native tray`** reveal button.
- **Strict Real-Window Filtering**: excludes `WS_EX_NOACTIVATE`, `WS_EX_TOOLWINDOW`, click-through overlays, owned helpers, cloaked UWP/background windows, tiny/off-screen windows, non-Explorer internal windows, helper wrappers, and dead `.lnk` targets.
- **Status & Control Pill**: live `AR`/`EN` keyboard layout indicator (`Win+Space`), Wi-Fi / Volume / live Battery with charging & low-battery colors (`Win+A`), and Notifications bell (`Win+N`).

### 2. Taskbar Mouse-Wheel Volume Control + Glass OSD (`New in v1.9.0`)
- **Works Everywhere**: scroll **up** (volume up) or **down** (volume down) over the **OS26 Floating Dock**, **Control & Language pill**, **Full-Width OS26 Taskbar**, or **native Windows taskbar** (`Shell_TrayWnd` / `Shell_SecondaryTrayWnd` across multi-monitor setups).
- **Core Audio / WASAPI (`IAudioEndpointVolume`)**:
  - Bypasses UIPI so it works even while elevated (Administrator) apps are focused and even when Windows' "Scroll inactive windows" option is turned off.
  - Supports precision touchpads & smooth wheels with fractional delta accumulation (resets cleanly on direction flip or pause).
  - Scrolling **up** while muted automatically unmutes and raises volume.
  - Resolves the current default playback endpoint on demand (no stale pointers after switching headphones/Bluetooth/HDMI).
- **Non-blocking `WH_MOUSE_LL` + `DockWndProc` Fallback**: checks `WindowFromPoint` so scrolling inside Start, Search, Quick Settings, `#32768` menus, DWM hover previews, tray popups, or fullscreen games passes through normally.
- **OS26 Liquid Glass Volume OSD (`DSC_VolumeOsd_v1`)**: compact click-through, non-activating pill matching the active glass theme and font, showing a crisp vector speaker icon (with red slash when muted), rounded progress bar, and percentage readout (`0%`–`100%`) with smooth fade-out. Automatically clears hover preview popups and positions below top-edge taskbars.

### 3. Smooth GPU-Composited DWM Drag & Performance (`New in v1.9.0`)
- **DWM Drag Proxy (`DSC_DragProxy_v1`)**: dragging any group (single or multi-selected, with its real member icons and visible labels) or widget (`Clock`, `Stats`, `Focus`, `To-Do`) renders it **once** into a premultiplied 32-bit ARGB layered popup via **Two-Pass Alpha Recovery** (black + white pass), hides the resting copy & member icons (`CDDS_ITEMPREPAINT → CDRF_SKIPDEFAULT`), and moves purely via **`SetWindowPos`** on the GPU — just like dragging a real Windows window.
- **Zero Mid-Drag Flicker or Explorer Stalls**: zero `ListView_SetItemPosition32` calls, zero `InvalidateRect` / `RedrawWindow` / `WM_PAINT` on `SysListView32`, and zero `LVN_ITEMCHANGED` storms during drag. On drop, final icon positions commit once underneath the proxy and repaint before the proxy hides for a zero-blink handoff.
- **Layered Snap Guides (`DSC_SnapGuide_v1`)**: screen-center and alignment guides render in a lightweight pool of 4 click-through layered strips without invalidating the desktop.
- **Rendering Optimizations**:
  - Reusable GDI `m_blitDc` in `GroupRenderer` (eliminates per-blit `CreateCompatibleDC` / `DeleteDC` churn).
  - Quantized 4-step hover surface cache (`kMaxSurfaceCache = 192`) to prevent mid-animation cache thrashing.
  - Throttled resize frame coalescing (`kDragFrameIntervalMs = 14ms` via `kDragPaintTimerId`).
  - Targeted invalidation for group selection/deselection, drag release, and `hide_text` hover label updates (eliminates unnecessary full-desktop repaints).

### 4. Global `Lock all UI` (`New in v1.9.0`)
- Right-click the floating **`+`** button → **`Lock all UI`** (persisted in JSON as `"uiLocked"`).
- When locked:
  - Prevents dragging, resizing, renaming, deleting, and creating any group or widget (also blocks `Delete`, `Ctrl+Wheel`, individual padlock unlocking, and hides all resize grips and resize cursors).
  - **Right-clicking any locked group (header/background) or any widget opens the `+` global menu directly**, so you can unlock or toggle widgets/taskbar/fonts from anywhere.
  - Real desktop files/shortcuts inside groups remain clickable and keep their native Explorer context menus, and interactive controls inside `To-Do` and `Focus` remain usable.

### 5. Reliable Cold-Boot Startup (`New in v1.9.0`)
- **Fixed `Shell_TrayWnd` startup deadlock**: per-HWND `s_suppressedBars` ensures `ShowWindow_Hook` and `SetWindowPos_Hook` never block Explorer's initial taskbar creation/show before a valid native rect (`IsValidTaskbarRect`) is saved, paired with fast `32ms` boot polling (`kTaskbarBootPollMs`).
- **Guaranteed desktop attach**: added `WorkerW` + process-ID validation to `IsDesktopFolderView`, an interruptible `DesktopAttachWatcherProc` retry thread (up to 60s on slow boots, cleanly joined on unload), and `g_desktopInitMessage` so draw hooks, volume scroll hook, and groups always initialize on the desktop thread.
- **Staged startup refresh (`kStartupRefreshTimerId`)**: 3 lightweight settle passes (`+1.5s`, `+4.5s`, `+9s`) re-verify hooks, grid snap clearing, drop targets, shields, group member reconciliation, pinned dock icons, and desktop glass blur.
- **Backdrop retry & wallpaper change support**: failed/all-black boot captures keep `m_backdropDirty = true` with a `1500ms` backoff instead of getting stuck, and `SPI_SETDESKWALLPAPER` automatically refreshes the glass backdrop.

### 6. Desktop Icon Groups & Frosted Widgets
- **Persistent Icon Groups**: floating `+` button, free pixel-exact placement (restores original grid snap on unload), NTFS file-ID + volume-serial identity (survives renames/refreshes), rigid group lock, auto-layout & live reflow, multi-select, align/distribute, magnetic snap guides, independent color/opacity/radius/font.
- **Clock Widget**: `Digital Glass`, `Analog Dial`, or `Floating Minimal`, optical centering, 12h/24h, seconds, date, independent colors & font weight.
- **System Stats Widget (`CPU / RAM / C:`)**: SDF anti-aliased dual-stop gradient **Rings** and **Bars** modes.
- **Daily To-Do Widget**: optional header with `X LEFT` badge, inline add/edit/rename, check/uncheck, hover delete, Arabic cursive shaping preserved, `1px` dividers.
- **Focus / Pomodoro Pill + Full-Screen 3D Split-Flap Timer**: Live-Activity pill + full-screen flip-clock Pomodoro with Dark/Light modes, session dots, chime, and auto-advance.
- **Installed Fonts Everywhere**: right-click any widget, group, or OS26 dock/taskbar → **`Font`** (`ChooseFontW` + curated presets), or `+` → **`Change font everywhere...`**.

### 7. Desktop Shortcut Cleaner (Preserved Core)
- Hide shortcut labels only (or all desktop labels), shortcut arrows, and compatibility-flagged admin shields on the **desktop only**.
- Custom icon-shaped hover glow with smooth fade animations and solid drag image.
- **File Explorer remains completely untouched.**

---

## Requirements

- **Windows 11** (`x86-64`) — Windows 10 works for core cleaner, groups, widgets, volume scroll, and classic tray toolbars.
- **[Windhawk](https://windhawk.net/)** installed with standard compiler toolchain (`clang++`).
- Turn off Explorer's **Auto arrange icons** (Desktop right-click → *View* → *Auto arrange icons*) so icons stay pinned inside groups.

---

## Installation

1. Open **Windhawk** and click **Create a new mod** (or edit your existing `desktop-shortcut-cleaner` mod to preserve saved layouts).
2. Paste the entire contents of [`desktop-shortcut-cleaner-groups.wh.cpp`](desktop-shortcut-cleaner-groups.wh.cpp) into the editor.
3. Click **Compile Mod**, then **Enable Mod**.
4. Windhawk compiles with:
   ```
   -lole32 -loleaut32 -lshlwapi -lcomctl32 -lcomdlg32 -lshell32 -ladvapi32 -luser32 -lgdi32 -luuid
   ```

> **Note:** Do not run the icon glow option simultaneously with *Desktop Icon Selection Style* (both hook desktop ListView painting). This mod does **not** call `InitializeXamlDiagnosticsEx`, so it does not conflict with *Windows 11 Taskbar Styler*.

---

## Windhawk Mod Settings

| Setting Key | Default | Description |
| --- | --- | --- |
| `hide_text` | `true` | Hide labels on desktop shortcuts only (folders/files remain visible). |
| `hide_all_text` | `false` | Hide labels for all desktop icons. |
| `hide_arrows` | `true` | Hide shortcut arrows on the desktop only. |
| `hide_admin_shields` | `true` | Hide UAC shield overlays for compatibility-flagged shortcuts on desktop. |
| `icon_glow` | `true` | Replace white hover/selection box with animated icon-shaped glow. |
| `solid_drag` | `true` | Render dragged desktop icons fully opaque. |
| `enable_groups` | `true` | Enable persistent translucent desktop icon groups and widgets. |
| `free_icon_placement` | `true` | Disable desktop grid snapping while enabled (restored on unload). |
| `show_plus_button` | `true` | Display the floating `+` button to create groups & access menus. |
| `show_clock` | `true` | Show the desktop clock widget. |
| `plus_button_corner` | `top_right` | Corner for the `+` button (`top_right`, `top_left`, `bottom_right`, `bottom_left`). |
| `group_bg_color` | `"1E222A"` | Default group hex background color (`RRGGBB`). |
| `group_opacity` | `145` | Default group opacity (`0`–`255`). |
| `group_corner_radius` | `14` | Default group corner radius at 96 DPI (`4`–`28`). |
| `desktop_taskbar_mode` | `clear_mac_dock` | `clear_mac_dock` (OS26 Liquid Glass), `from_menu`, or `normal`. |
| `taskbar_scroll_volume` | `true` | Scroll mouse wheel up/down over the dock or taskbar to adjust system volume. |
| `taskbar_scroll_volume_step` | `2` | Volume percentage change per scroll wheel notch (`1`–`20`). |

---

## Controls & Shortcuts

- **`+` button**: left-click creates a new group (disabled while UI is locked); right-click opens global menu (**`Lock all UI`**, toggle Clock/Stats/Focus/To-Do, Full-Screen Pomodoro, Desktop Taskbar options, Center/Organize all groups, **`Change font everywhere...`**, **`Reset all fonts to default`**).
- **Groups**: drag header/body smoothly via DWM proxy with member icons; drag edges/corner to resize; `Ctrl`+click to multi-select; right-click for Rename/Remove name, Lock, Align & Center, Color, Transparency, Corner radius, **`Font`**, Auto-layout, Sort A–Z, Auto-fit, Delete (or opens the `+` menu when `Lock all UI` is active).
- **Widgets**: drag smoothly via DWM proxy; drag edges/corner to resize (`Ctrl`+Wheel scales widgets when unlocked); right-click to customize style, colors, transparency, lock, alignment, and **`Font`** (or opens the `+` menu when `Lock all UI` is active).
- **Full-Screen Pomodoro**: `Space` Start/Pause · `R` Reset · `S` Skip phase · `L` Light/Dark mode · Right-Click Font picker · `Esc` Exit.
- **OS26 Dock / Full-Width Taskbar**:
  - Scroll mouse wheel **up / down** anywhere over the dock, status pill, full-width bar, or native Windows taskbar to adjust volume (shows OS26 glass volume OSD).
  - Click any icon to open/restore or minimize/close (toggle).
  - Hover running icons for live DWM window previews (`×` closes window).
  - Click `^` for background tray overflow grid (`Native tray` reveals Windows' hidden tray for `3.5s`).
  - Right-click any icon for real Windows actions, `Window ▸`, `More options (Shell) ▸`, and `Dock settings ▸`.

---

## Persistence

All groups, member identities (NTFS file ID + volume serial + parsing name fallback), global `uiLocked` state, widget positions/styles/fonts, Pomodoro settings, To-Do items, and OS26 dock/taskbar preferences are saved automatically as JSON (`desktop_groups.json`) in the mod's Windhawk storage directory.

---

## Project Structure

```text
.
├── desktop-shortcut-cleaner-groups.wh.cpp   # Complete Windhawk mod source (v1.9.0)
├── README.md                                # Project documentation
├── CHANGELOG.md                             # Version history
├── LICENSE                                  # MIT License
├── .gitignore                               # Build/scratch/local artifact ignores
└── assets/                                  # Rendered preview screenshots
    ├── preview.png
    ├── clear-macdock-themes.png
    ├── fullwidth-taskbar.png
    ├── dock-hover-preview.png
    ├── dock-tray-popup.png
    ├── desktop-groups.png
    ├── widgets-light.png
    ├── widgets-custom-fonts.png
    ├── pomodoro-dark.png
    └── pomodoro-light.png
```

---

## Verification Status

The **`v1.9.0`** source compiles and links cleanly with Windhawk's `clang++` (`x86_64-w64-mingw32`, `-std=c++23 -O2 -Wall -Wextra -Wno-unused-parameter`) with **0 errors and 0 warnings**, and passes:
- `test_volume_osd` — **30 checks** (scroll accumulation, multi-notch, direction flip, `0%`/`100%` & step clamping, mute/unmute, and off-screen OSD rendering across all 3 themes including `0%`, muted `38%`, `64%`, and `100%`).
- `test_startup` — **13 checks** (`IsValidTaskbarRect`, per-HWND suppression guards, `ResetSuppressedBars`, `IsDesktopFolderView`, volume regression).
- `test_ui_lock` — **17 checks** (`uiLocked` JSON round-trip, legacy JSON default, global `IsWidgetLocked` override).
- `test_drag_proxy` — **14 checks** (two-pass premultiplied alpha recovery, ignored proxy/guide/OSD classes, and `PaintAll` visibility toggling under `m_proxyActive`).

Live `explorer.exe` behavior (Core Audio endpoint switching, multi-monitor taskbar scrolling, cold-boot timing, and GPU drag feel) should be verified directly after loading the mod in Windhawk.

---

## Credits & License

- **Base Mod**: [Desktop Shortcut Cleaner](https://github.com/ELSEGuy/desktop-shortcut-cleaner-Windhawk) by **ELSEGuy** (MIT License).
- **Adapted Portions**: Desktop detection and label hiding adapted from *Hide Desktop Icon Text and Shortcut Arrows* by **kivsak** (MIT License).
- Licensed under the **MIT License** — see [`LICENSE`](LICENSE).
