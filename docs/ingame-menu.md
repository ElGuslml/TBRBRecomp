# The game menu (BACK held for 2 seconds)

**Status: written, not run yet (2026-12-07, branch `feat/ingame-menu`).** The code builds on the ReXGlue SDK's game
menu (its `feat/sdk-0.13` change 142); nothing of it has been seen on screen.

## What it does

Holding BACK for 2 seconds in the menus or in a song's pause opens a panel at the right edge of the window, with the
game still visible and a little dimmed beside it. It has the note highway's rows ([highway.md](highway.md)): its scale
with one player (80-120 %), its length (100, 125, 150 %), its perspective (25-150 %), the notes at the console's speed
(shown with a perspective other than 100 %) and a button back to the console's highway. In a song's pause the
highway changes at once; elsewhere the next song takes the values. The panel's last line says which.

BACK on a controller (a guitar's Back, the DualSense's Create) or its key on the keyboard (`hid.keybind_back`, Space
or Backspace). A card in the window's bottom right corner shows the hold after a third of a second, its BACK pill
filling, only where the menu may open (it goes if the screen changes during the hold); in a song's pause it shows
all the time, so players find the menu. While the panel is open over the pause, the pause menu is hidden, so the
highway shows whole as it changes. A shorter
press still reaches the game when it is let go, so BACK keeps working on every screen (on its release rather than its
press). In the panel: the D-pad or the left stick moves (a guitar's strum bar too), left and right change a value; A
holds a value so that up and down (the strum bar) change it, and A or B lets it go; A turns a switch over and presses
a button; B, Start or BACK closes;
the keyboard's arrows, Enter and Escape and the mouse work too. The game reads the controllers at rest while it shows.

The values are the launcher's Mods > Highway rows: each change is written into `tbrb_options.toml` at once, and the
launcher (3.46.0) reads them again when the game ends.

## Where it does not open

While a song plays (BACK deploys Beatlemania there), in a video (the intro, the attract loop, the credits, the
story's films and the media it unlocks), on loading and saving screens, during a screen change, in the calibration and
in the online audio sync: only the menus (the title's PRESS START among them) and a song's pause. The game's log says, for each screen BACK is first held on, whether the menu
may open there (`[ingame_menu] BACK on pause_screen ...`).

## How

The SDK draws the panel and handles the hold (`IUISystem::SetGameMenu`): its host input filter hides BACK from the
game while it is held and hands a shorter press back with a new packet number, as the game's input thread
(`sub_823E4D20`) needs to see it. `src/ingame_menu.cpp` gives it the rows, the condition (the current screen's name
read from the game's UI manager, `src/screens.cpp`, and the song's time standing still) and the saving.
`src/highway.cpp` applies a change in the pause: after the frame's draw (`sub_821D01D0`) it calls the game's
SetConfiguration (`sub_82604810`) for the track panel with the configuration it keeps, then the view time update
(`sub_826048F0`), as the game does when a song starts. Practice, the tutorials and the drum trainer take the values at
their next start.

## Turning it off

`ui.game_menu = false` (the SDK's setting): BACK reaches the game as it is pressed and the menu never opens.
