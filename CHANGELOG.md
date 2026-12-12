# Changelog

All notable changes to SnapRack are documented here. The project is a hard
fork of flameshot; versioning continues from the upstream-inherited 15.0.0.

## [15.1.2] - 2026-12-12

### Fixed
- Settings toggles in the General page did not respond to clicks
  (QCheckBox::hitButton deferred to the style hit rect, which missed the
  custom-painted rows; hits are now accepted across the whole row).
- Settings window, tray menu and hand-painted widgets now follow dark
  system themes instead of rendering a broken light/dark mix. The
  stylesheet is tokenized and colors adapt to the system palette;
  SNAPRACK_SETTINGS_THEME=dark|light can force a mode.
- Desktop entry branding: app grid no longer shows the legacy translated
  name or fails to associate windows (StartupWMClass=snaprack).

## [15.1.1] - 2026-12-12

### Fixed
- The rack no longer unfolds while the user operates menus, tray icons or
  window controls sharing the top screen edge: any mouse click suppresses
  expansion until the cursor has left the hot zone and re-entered it.
  Clicking is now detected globally on all three platforms (X11 pointer
  polling, Windows GetAsyncKeyState, macOS NSEvent.pressedMouseButtons),
  requiring no additional permissions anywhere.

## [15.1.0] - 2026-12-11

### Added
- Rack display mode and position settings are now available on all platforms
  (previously Linux-only due to a stale compile-time guard).
- Hovering the rack hot zone now requires a ~400 ms dwell before the
  clothesline unfolds, so passing through the top screen edge for unrelated
  clicks (window controls, browser UI) no longer triggers it accidentally.
- Documentation of the hover dwell behavior in the README.

### Fixed
- macOS: module toggles in the settings window were unreliable — the first
  click only activated the application window without reaching the switch,
  and configuration changes could be silently dropped when Qt's atomic
  config-file replacement broke the file watcher. Writes now notify the
  daemon explicitly and the settings window takes focus on open.
- macOS: "SnapRack is damaged and can't be opened" — the DMG shipped a
  bundle whose code signature no longer matched its contents (the icon was
  regenerated after signing). The bundle is now re-signed as the final step
  of DMG creation and the seal is verified before packaging.
- Rack legacy storage migration now copies data even when the new storage
  directory already exists with empty subdirectories.
- Windows: `snaprack-cli` wrapper build errors.
- Repository homepage URL after the rename to walden0o/snaprack.

## [15.0.0] - 2026-12-11

First SnapRack release: cross-platform clothesline rack, clipboard history
and independent module toggles on Linux, macOS and Windows, unified SnapRack
branding, automatic migration of configuration and rack contents from
flameshot.
