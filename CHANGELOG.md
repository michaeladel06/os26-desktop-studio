# Changelog

All notable changes to **OS26 Desktop Studio — Glass Dock, Groups, Widgets & Cleaner** (formerly *Desktop Shortcut Cleaner — Groups, Widgets & OS26 Liquid Glass Taskbar*) are documented in this file.

## v1.9.0 — 2026-12-27
- **Renamed mod** to **OS26 Desktop Studio — Glass Dock, Groups & Widgets** (preserved `@id desktop-shortcut-cleaner` so existing Windhawk storage/layouts remain compatible).
- **Taskbar Mouse-Wheel Volume Control + Glass OSD**:
  - Scroll up/down over the OS26 Floating Dock, Control pill, Full-Width OS26 Taskbar, or native Windows taskbars (`Shell_TrayWnd` / `Shell_SecondaryTrayWnd`) to adjust master volume via Core Audio / WASAPI (`IAudioEndpointVolume`).
  - Supports precision wheel delta accumulation, unmute on scroll up, elevated foreground apps, and `WindowFromPoint` occlusion checks so menus/popups/fullscreen apps keep their scroll.
  - Added compact OS26 Liquid Glass volume OSD pill (`DSC_VolumeOsd_v1`) matching the active theme and font, plus `taskbar_scroll_volume` (`true`) and `taskbar_scroll_volume_step` (`2%`, range `1–20`) Windhawk settings.
- **Smooth GPU-Composited DWM Drag Proxy & Performance**:
  - Added `DSC_DragProxy_v1` with Two-Pass Alpha Recovery (black + white pass) to float dragged groups (including real member icons and visible labels) and widgets via pure `SetWindowPos` movement — zero `ListView_SetItemPosition32` churn, zero `SysListView32` flicker/stalls during drag, and zero-blink commit on drop.
  - Added `DSC_SnapGuide_v1` layered overlay bars for magnetic snap/center guides without invalidating the desktop.
  - Reused a single GDI `m_blitDc` in `GroupRenderer`, quantized hover surface states (`kMaxSurfaceCache = 192`), coalesced resize repaints (`14ms` timer), and replaced full-desktop invalidations on selection/drop/hover-label updates with targeted rects.
- **Global `Lock all UI` (`uiLocked`)**:
  - Added persisted **`Lock all UI`** toggle to the floating `+` menu; locks all group/widget drags, resizes, renames, deletes, creation, `Ctrl+Wheel`, and resize grips/cursors while keeping desktop icons and widget buttons usable.
  - Right-clicking any locked group (header/background) or widget opens the `+` menu directly for one-click unlock and global controls.
- **Reliable Cold-Boot Startup**:
  - Fixed the `Shell_TrayWnd` `s_suppressNativeShow` startup deadlock using per-HWND suppression (`s_suppressedBars`) gated on `IsValidTaskbarRect` capture and `32ms` boot polling (`kTaskbarBootPollMs`).
  - Added `WorkerW` + `PID` check to `IsDesktopFolderView`, interruptible `DesktopAttachWatcherProc` retry thread, `g_desktopInitMessage`, staged `kStartupRefreshTimerId` settle passes (`+1.5s`, `+4.5s`, `+9s`), backdrop black-frame retry backoff, and `SPI_SETDESKWALLPAPER` refresh.

## v1.8.3 — 2026-12-25
- Added smart open/close toggle behavior across the OS26 Dock and Full-Width Taskbar for apps, Recycle Bin, `Start`, `Search`, `Quick Settings`, and `Notifications` (`WM_LBUTTONDOWN` foreground snapshot to prevent Windows 11 light-dismiss races).
- Added unit tests for `ResolveAppClickAction` and `IsFlyoutExeActive` (`222 passed, 0 failed`).

## v1.8.2 — 2026-12-25
- Widened icon spacing in the full-width taskbar (`12/15/18 px` across Compact/Standard/Large modes).
- Enlarged and sharpened the full-width compact clock (`9.5pt Bold`) and date (`8.5pt SemiBold`) with stronger contrast.

## v1.8.1 — 2026-12-25
- Fixed the double-AppBar wallpaper gap above maximized windows by matching the hidden native taskbar's existing work-area reservation (`ABM_GETSTATE` / `monRc.bottom - workRc.bottom`) instead of registering a duplicate AppBar.
- Improved Light-mode active app tile contrast and added vertical spacing between compact clock time and date lines.

## v1.8.0 — 2026-12-25
- Added **Full-Width OS26 Liquid Glass Taskbar** mode when app windows are open (`fullWidthInApps`, default enabled), while keeping the floating OS26 MacDock on the pure desktop.
- Added compact live clock/date inside the full-width taskbar and automatic hiding for borderless fullscreen apps and `F11` videos.

## v1.7.2 — 2026-12-25
- Added the background tray overflow chevron (`^`) to the right status pill and a modern 4-column `Background apps` grid popup combining same-process Win32 tray toolbars and Windows 11 `NotifyIconSettings` cross-referenced with live processes.
- Added `Native tray` quick reveal button and `Show background tray arrow (^)` toggle.

## v1.7.1 — 2026-12-25
- Fixed taskbar icon right-click menus appearing behind the dock by tracking `m_menuOpen`, temporarily setting `HWND_NOTOPMOST` while `TrackPopupMenuEx` runs, and anchoring menus upward above the dock pill (`TPM_BOTTOMALIGN`).

## v1.7.0 — 2026-12-25
- Added strict real-window filtering (`IsRealTaskbarWindow`, `IsExcludedExe`, `IsShortcutTargetValid`) and `Show pinned apps` toggle to remove ghost/helper windows and dead shortcuts.
- Added **Live DWM Window Preview** popup (`DwmRegisterThumbnail`) on hover with multi-window cards, click-to-activate, and `×` close buttons.
- Added authentic right-click menus: `Win+X` on `Start`, open window switcher, `Window` (`GetSystemMenu`), `Run as administrator`, `Open file location`, `Properties`, `Empty Recycle Bin`, live Explorer `IContextMenu` (`More options (Shell)`), and `Close window(s)`.

## v1.6.0 — 2026-12-25
- Unified installed font picker (`ChooseFontW` + presets + default) across Clock, System Stats, To-Do, Focus pill & full-screen Pomodoro, Desktop Groups, and OS26 Dock/Taskbar, persisted per item in JSON.
- Added `Change font everywhere...` and `Reset all fonts to default` under the `+` button menu.

## v1.5.9 — 2026-12-25
- Upgraded `CPU / RAM / C:` Rings (inner glass disc, top-lit rim, dual-stop gradient arcs, fixed 12 o'clock angle wrap, symmetric ambient glow) and Bars (gradient capsules with colored dots).
- Improved word spacing (`DrawSpacedWordsW` preserving Arabic shaping), separated `FOCUS` from cycle progress dots, darkened light-card accents, and added crisp `1px` white dividers between To-Do tasks.

## v1.5.0 – v1.5.8
- Introduced OS26 Liquid Glass **Clear MacDock** replacing the native taskbar on pure desktop with single `UpdateLayeredWindow` + cached 2-pass blur, Control & Language pill (`AR/EN`, Wi-Fi, Volume, Battery, Notifications), shell flyout coexistence, tight Clock bounding box, and bold typography.

## Earlier Releases
- Core Desktop Shortcut Cleaner features (hide shortcut labels/arrows/admin shields, icon-shaped hover glow, solid drag image), persistent Desktop Icon Groups with free pixel placement, multi-select, magnetic center guides, Clock widget, System Stats widget, Daily To-Do widget, and full-screen 3D split-flap Pomodoro timer (Dark & Light mode).
