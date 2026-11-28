# The main loop and the exception filter (not needed)

**Status: no fix (2026-11-28). The first boot, with no patch, reached the intro cinematic.**

Rock Band 2 needs a fix here (its `docs/boot-exception-filter.md`). Its `main` makes a function of its own the
top-level exception filter and then writes to address 0 on purpose. On the console, the filter runs the game's main
loop. The runtime cannot deliver that fault, so the write ended the game.

This game's `main` (`sub_821D2F20`, called by the C runtime's start at `0x826365C4`, reached from the entry point
`0x82636438`) builds the application object (`sub_821D0B10`) and calls the main loop directly (`sub_821D05D8`, a
branch to `sub_821D0238`, Rock Band 2's `sub_821D0368`). It installs no filter and makes no write to address 0. Only
the C runtime calls SetUnhandledExceptionFilter (`sub_82635E48`: `sub_8262C6C0`, `sub_8262D7A0`).

**Turning it off.** Nothing to turn off.
