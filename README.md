# Green Obsidian Resonance

A faceted emerald Omarchy emblem drifts over waves of light. A brief arc of lightning lights the surrounding particles every 19 seconds.

![Green Obsidian Resonance](preview.png)

Each display gets its own scene, sized to its orientation and scale. All displays share one animation clock. Connecting a display brings it into the current frame. Disconnecting one leaves the others running. One input dismisses every overlay.

## Requirements

Use Omarchy Quattro, Quickshell and Hyprland on Wayland with any number of active displays. The native overlay requires Qt 6 and LayerShellQt. On Arch, install missing packages with the command below. Git, Bash, coreutils and diffutils are also required.

```sh
sudo pacman -S --needed gcc pkgconf qt6-base layer-shell-qt
```

## Installation

Choose one source. If you installed and enabled the plugin through the marketplace, continue with **Build and preview**.

Public GitHub install:

```sh
omarchy plugin add https://github.com/thetxeagle/omarchy-resonance.git --enable --yes
```

## Build and preview

Build locally after installation and after each update. The renderer and a local SHA-256 receipt live in `~/.local/lib/thetxeagle.resonance`. Setup verifies ownership, permissions and the recorded digest before running, upgrading or removing the renderer. It leaves older untracked binaries under `~/.local/lib/resonance` alone. A keypress, click or pointer movement dismisses the preview.

```sh
cd ~/.config/omarchy/plugins/thetxeagle.resonance
./setup build
omarchy-shell thetxeagle.resonance status
omarchy-shell thetxeagle.resonance preview
```

## Make it the default (optional)

With `~/.local/bin` before the system commands in your login PATH, run the following. When upgrading from 1.0.0 or 1.1.0, run `./setup build` and then `./setup default` again if you previously opted in. This upgrades the unmodified previous launcher and preserves unrelated or edited launchers. The second command should print the launcher in your home directory.

```sh
~/.config/omarchy/plugins/thetxeagle.resonance/setup default
bash -lc 'command -v omarchy-launch-screensaver'
omarchy-launch-screensaver force
```

The launcher uses Resonance when the enabled service reports `single-display` or `multi-display`. A two-second status timeout, no active displays, disabled plugins and explicit stock effects use the system saver. Use `/usr/bin/omarchy-launch-screensaver force` to bypass Resonance. The normal idle path honors the screensaver toggle. An app holding an idle inhibitor can delay activation.

Omarchy still manages idle timeouts and locking. This visual overlay provides no authentication. Rendering per display is capped at 1920 pixels on the long edge and approximately 24 frames per second.

## Removal

If you opted into the default, restore the launcher **before** removing the plugin. Restore removes only an exact matching launcher. Skip that line if you only previewed it.

```sh
~/.config/omarchy/plugins/thetxeagle.resonance/setup restore
~/.config/omarchy/plugins/thetxeagle.resonance/setup remove
omarchy plugin remove thetxeagle.resonance --yes
```

## Privacy and development

The service checks the screen count locally and accepts preview requests over shell IPC. The renderer uses a local instance lock and dismisses on input without saving keystrokes. There are no analytics, runtime downloads or remote requests. Setup uses the local compiler. Installing or updating through Git and installing dependencies contact the chosen hosts.

Run `omarchy plugin validate "$PWD"` and `./tests/check` from the checkout. The tests use a temporary home. For isolated multi-output checks, run `./tests/outputs` with Sway, grim, wtype and ImageMagick installed. Include your Omarchy version, screen count and steps to reproduce when reporting an issue.

[MIT license](LICENSE). Independent community plugin for Omarchy.
