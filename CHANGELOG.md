# Changelog

All notable changes to **Desktop Shortcut Cleaner — Groups, Widgets & OS26 Liquid Glass Taskbar** are documented in this file.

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
