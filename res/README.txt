TBRBRecomp {VERSION} - The Beatles: Rock Band (Xbox 360), for Windows
========================================================================

The Xbox 360 game, recompiled to run natively on Windows. Nothing to compile and no emulator to set up. You do need
your own copy of the game: this package contains no game files.

Not affiliated with or endorsed by Apple Corps, Harmonix, MTV Games, Electronic Arts or Microsoft.


WHAT YOU NEED

- Windows 10 or 11, 64-bit.
- A graphics card with up-to-date drivers that support Vulkan (NativeXRenderer, the recommended renderer) or
  Direct3D 12 (the Xenos renderer).
- Microsoft Visual C++ Redistributable 2015-2022 (x64). Most PCs already have it. If Windows says that
  MSVCP140.dll or VCRUNTIME140.dll is missing, install it from:
  https://aka.ms/vs/17/release/vc_redist.x64.exe
- Your The Beatles: Rock Band disc as an ISO file (the disc sold in the USA and Europe; about 4.6 GB once
  installed).
- Something to play with: an Xbox 360 guitar, drum kit or USB microphone works as on the console. Any other
  controller can play guitar, drums or sing, and the keyboard can be a guitar or a drum kit. Xbox One guitars and
  drum kits need Microsoft GameInput: the installer offers it, and so does the launcher's Controls tab.
- To sing: any microphone connected to the PC.


GETTING STARTED

1. Run the installer (TBRBRecomp-{VERSION}-setup.exe: it installs for your Windows user, without administrator
   rights), or extract this zip to any folder you can write to, for example C:\Games\TBRBRecomp.

2. Run "The Beatles Rock Band Launcher.exe". The first time, it asks for your ISO, checks that it is the right game
   and installs its files next to the launcher. Then it asks you to create your profile (your saves, achievements
   and playtime, shared with the other ElGus Recomps launchers). You only do this once.

3. Choose your options and press PLAY.

4. Calibrate once: in the game's options, calibrate the audio and video lag, so the notes match what you hear.

You can also copy the game files yourself: put the disc's contents into the "assets" folder, so that
assets\default.xex exists (extract-xiso, https://github.com/XboxDev/extract-xiso/releases, gets them out of an ISO).
If your default.xex is not the version this build was made from (CRC32 9D29FC2C), the game warns you: a different
version will most likely crash.


"WINDOWS PROTECTED YOUR PC"

The programs are not signed by a company, so Windows may warn you the first time you run them. Click "More info",
then "Run anyway" (once for each program). With the zip you can avoid it: before extracting it, right-click it,
Properties, tick "Unblock" at the bottom of the General tab, OK.


THE LAUNCHER

It works with the mouse, the keyboard or a controller. Changes are saved at once and apply when you press PLAY.
When you quit the game, the launcher comes back.

- Play: starts the game. Your settings and achievements at a glance.
- DLC: choose the folder where you keep your Xbox 360 packages. The game reads them from there (nothing is
  copied), and their songs join the song list. Each package has its own switch.
- Achievements: the game's 50 achievements. In the game, F7 shows the same list.
- Mods: changes to the game itself (see MODS).
- Controls: your guitars, drum kits, controllers, the keyboard and the microphone (see CONTROLS and SINGING).
- Settings:
  - Display: monitor, fullscreen, borderless or window, resolution, image format (fill a screen wider than 16:9,
    or keep 16:9 with bars), frame rate (60 FPS as on the console, or 120, 144, 160, 165 or 240 FPS where your
    monitor reaches it; experimental), V-Sync.
  - Graphics: the renderer. NativeXRenderer (recommended) draws the game natively with Vulkan; Xenos emulates the
    Xbox 360's graphics instead: try it if something looks wrong, and tell us where. Also: upscaling (AMD FSR 1 or
    NVIDIA NIS) and the internal resolution, antialiasing (SMAA or FXAA), sharpness, anisotropic filtering and
    ambient occlusion (soft shadows on the stage and the band; off by default; NativeXRenderer only).
  - Effects: the game's screen effects, each on by default as on the console: bloom, depth of field (and its
    strength), color looks, film grain, trails. Film frame rate (off by default): the game's looks move the
    stage only 30 times a second, like film; off, the stage moves at the full frame rate.
  - Audio: output device, channels, volume (up to 200 %), mute in the background, and Low latency audio (the
    sound reaches your speakers sooner; other programs cannot use that device while the game runs; turn it on
    first, then calibrate in the game).
  - Game: the launcher's language, the game's language (English, French, German, Italian or Spanish; your
    Windows language until you choose one), black bars in the menus (with a screen wider than 16:9; songs fill the
    screen), skip the intro (the logos end as soon as the game has loaded, without the intro movie).
- Your profile (your picture at the top right): hours played, streaks, your games and favorite achievements.

With NativeXRenderer, the first PLAY (and the first after a graphics driver update) shows "Compiling shaders" for a
few seconds: the game's shaders are prepared then, so songs do not stutter later.


MODS

