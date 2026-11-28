# Quickplay's empty screen (the song list never loading)

**Status: fixed in the runtime (not run by players yet).**

**Symptom.** In Quickplay, Start on the band screen left an empty screen for good; the song list never came.

**Cause.** The runtime's `XNetRandom` returned the same bytes (0xBB) on every call, a placeholder inherited from
Xenia. The game builds each of its users' identifiers from it, so all of them got the same one: the pool of remote
players the game keeps for online play then looked like members of the local band, and the song list waited forever
for their song lists to arrive (`SongSyncPanel`).

**Fix.** `XNetRandom` returns random bytes, as the console does (the ReXGlue SDK's `src/kernel/xam/xam_net.cpp`).

**Turning it off.** Not possible: without it Quickplay cannot reach the songs.
