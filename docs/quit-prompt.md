# Quitting from the title screen

**Status: checked (2026-12-04, `tbrb_098`; on SDK 0.13.1, 2026-12-07, `tbrb_121`).** The title screen: B shows the
dialog, B cancels it, A quits. The main menu: B goes back to the title, no dialog. In the demo that the title plays
after a while, the first B only returns to the title.

## What it does

On the title screen ("PRESS START") B asks whether to quit the game (the SDK's quit prompt): A quits, B closes the
dialog. B does nothing there on the console. On the main menu B still goes back to the title, as on the console; B
again then asks.

## How

`src/quit_prompt.cpp` gives the SDK's prompt a condition (`IUISystem::SetQuitPromptCondition`, set in `OnInit`), tested
when a press of B begins. The game's UI manager (TheUI, a static object at `0x82A43E28`, reached through the pointer at
`0x829FA1CC`) must have no transition (+16 is 0) and no screen pushed over the current one (the vector at +24 / +28 is
empty), and its current screen (+44) must be named `splash_screen` (its Hmx::Object name at +24). The title's script
(`ui/splash/splash.dta`) handles only Start; the main menu (`main_screen`) has `(back splash_screen)`. Rock Band 2 does
the same; its UI manager keeps these fields at other offsets.

## Turning it off

`ui.quit_prompt = false` (the SDK's setting; the old `--quit_prompt=false` still works): the dialog never opens.
