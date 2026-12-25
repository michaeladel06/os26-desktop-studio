# Desktop Shortcut Cleaner — Groups, Widgets & OS26 Liquid Glass Taskbar

A comprehensive **Windhawk** mod for **Windows 11 (`x86-64`)** running inside `explorer.exe` that transforms the desktop into a clean, modern, macOS-inspired workspace — without touching File Explorer windows.

Built on top of **Desktop Shortcut Cleaner** (MIT, by ELSEGuy / adapted from kivsak's *Hide Desktop Icon Text and Shortcut Arrows*), extended to **`v1.8.3`** with persistent icon groups, frosted desktop widgets, a full-screen 3D split-flap Pomodoro timer, custom installed fonts everywhere, and an **OS26 Liquid Glass** floating dock that seamlessly expands into a full-width edge-to-edge taskbar when apps are open.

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

### 1. Desktop Shortcut Cleaner (Preserved Core)
- **Hide shortcut labels only** (or optionally hide all desktop labels).
- **Hide shortcut arrows** on the desktop at draw time only (never modifies File Explorer).
- **Hide administrator shields** on shortcuts configured via compatibility settings.
- **Custom icon-shaped hover glow** with smooth fade-in/fade-out animations and zero icon scaling/pixelation.
- **Solid drag image** while dragging desktop icons (original spot stays hidden until drop).
- **File Explorer remains completely untouched.**

### 2. Desktop Icon Groups
- **Floating `+` button** on the desktop to create new rounded translucent groups (supports optional group names or completely nameless minimal containers).
- **Free pixel-exact icon placement** (disables `LVS_EX_SNAPTOGRID` while enabled and restores the original Windows grid setting on unload).
- **Real Explorer item membership**: drag real Windows desktop items into, between, or out of groups; files, folders, shortcuts, and shell context menus keep working normally.
- **Rigid group lock**: lock a group so container and member icons move together as one unit.
- **Auto-layout & live reflow**: icons snap into a centered uniform grid and reflow dynamically when resizing groups.
- **Multi-select & alignment**: Ctrl-select multiple groups to move together, align/distribute, match size, center on screen with **magnetic center snap guides**, or batch-delete (keeping all real desktop icons).
- **Independent customization**: background color, transparency, corner radius, lock state, and font family per group.

### 3. Desktop Widgets
All widgets support dragging, corner/edge resizing, background card toggle, color, opacity, corner radius, position locking, alignment presets, and **any font installed on Windows** (`ChooseFontW`):
- **Clock Widget**: `Digital Glass`, `Analog Dial`, or `Floating Minimal`, optical centering across custom fonts, 12h/24h toggle, seconds, date, independent colors, font weight, tight dynamic bounding box.
- **System Stats Widget (`CPU / RAM / C:`)**:
  - **Rings mode**: SDF anti-aliased dual-stop gradient arcs, frosted inner glass disc with top-lit rim, symmetric ambient glow, `Bahnschrift Bold` percentages.
  - **Bars mode**: gradient pill bars with colored metric dots and detailed capacity readouts.
- **Daily To-Do Widget**: optional header with `X LEFT` badge, inline add/edit/rename box, check/uncheck circles, delete button on hover, airy word spacing (preserves Arabic cursive shaping), subtle `1px` white task dividers.
- **Focus / Pomodoro Pill + Full-Screen 3D Split-Flap Timer**:
  - Compact Live-Activity desktop pill with glowing phase orb, countdown, cycle progress dots, play/pause button, and bottom progress bar.
  - Clicking the pill opens a **full-screen 3D flip-clock Pomodoro** with **Dark Mode** and **Light Mode**, `Focus` / `Short Break` / `Long Break` tabs, session dots, chime option, auto-advance, and custom installed fonts.

### 4. Installed Fonts Everywhere
- Right-click any **Clock**, **Stats**, **To-Do**, **Focus Pill / Fullscreen Pomodoro**, **Group**, or **OS26 Dock/Taskbar** → **`Font`** to pick a curated preset or **`Choose any installed font...`** (opens Windows' native `ChooseFontW` dialog, including Google Fonts / Arabic fonts installed locally).
- Right-click **`+`** → **`Change font everywhere...`** to apply one font across every widget, group, and taskbar in one click (or **`Reset all fonts to default`**).

### 5. OS26 Liquid Glass Taskbar & Floating MacDock (`v1.8.3`)
- **Pure Desktop → Floating MacDock**: two sleek OS26 Liquid Glass capsules (`Dock` + `Status & Control Pill`), real cached 2-pass blurred desktop backdrop, zero `DWMWCP_ROUND` square-corner glitches.
- **Inside Apps → Full-Width Edge-to-Edge Taskbar**: seamlessly expands across the full monitor width flush against the bottom edge (matching the native reserved work area with zero double-AppBar wallpaper gap), adds a crisp compact live **Clock & Date**, active app tile highlight, generous icon spacing, and auto-hides during true fullscreen games / `F11` videos.
- **3 Built-in Glass Themes**: `OS26 Light Liquid Glass` (default), `OS26 Smoked Crystal Glass`, `OS26 Dark Obsidian`.
- **Smart Toggle Behavior**: clicking any app icon, `Recycle Bin`, `Start`, `Search`, `Quick Settings`, or `Notifications` opens/activates it on first click and minimizes/closes it on the second click (with `WM_LBUTTONDOWN` foreground snapshotting to avoid Windows 11 light-dismiss races).
- **Live DWM Window Preview Popup**: hovering over running app icons opens a rounded Acrylic popup with live `DwmRegisterThumbnail` streams (up to 4 windows side-by-side), click-to-activate, and red **`×`** close buttons.
- **Authentic Right-Click Context Menus**:
  - `Start` → genuine Windows **`Win+X`** Quick Link menu.
  - Apps & `Recycle Bin` → open window switcher, native **`Window ▸`** (`GetSystemMenu`), `New window`, `Run as administrator`, `Open file location`, `Properties` (or `Empty Recycle Bin`), full live Explorer **`More options (Shell) ▸`** (`IContextMenu` / `IContextMenu2` / `IContextMenu3`), `Close window(s)`, and `Dock settings ▸`.
  - Context menus automatically open cleanly **above** the taskbar (`HWND_NOTOPMOST` + `TPM_BOTTOMALIGN` guard) and restore `HWND_TOPMOST` upon close.
- **Background Apps Tray Arrow (`^`)**: positioned right inside the status pill (`^ | AR/EN  Wi-Fi Vol Bat | Bell`). Opens a rounded 4-column grid populated from classic same-process Win32 tray toolbars and Windows 11 `NotifyIconSettings` cross-referenced with live running processes (`CreateToolhelp32Snapshot`), plus a one-click **`Native tray`** reveal button.
- **Strict Real-Window Filtering**: excludes `WS_EX_NOACTIVATE`, `WS_EX_TOOLWINDOW`, click-through overlays, owned helpers, cloaked UWP/background windows, tiny/off-screen windows, non-Explorer internal windows, helper wrapper processes, and dead `.lnk` targets. Optional `Show pinned apps` toggle shows strictly running apps only.
- **Status & Control Pill**: live `AR`/`EN` keyboard layout indicator (`Win+Space`), Wi-Fi / Volume / live Battery with charging & low-battery colors (`Win+A`), and Notifications bell (`Win+N`).

---

## Requirements

- **Windows 11** (`x86-64`) — Windows 10 works for core cleaner, groups, widgets, and classic tray toolbars.
- **[Windhawk](https://windhawk.net/)** installed with standard compiler toolchain (`clang++`).
- Turn off Explorer's **Auto arrange icons** (Desktop right-click → *View* → *Auto arrange icons*) so icons stay pinned inside groups.

---

## Installation

1. Open **Windhawk** and click **Create a new mod** (top-right / Mods tab).
2. Paste the entire contents of [`desktop-shortcut-cleaner-groups.wh.cpp`](desktop-shortcut-cleaner-groups.wh.cpp) into the editor.
3. Click **Compile Mod**, then **Enable Mod**.
4. Windhawk automatically compiles with:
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

---

## Controls & Shortcuts

- **`+` button**: left-click creates a new group; right-click opens global menu (toggle Clock, Stats, Focus, To-Do, Full-Screen Pomodoro, Desktop Taskbar options, Center/Organize all groups, **`Change font everywhere...`**, **`Reset all fonts to default`**).
- **Groups**: drag header/body to move with member icons; drag edges/corner to resize; `Ctrl`+click to multi-select; right-click for Rename/Remove name, Lock, Align & Center, Color, Transparency, Corner radius, **`Font`**, Auto-layout, Sort A–Z, Auto-fit, Delete.
- **Widgets**: drag to move; drag edges/corner to resize (`Ctrl`+Wheel also scales Clock); right-click to customize style, colors, transparency, lock, alignment, and **`Font`**.
- **Full-Screen Pomodoro**: `Space` Start/Pause · `R` Reset · `S` Skip phase · `L` Light/Dark mode · Right-Click Font picker · `Esc` Exit.
- **OS26 Dock / Full-Width Taskbar**:
  - Click any icon to open/restore or minimize/close (toggle).
  - Hover running icons for live DWM window previews (`×` closes window).
  - Click `^` for background tray overflow grid (`Native tray` reveals Windows' hidden tray for `3.5s`).
  - Right-click any icon for real Windows actions, `Window ▸`, `More options (Shell) ▸`, and `Dock settings ▸` (including `Full-width OS26 taskbar in apps`, `Show pinned apps`, `Reveal native taskbar`, and `Switch to native taskbar`).

---

## Persistence

All groups, member identities (NTFS file ID + volume serial + parsing name fallback to survive renames/refreshes), widget positions/styles/fonts, Pomodoro settings, To-Do items, and OS26 dock/taskbar preferences are saved automatically as JSON (`desktop_groups.json`) in the mod's Windhawk storage directory.

---

## Project Structure

```text
.
├── desktop-shortcut-cleaner-groups.wh.cpp   # Complete Windhawk mod source (v1.8.3)
├── README.md                                # Project documentation
├── CHANGELOG.md                             # Version history
├── LICENSE                                  # MIT License
├── .gitignore                               # Build/scratch/local artifact ignores
└── assets/                                  # Rendered preview screenshots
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

The current **`v1.8.3`** source has been compiled cleanly with Windhawk's `clang++` (`x86_64-w64-mingw32`, `-std=c++23 -O2 -Wall -Wextra -Wno-unused-parameter`) with **0 errors and 0 warnings**, and validated against **222 passing unit and off-screen rendering tests**. Live `explorer.exe` behavior (DWM thumbnail streaming, shell `IContextMenu` extensions, and multi-monitor transitions) should be verified directly after loading the mod in Windhawk.

---

## Credits & License

- **Base Mod**: [Desktop Shortcut Cleaner](https://github.com/ELSEGuy/desktop-shortcut-cleaner-Windhawk) by **ELSEGuy** (MIT License).
- **Adapted Portions**: Desktop detection and label hiding adapted from *Hide Desktop Icon Text and Shortcut Arrows* by **kivsak** (MIT License).
- Licensed under the **MIT License** — see [`LICENSE`](LICENSE).
