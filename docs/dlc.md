# Downloadable content (DLC)

**Status: used (Gustavo, 2026-12-04: his 98 packages add their songs to the song list); only this game's packages on
from RecompLauncher 3.43 (below).** The player's DLC folder: the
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

## Which packages: only this game's songs

**Symptom (testers, 0.1.0):** with a DLC folder shared with the other Rock Bands, their songs were in the song list
(customs and Rock Band DLC, "998 Disc Songs"), and choosing one showed "To play this song, you need the latest update"
or "The song data you were accessing has become unavailable ... Your game session has restarted". With the first Rock
Band's packages the game can close at its start.

**Cause:** the launcher turned on every package of the folder (`kDlcRule` was empty), whatever game it was made for. On
the console the game sees only its own content folder. Its songs are `(game_origin beatles)`, `version 20`, `format 0`
(the disc's 45 and its downloadable and community songs); Rock Band 3's are version 30 (the update message), the
first two Rock Bands' have none of this game's data, and the first Rock Band's have no `song_id`: looking for a song by
its ID (a song of the saved game no longer listed), the game reads the missing value and closes (`sub_8226A190`).

**Fix (RecompLauncher 3.43, `kDlcRule{.song_origin = "beatles"}`):** the launcher reads each package's
`songs\songs.dta` and turns on the packages whose songs say `game_origin beatles`; the others are turned off, with the
note "Not made for this game: while it is on, its songs are in the song list but do not play, and some close the game".
The header's title ID cannot tell: the community's packages for this game carry `454108B1` or the dashboard's
`FFFE07D1`, and their header names "Rock Band 3" or "Rock Band 0" (both from the same community: "For more CDLC please
join discord.gg/XM9gexj", song IDs 999xxxx). The page shows every package whose songs are this game's in one group named
"The Beatles: Rock Band", whatever its header says: the official ones and the customs together.

**To turn it off:** turn the package on in the DLC page (the player's choice is kept).
