# The game's language

**Status: offered (2026-12-04).** The launcher's Settings > Game > Game language: English, French, German, Italian or
Spanish (`kLanguages` in `launcher/game.h`).

## How the game chooses

The disc (USA, Europe) has five complete languages, each with its own texts (`ui/locale/<lang>/gen/locale.dtb`),
subtitles (`ui/subtitles/<lang>`) and the tutorials' spoken lines (`ui/tutorial/streams/<lang>`): `eng`, `fre`, `deu`,
`ita`, `esl` (Spain's Spanish). `config/system.dta` says:

```
(language (default eng) (supported (eng fre ita deu esl)))
```

The game reads the console's language (`XGetLanguage`, which the SDK answers with `user_language`) and uses it when it
is one of those five, English otherwise. `jpn` (a 4 KB stub, for Japan's own disc) and `pse` (the developers'
pseudo-language) are not offered. The game has no language menu of its own.

## The launcher

The row writes `user_language` (3 German, 1 English, 5 Spanish, 4 French, 6 Italian) to `tbrb.toml` when the options
are saved. Until the player chooses one, the launcher takes the Windows display language when it is one of the five,
English otherwise: a player whose Windows is in Spanish gets the game in Spanish after updating.

Checked: the title screen and the main menu in each language (`--user_language=3, 4, 5, 6`): "APPUYER SUR START",
"JUEGO RÁPIDO", "SCHNELLES SPIEL", "PARTITA RAPIDA".

**To go back to English:** choose English in the row (or `user_language = 1` in `tbrb.toml`).
