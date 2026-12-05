# Autoplay

**Status: used (2026-12-04): `--tbrb_autoplay=all` played whole songs in the flares' tests
(`local_docs/09`, `local_docs/11`).** The Beatles Rock Band Launcher's Mods >
Tools > "Autoplay" (`tbrb_autoplay`: none, others, all).

## What it is

The game's own autoplay, in the retail executable as in Rock Band 2 (its tutorials use it): a player's beat matcher
hits every note itself, and the vocals score themselves. Each player's config (BandUser) keeps it in its `autoplay`
property (+296), which the player applies at each song's start (GemPlayer `sub_822939F0`, VocalPlayer `sub_8228AFA0`:
`SetAutoPlay(config's autoplay)`).

## How

`src/autoplay.cpp` sets that byte just before, from `tbrb_autoplay`: none leaves it (the console), others turns it on
for every player but player 1 (the band's first config, BandUserMgr `[0x82A42284]`'s vector at +40, where the local
users come first) and off for player 1, all turns it on for everyone. The players are the band's: with one player,
"others" changes nothing. The log says `[autoplay] player N (...): plays by itself`.

To check in a run: a solo song with All, then Others with two controllers (player 2 plays by itself), and the vocal
harmonies with All.

## Turning it off

The row at None, or `--tbrb_autoplay=none`.