Each one is as on the console by default.

- Highway:
  - Highway scale: the note highway smaller or larger when you play alone (80 to 120 %).
  - Highway length: each note shown earlier (125 or 150 %), at the same speed: you read further ahead. The
    timing to hit the notes does not change.
  - Highway perspective: flatter or steeper (25 to 150 %). Notes at the console's speed (under it): the notes
    reach the strike line as fast as at 100 %, whatever the perspective.
- Gameplay:
  - No strum limit: on the console, a strum within 52 ms of the last one is dropped; on, every strum counts.
  - Hit window: Original (100 ms before and after the note), Warriors of Rock (116 / 100 ms), YARG (70 / 70 ms)
    or Wide (130 / 130 ms). Unless it is Original, scores are not comparable with the console's.
  - Sustain drop leniency (0 to 200 ms): a long note is kept that long after you let go of its fret.
  - Infinite front-end: hammer-ons and pull-offs fretted early count when they reach the hit window.
  - The game's own rules: Hammer-on lock (on), Overstrum keeps the sustain (off), HOPOs on chords (off), Strum
    leniency (60 ms) and HOPO leniency (60 ms).
- Sound: Your voice in the speakers (on): the game plays the singer's voice back, as on the console. Turn it off
  if your microphone whistles through your speakers.
- Tools: Autoplay. "The other instruments": the game plays every player but player 1, so you play your part with
  the band beside you. "All": the game plays everyone, to watch a song. Scores made this way may be saved as yours.


CONTROLS

- A guitar or a controller: its frets are A, B, Y, X and LB of an Xbox controller, strum is the D-pad, the whammy
  bar the right stick, and Beatlemania (the game's Overdrive) is Back, or tilting a guitar. Any button can be
  reassigned. If a guitar's whammy bar reads pressed at rest or does nothing, or tilting gives no Beatlemania (some
  third-party guitars), use Assign on its row.
- A controller's Instrument: Guitar (the default), Drums, or Vocals for the singer.
- The keyboard ("Play with keyboard and mouse"): frets D F J K L, strum with the Up and Down arrows, whammy on the
  Right arrow, Beatlemania on Space or Backspace, Start on Enter. As a drum kit: D red, F yellow, J blue, K green,
  Space the kick pedal, Backspace Beatlemania. Any key can be changed.


SINGING

1. In the launcher's Controls tab, choose Microphone and pick your microphone.
2. Sing as loud as you will in a song and watch the Level bar: it should reach the yellow without touching the red.
   Change the Gain if it does not.
3. Choose the controller that sings and set its Instrument to Vocals.

If the pitch line jumps around, lower the Gain; if the game does not hear you, raise it. Headphones help: with
speakers, the microphone hears the song too. If it whistles (feedback), turn off Mods > Sound > Your voice in the
speakers.


PLAYING TOGETHER

The first controller to press a button plays with your profile and its saves. The other controllers join as its
guests, as on the Xbox 360.


QUITTING THE GAME

On the title screen ("PRESS START"), press B (the red fret): the game asks whether to quit. A (the green fret, or
Enter) quits, B (or Escape) goes back.


STEAM BIG PICTURE

Add "The Beatles Rock Band Launcher.exe" as a non-Steam game, to choose options and play with a controller. Or add
TBRBRecomp.exe: it starts straight into the game with your saved options.


FILES

- tbrb.toml            Base settings. Created with the defaults this game needs if it is missing.
- tbrb_options.toml    What the launcher saves. Loaded after tbrb.toml.
- logs\                Log files: the game's (tbrb_NNN.log) and the launcher's (launcher_NNN.log, with a .dmp file
                       when it stopped responding). Attach the latest ones when you report a problem.
- userdata\            The shader cache and your DLC folder's list. If the game folder cannot be written (for
                       example under Program Files), it goes to Documents\tbrb instead.
- Your saves, achievements and playtime are in your profile: %APPDATA%\ElGuslml Recomps.

Command line options (--name=value, for example in Steam launch options) win over both files, e.g.
--tbrb_frame_rate=120, --native_x_renderer=false (the Xenos renderer) or --tbrb_autoplay=all.


REPORTING A PROBLEM

Tell us on Discord (https://discord.gg/XQtM5TmNs8): where in the game it happened, a screenshot if you can, and the
latest files in the logs folder. If something looks wrong, try the other renderer (Settings > Graphics > Xenos) and
tell us whether it happens there too.


KNOWN ISSUES

- Above 60 FPS is experimental.
- Only the disc's version of the game is supported (no title update).


THANKS

To Bottorenkaosu, a huge Beatles fan, who tested the game before its release and played every one of its songs so
that the launcher can prepare all of its shaders before you play; and to everyone in our Discord community, for
testing, reporting problems and cheering the project on.


MORE INFORMATION

{MORE_INFO}

TBRBRecomp's own code is under the MIT license (LICENSE). It is built on the ReXGlue SDK and other components under
their own licenses: see THIRD_PARTY_NOTICES.md and the "licenses" folder.
