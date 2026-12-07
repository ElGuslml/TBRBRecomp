# Stutters the first time something is shown (NativeXRenderer)

**Symptom.** With NativeXRenderer, the first time the game shows something (a menu, a venue, an effect) it can stutter.
The next time it plays smoothly.

**Cause.** NativeXRenderer translates the game's shaders to Vulkan, and the graphics driver compiles each combination of
them with the drawing state (a pipeline) the first time a draw needs it. The renderer keeps every pipeline it compiled
(`userdata\cache\native_x_renderer\454108B1.pipelines`) and prepares them at the next start, so only a first time
stutters.

**Fix (NativeXRenderer D129-D136, as in Rock Band 2 and the Guitar Hero games).** The game ships a list of the pipelines
found while playing it, `454108B1.pipelines.list` beside `TBRBRecomp.exe`. It names each shader by a hash of its code:
the code itself comes from the player's own game files, so nothing of the game is in it. The Beatles: Rock Band keeps
all of its compiled shaders in one file inside its archives, as Rock Band 2 does: `xbox_shaders` in
`gen\main_xbox_2.ark` (15.4 MB stored as it is, 11,382 shader containers: 4,358 distinct programs, 140 vertex and
4,218 pixel; packed on any byte, which NativeXRenderer reads since its D189). A second file, `xbox_preinit_shaders`
(`gen\main_xbox_1.ark`), holds only copies of shaders of the first. NativeXRenderer
cannot read the archives, so the game's side reads that file for it (`src/ark.cpp`, the profile's
`read_shader_archives` in `src/native_x_renderer_tbrb.cpp`). The first time Play is pressed, the launcher shows
"Compiling shaders" while the game's executable, without a window, compiles every listed pipeline for this graphics card
and driver; the game then creates them at its start.

**The list** (2026-12-04) comes from the stored pipelines of Gustavo's play tests since 2026-11-28 (the title, the
menus and the songs he played) and of a tester, Bottorenkaosu, who played every song of the game to fill it.
- **Size:** 858 of 858 shaders found in the game's files (774 pixel, 84 vertex), 876 translations, 1,221 pipelines.
  The tester's first storage, from most of the game, had given 634 shaders and 932 pipelines with Gustavo's.
- **"Compiling shaders":** 3.3 s on an RTX 4070 Ti. Every whole pipeline is ready after 5.0 s, behind the parts it
  links first.
- **The game's start:** the 1,221 pipelines are created in 0.59 s, during the logos.

The list grows with every player's storage. It is made again from any number of them, separated by `|`:
`TBRBRecomp.exe --native_x_renderer_make_pipeline_list=454108B1.pipelines.list
--native_x_renderer_pipeline_list_inputs="<a copy of a userdata\cache\native_x_renderer\454108B1.pipelines>|<another>"`.
A player sends only `454108B1.pipelines`, from the game's folder after playing with NativeXRenderer. The `.vkcache`
beside it belongs to their graphics driver and is of no use on another machine.
The launcher's `kHasPipelineList` is on. Pixel shaders specialized to a draw (NativeXRenderer D146) are not in the list
by design: they compile behind their generic pipeline, which draws meanwhile, so they do not stop the picture.

**How to turn it off.** Skip on that screen starts the game at once; it then compiles at its draws. Without the list file,
or with the Xenos renderer, the launcher does not show it. The tool can be run by hand:
`TBRBRecomp.exe --native_x_renderer=true --native_x_renderer_prepare_pipelines=progress.txt`.
On the ReXGlue SDK 0.13 the tool runs as one of the game's tool modes, before any driver starts and without a
window (`src/tbrb_app.h`); its report there: 858 shaders, 2,107 pipelines in 2 s, exit code 0.
