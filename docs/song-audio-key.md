# The songs' audio key (not needed)

**Status: no fix (2026-11-28, from the game's files and code); a run must confirm that the songs play.**

Rock Band 2 needs a fix here (its `docs/song-audio-key.md`): its version 12 audio files take their key from the
console's hypervisor, and the runtime does not know the key the hypervisor uses. This game does not ask the
hypervisor for a key.

A song's audio is a `.mogg` file (Harmonix's multitrack Ogg Vorbis), encrypted. The disc's archives hold 1,263:
- 1,205 of version 11 (the tutorials, the loading and result voice-overs, some sound streams). They are decrypted with
  AES-128-CTR and one fixed key in the executable (`0x82A3189C`, the same key as Rock Band 2's version 11 files).
- 58 of version 16: the 44 songs' audio, the menus' music (`sfx/streams/shellmusic_*`, `credits`), the drum
  trainer's and the frame rate test's. The game decrypts these itself, with its own (obfuscated) code: the header
  reader (`sub_829A53B0`) keeps a block of the file's header, and the per-file cipher (`sub_829A4DC0`,
  `sub_829A4E50`, `sub_829AA8A8`, `sub_829AA4D8`) calls nothing of the kernel but the memory allocator's functions:
  no key and no crypto function.

There are no files of versions 12 and 13, the ones that need the hypervisor's key in Rock Band 2. This game's code for
them does nothing (`sub_827F0080` is an empty function), and the executable imports neither `XeKeysSetKey` nor
`XeKeysAesCbc`.

**Turning it off.** Nothing to turn off.
