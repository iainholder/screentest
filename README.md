# Screentest

Fills the whole screen with one solid color, to spot dead or stuck pixels and
to see the smudges while you clean. Lives in the system tray. Launching it
turns the screen red.

Right-click the color or the tray icon for the menu.

| Key | Action |
| --- | ------ |
| `R` `B` `G` `W` | Red, blue, green, white |
| `Esc` | Hide the color (stays in the tray) |
| `Q` | Quit |
| `Menu` | Open the menu |

Left-clicking the tray icon, or launching again, brings the color back. The
color covers the bar, so hide it to reach the tray. The cursor disappears after
two seconds so it can't sit on top of a bad pixel.

## Build

`bin/build`, `bin/test`, and `bin/install` (adds it to the app launcher).
