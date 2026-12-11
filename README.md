<div align="center">
  <p>
    <h1>
      <img src="data/img/app/org.snaprack.SnapRack.svg" alt="SnapRack" width="128" />
      <br />
      SnapRack
    </h1>
    <h4>Screenshot, clipboard history and a clothesline rack for your captures — one shell, three independent modules.</h4>
  </p>
  <p>
    SnapRack is a hard fork of <a href="https://github.com/flameshot-org/flameshot">flameshot</a> (GPL-3.0),
    extended with a top-edge rack for screenshots, clipboard history and modular feature toggles,
    unified across Linux, macOS and Windows.
  </p>
</div>

## About this fork

This is an **independent fork** of [flameshot](https://github.com/flameshot-org/flameshot) — not affiliated with the flameshot project. It keeps flameshot's full screenshot capture and editing experience and adds three things upstream does not have:

- **Rack** — a clothesline pinned to the top edge of your screen. Screenshots are hung on it automatically after capture; hover the top edge and it unfolds into a rope of cards. Click a card to copy it back to the clipboard, or drag it out as a PNG file.
- **Clipboard history** — an opt-in second rack tab that remembers what you copy (text and images), persisted across restarts like your screenshot cards.
- **Module toggles** — screenshot capture, rack and clipboard history are three independent modules. Turn any of them off in the settings and the rest keep working; on macOS and Windows the global hotkeys are released back to the system while the screenshot module is disabled.

On first launch, configuration and rack contents are migrated automatically from flameshot if present, so switching over loses nothing.

## Platform support

| Platform | Screenshot capture | Rack | Clipboard history | Package |
|---|---|---|---|---|
| Linux (X11) | ✅ | ✅ | ✅ | `.deb` |
| macOS (14+, Intel & Apple Silicon*) | ✅ | ✅ | ✅ | `.dmg` |
| Windows 10/11 | ✅ | ✅ | ✅ | portable `.zip` |

\* builds are x86_64; Apple Silicon runs them through Rosetta 2.

Notes:

- The rack requires X11 on Linux (`xcb`). On Wayland-only sessions the capture module still works but the rack stays disabled.
- On Linux the global hotkeys are owned by your desktop environment — bind `snaprack gui` in your DE's shortcut settings. On macOS and Windows, SnapRack registers its own hotkeys system-wide.

## Installation

### Linux

```shell
sudo apt install ./snaprack-15.0.0-linux.deb
snaprack &
```

If you previously used flameshot, remove it first to avoid two tray apps: `sudo apt remove flameshot`.

### macOS

1. Open the DMG and drag **SnapRack.app** into **Applications**.
2. The app is ad-hoc signed and not notarized, so on first open macOS will warn that the developer cannot be verified — right-click the app and choose **Open**, or run `xattr -dr com.apple.quarantine /Applications/SnapRack.app` once.
3. The first capture triggers the system screen-recording permission prompt ("bypass the system private window picker") — click **Allow** once.

### Windows

Unzip `snaprack-15.0.0-win64.zip` anywhere and run `bin\snaprack.exe`. The app is portable: settings live in `snaprack.ini` next to the executable.

## Usage

Running `snaprack` without parameters launches the daemon in the background with a tray icon. Right-click the tray icon for configuration, the module toggles and quit.

Default hotkeys:

| Platform | Capture | Screenshot history |
|---|---|---|
| macOS | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> | <kbd>Alt</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> |
| Windows | <kbd>PrintScreen</kbd> (plus configurable <kbd>Win</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd>) | <kbd>Shift</kbd>+<kbd>PrintScreen</kbd> |
| Linux | bind `snaprack gui` in your desktop environment | — |

CLI examples:

```shell
snaprack gui                      # interactive capture
snaprack gui -p ~/captures        # custom save path
snaprack gui -d 2000              # 2 second delay
snaprack full -c -p ~/captures    # fullscreen straight to clipboard + file
snaprack screen -n 1 -c           # capture screen 1 to clipboard
snaprack config                   # open the settings window
```

On Windows the main binary produces no console output; use `snaprack-cli.exe` for scripted or verbose usage.

### The rack

- **Hover** the top edge of the screen near the rack position (default: top-right, configurable left/center/right) and the clothesline unfolds. The cursor must rest there for a beat (~400 ms) — merely passing through the top edge never triggers it. And because clicking menu bar icons, tray menus or window controls also happens along that edge, any mouse click suppresses unfolding until the cursor leaves the hot zone and returns — so working in the menu bar never pops the rack open.
- **Click** a card to copy its content back to the clipboard.
- **Drag** a card out of the rack to drop it as a PNG file into any target.
- The rack hides itself while you are capturing, so it never appears inside your screenshots.
- Cards persist across restarts.

### Configuration

Settings file locations (auto-migrated from flameshot on first run):

- Linux: `~/.config/snaprack/snaprack.ini`
- macOS: `~/.config/snaprack/snaprack.ini`
- Windows (non-portable): `%APPDATA%\snaprack\snaprack.ini`

Module keys: `screenshotEnabled`, `rackEnabled`, `rackClipboardHistory`, `rackDisplayMode` (`hover`/`always`), `rackPosition` (`left`/`center`/`right`).

All capture-editing shortcuts are the same as upstream flameshot; see the in-app About window for the full list.

## Building from source

```shell
cmake -G Ninja -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Linux dependencies (Debian/Ubuntu): `qt6-base-dev qt6-tools-dev libqt6svg6-dev qt6-l10n-tools` plus a C++20 compiler. Packaging targets:

- Linux: `ninja package` → `.deb`
- macOS: `ninja create_dmg` → signed-and-verified `.dmg`
- Windows: `ninja package` → portable `.zip`

## License

SnapRack is free software under the [GPL-3.0 license](LICENSE), inherited from upstream flameshot. The flameshot project and its contributors are gratefully acknowledged — this fork stands on their work.
