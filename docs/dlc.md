# Downloadable content (DLC)

**Status: used (Gustavo, 2026-12-04: his 98 packages add their songs to the song list).** The player's DLC folder: the
game reads Xbox 360 content packages where they are, as the Guitar Hero recompilations and Rock Band 2 do (`kDlcMode =
kFolder` in `launcher/game.h`).

## Your DLC folder

The Beatles Rock Band Launcher's DLC page takes the folder where the player keeps their packages (STFS files: LIVE,
PIRS or CON, in it and its subfolders; the console's `<title ID>\00000002\` layout is fine). The launcher reads each
package's header, groups the packages by the game they were made for, and writes the game's list,
`userdata\0000000000000000\454108B1\content_packages.txt`, with those turned on. The game (the SDK's change 80) lists
them as its downloadable content and reads them from their files: nothing is copied, written or deleted.

## The game's packages

The Beatles: Rock Band's downloadable albums and songs (Abbey Road, Sgt. Pepper's Lonely Hearts Club Band, Rubber
Soul, the singles) are published under its own title ID, `454108B1`: its executable names no alternate title ID (no
XEX header `0x407FF`, where Rock Band 2 names the first Rock Band's `45410829`), so it reads only its own packages, the
SDK's ordinary case. The other Rock Band games' song packages are not for this game.

## Which packages

No check (`kDlcRule` is empty): every package in the folder is on by default. A Rock Band package holds only folders at
its root (`songs\`), which the launcher's rule cannot name; a folder shared with other games' packages should have
those turned off on the page.
