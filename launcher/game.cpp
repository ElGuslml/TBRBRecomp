// This game's own texts (game.h): the screen effects' switches, the menus' black bars, the note highway's rows (GH
// Warriors of Rock's, with The Beatles: Rock Band's times), Mods >
// Gameplay's rows, the Instruments page's words (a controller's two parts, the keyboard's strum switch) and the
// guitar's and the drums' functions on the Keyboard and Gamepad pages, in the launcher's languages (English, German,
// French, Spanish, Italian). The first run's screens are the launcher's own.
// GH Warriors of Rock's, with Rock Band's words: Beatlemania (the game's Overdrive), a kit of four pads and a kick
// pedal (no cymbals in this game).

#include "game.h"

#include "settings.h"

namespace launcher::game {

const GameTexts& GameTextsFor(uint32_t language) {
  static const GameTexts kEnglish{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "The glow around lights and bright surfaces.",
          "Depth of field", "The background blurred in some camera shots.",
          "Color looks", "The venues' black and white, sepia, negative and tinted looks.",
          "Film grain", "The grain over the image.",
          "Trails", "Ghost images left behind what moves, in some looks.",
          "Film frame rate", "Some looks update the stage only 30 times a second.",
          "Black bars in the menus", "With an ultrawide format: the menus at 16:9, black at the sides; songs fill the screen.",
          "Your voice in the speakers", "The game plays the singer's voice back, as on the console.",
          "Notes at the console's speed", "The notes reach the strike line as fast as at 100 %.",
          "No strum limit", "Every strum counts, however fast you strum.",
          "Infinite front-end", "HOPOs fretted early count as they enter the hit window.",
          "Hammer-on lock", "A wrong fret inside a HOPO's window means it must be strummed.",
          "Overstrum keeps the sustain", "Strumming during a long note does not end it.",
          "HOPOs on chords", "Chords close together can be hammered too.",
          "Skip the intro videos", "The logos end once loaded; no intro movie.",
      },
      .toggle_help = {
          "The halo of light around the stage's lights and the brightest surfaces. Off, the image is sharper and flatter.",
          "Blurs the background in some camera shots, as a camera's lens does. Off, everything stays sharp.",
          "The looks the venues switch between during a song: black and white, sepia, photo negative, photocopy, posterized colors, tints and stronger contrast. Off, the scene keeps its own colors: the Ed Sullivan show in color too, and the fades to black or white at a song's end go with them.",
          "A fine grain over the image, as on film or old video.",
          "Some looks leave fading copies of what moves behind it, as an old video camera does. Off, there are no trails.",
          "Some looks show the stage as film does: its picture changes only 30 times a second while the note highway and the HUD stay smooth. Off, the stage moves at the full frame rate; it is then drawn in every frame, more work for the processor and the graphics card.",
          "With an image format wider than 16:9, the menus, the loading screens and the videos, made for 16:9, are shown with black bars at the sides. From a song's intro the stage fills the whole screen. Off, the menus fill the screen too; their art, made for 16:9, ends before the edges.",
          "The Beatles: Rock Band plays what the microphone hears through the game's sound, as on the console. With speakers, a sensitive microphone can hear itself and whistle (feedback): turn this off, or lower the microphone's Gain (Controls). Singing and scoring do not change.",
          "With a perspective other than 100 %, the notes take the same time to cross the highway, so they reach the strike line slower below 100 % (about a sixth slower at 75 %) and faster above it. On, the time on the highway changes with the perspective so they reach it at the console's speed: below 100 % each note shows for less time (on Expert 1.01 s instead of 1.2 at 75 %; a longer highway gives it back), above 100 % for longer. The game's Hyperspeed works on top of it as usual. Off, the console's times.",
          "On the console a strum within 52 ms of the last one is dropped, so the game reads at most about 19 strums a second (15 at 60 FPS, where the frames round it to 67 ms): fast alternate strumming loses notes. On, every strum counts. A strum bar's bounce that hits nothing is still forgiven, as on the console; one that lands on a note counts as a strum. Off, as on the console.",
          "As in Clone Hero and YARG: hold the fret of a hammer-on or pull-off before it reaches the strike line and it counts as soon as it enters the hit window, without pressing it again at the right moment. The game's own rules stay: the note before it must have been hit, and after a miss or an overstrum the next HOPO must be strummed. Off, as on the console, the fret must be pressed while the note is inside the window.",
          "The Beatles: Rock Band's anti-ghosting: pressing a fret that is not the HOPO's while it is inside the hit window locks its hammer-on, and the note must then be strummed. On, as on the console. Off, a wrong fret never locks it, as with YARG's anti-ghosting off.",
          "On the console an overstrum (a strum with no note to hit) while you hold a long note ends it, and you lose its remaining points. On, the long note goes on; the overstrum still breaks your streak. Guitar and bass. Off, as on the console.",
          "The developers' option chord_hopos, left in the game: any note close enough to the one before (the song's HOPO threshold) whose frets differ from it is a HOPO, chords included. It applies when the song loads. Off, as on the console: only single notes that share no fret with the previous one.",
          "At each start the game shows its logos while it loads, then its intro movie. With this on, the logos end as soon as the game has loaded and the intro movie is not played: the title screen comes right away.",
      },
      .choices = {
          "Highway scale", "The note highway's size when you play alone.",
          "Highway length", "Notes seen earlier, from further away.",
          "Highway perspective", "How tilted the highway looks: flatter or steeper.",
          "Hit window", "How early or late a note can be hit.",
          "Sustain drop leniency", "How long a long note forgives letting go of its fret.",
          "Strum leniency", "How long a strum waits for the right frets.",
          "HOPO leniency", "How long after the window a HOPO can still be hammered.",
          "Autoplay", "Instruments the game plays by itself.",
          "Depth of field strength", "How much the background is blurred.",
      },
      .choice_help = {
          "Makes the note highway smaller or larger when you play alone, anchored at the strike line. At 80 % more of the stage shows around it. 100 % is the console's size; with two or more players the game's own sizes stay.",
          "Shows each note that much earlier, as in Clone Hero: the console's highway continues beyond its far end in its own perspective, so it gets a little taller and the extra notes come from further away, while every note still reaches the strike line at the same speed. On Expert a note normally shows 1.2 s before you play it; at 150 %, 1.8 s. The timing to hit the notes does not change. It applies to every player; it stops where the highway's lanes end: 150 % with one player, 131 % with two, 109 % with three. 100 % is the console's highway.",
          "The highway's perspective, as if the camera looked from farther away (below 100 %: the far end wider and its notes larger, more of the highway easy to read) or closer (above 100 %: the far end narrower and more compressed); the strike line stays where it is, as wide. The notes take the same time to cross the highway, so below 100 % they move slower near the strike line (about a sixth slower at 75 %) and above 100 % faster: the switch under it keeps the console's speed. The length above continues the same perspective. 100 % is the console's.",
          "The time around each note in which a strum or a hammer-on hits it, for guitar, bass and drums (the vocals have their own). Original is The Beatles: Rock Band's: 100 ms before and after. Warriors of Rock gives 16 ms more before the note; YARG's is narrower, 70 ms each side; Wide is 130 ms. Hammer-ons keep their extra margin after the window (HOPO leniency, below). Unless it is Original, scores are not comparable with the console's.",
          "As in Clone Hero: when you let go of a long note's fret, the note goes on for this long as if you still held it. Let go a moment early to reach the next note, or lift a finger for an instant, and the sustain is not dropped; press the fret again within it and the sustain goes on; if the note ends within it, it counts as held to the end. While it forgives, the note keeps scoring as if held. Off (0), as on the console, a sustain ends the moment you let go.",
          "When you strum with the wrong frets while a note is inside the hit window, the game waits this long for you to fix them before it counts an overstrum; fix them in time and the note is hit. 60 ms is the console's; YARG uses 50.",
          "A hammer-on or pull-off can still be played this long after the hit window closes, and only then is the note missed. 60 ms is the console's; 0 closes HOPOs with the window.",
          "The Beatles: Rock Band's own autoplay, the one its tutorials use: every note of an instrument is hit by itself, and the vocals' phrases are sung. None: as on the console. The other instruments: every player in the band but player 1 (the first in the band), so you play your part with the rest of the band beside you; they still join the band with their controllers. All: every player, you too, to watch a song. It applies at each song's start. Scores made this way may be saved as yours.",
          "How strongly the camera shots blur what is out of focus. 100 % is the console's: most shots blur the background fully, and a third of them the subject a little too. 75, 50 and 25 % blend in less of the blurred image; the focus stays where the shot puts it.",
      },
      .choice_values = {{{}, {}, {}, {"Original (-100 / +100 ms)", "Warriors of Rock (-116 / +100 ms)", "YARG (-70 / +70 ms)", "Wide (-130 / +130 ms)"}, {"Off"}, {}, {}, {"None", "The other instruments", "All"}, {}}},
      .dlc_where = "The game lists the songs with the disc's in Quickplay's song list.",
      .keyboard_tap_title = "Strum when a fret is pressed",
      .keyboard_tap_hint = "Each fret key strums as you press it; frets pressed within 20 ms of each other are one chord, one strum.",
      .part_instrument = "Guitar",
      .part_vocals = "Vocals",
      .gh3_layout_tip = "Play style (each controller its own): Controller, as in Guitar Hero III: in a song the game plays it with its own controller code for a guitar (Harmonix's, from its Guitar Hero games): a fret pressed plays, releasing one never does. Its buttons in a song are its own, apart from the menus': In a song, the frets, Beatlemania and the whammy bar, each on up to two buttons (LT, LB, RB, RT and A, Back or the D-pad, either stick; a whammy bar on a button is all or nothing); Navigation, the menus and the pause menu. Guitar, as an Xbox 360 one: frets on A, B, Y, X and LB, strum on the D-pad, the whammy bar on the right stick: for a guitar Windows sees as a controller (through an adapter).",
      .gh3_keyboard_tip = "Play style: Controller, as in Guitar Hero III: in a song the game plays the keyboard with its own controller code for a guitar: a fret key pressed plays and there is no strum (the arrows do nothing in a song). The menus keep the keys as they are. Guitar, as an Xbox 360 one: the arrows strum.",
      .song_star = "Beatlemania",
  };
  static const GameTexts kGerman{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "Das Leuchten um Lichter und helle Flächen.",
          "Tiefenschärfe", "Der unscharfe Hintergrund in manchen Kameraeinstellungen.",
          "Farblooks", "Die Schwarzweiß-, Sepia-, Negativ- und Farbfilter der Spielorte.",
          "Filmkorn", "Das Korn über dem Bild.",
          "Nachzieheffekt", "Geisterbilder hinter allem, was sich bewegt, in manchen Looks.",
          "Film-Bildrate", "Manche Looks zeigen die Bühne nur 30-mal pro Sekunde neu.",
          "Schwarze Balken in Menüs", "Bei Ultrawide: Menüs in 16:9, schwarz an den Seiten; Songs füllen den Bildschirm.",
          "Deine Stimme in den Lautsprechern", "Das Spiel gibt die Stimme des Sängers wieder, wie auf der Konsole.",
          "Noten im Tempo der Konsole", "Die Noten erreichen die Schlaglinie so schnell wie bei 100 %.",
          "Kein Anschlaglimit", "Jeder Anschlag zählt, egal wie schnell.",
          "Unendliches Front-End", "Früh gegriffene HOPOs zählen, sobald sie ins Trefferfenster kommen.",
          "Hammer-on-Sperre", "Ein falscher Bund im Fenster eines HOPO verlangt einen Anschlag.",
          "Überanschlag behält den Sustain", "Anschlagen während einer langen Note beendet sie nicht.",
          "HOPOs auf Akkorden", "Auch nahe beieinander liegende Akkorde lassen sich hämmern.",
          "Intro-Videos überspringen", "Die Logos enden nach dem Laden; kein Intro-Film.",
      },
      .toggle_help = {
          "Der Lichtschein um die Bühnenlichter und die hellsten Flächen. Aus ist das Bild schärfer und flacher.",
          "Macht den Hintergrund in manchen Kameraeinstellungen unscharf, wie ein Kameraobjektiv. Aus bleibt alles scharf.",
          "Die Looks, zwischen denen die Spielorte während eines Songs wechseln: Schwarzweiß, Sepia, Fotonegativ, Fotokopie, posterisierte Farben, Tönungen und stärkerer Kontrast. Aus behält die Szene ihre eigenen Farben: auch die Ed Sullivan Show in Farbe, und die Abblenden nach Schwarz oder Weiß am Ende eines Songs fallen mit weg.",
          "Ein feines Korn über dem Bild, wie bei Film oder altem Video.",
          "Manche Looks lassen verblassende Kopien hinter allem, was sich bewegt, wie eine alte Videokamera. Aus gibt es keine Spuren.",
          "Manche Looks zeigen die Bühne wie ein Film: Ihr Bild ändert sich nur 30-mal pro Sekunde, während Notenspur und HUD flüssig bleiben. Aus bewegt sich die Bühne mit der vollen Bildrate; sie wird dann in jedem Bild gezeichnet, mehr Arbeit für Prozessor und Grafikkarte.",
          "Bei einem Bildformat breiter als 16:9 erscheinen die Menüs, die Ladebildschirme und die Videos, die für 16:9 gemacht sind, mit schwarzen Balken an den Seiten. Ab dem Intro eines Songs füllt die Bühne den ganzen Bildschirm. Aus füllen auch die Menüs den Bildschirm; ihre für 16:9 gemachte Grafik endet vor den Rändern.",
          "The Beatles: Rock Band gibt wieder, was das Mikrofon hört, über den Ton des Spiels, wie auf der Konsole. Mit Lautsprechern kann ein empfindliches Mikrofon sich selbst hören und pfeifen (Rückkopplung): Schalte dies aus oder senke die Verstärkung des Mikrofons (Steuerung). Gesang und Wertung ändern sich nicht.",
          "Mit einer Perspektive außer 100 % brauchen die Noten gleich lang über die Bahn, erreichen die Schlaglinie also unter 100 % langsamer (bei 75 % etwa ein Sechstel) und über 100 % schneller. Eingeschaltet ändert sich die Zeit auf der Bahn mit der Perspektive, sodass sie sie im Tempo der Konsole erreichen: Unter 100 % ist jede Note kürzer zu sehen (auf Experte bei 75 % 1,01 s statt 1,2; eine längere Bahn gleicht das aus), über 100 % länger. Hyperspeed im Spiel wirkt wie gewohnt zusätzlich. Aus: die Zeiten der Konsole.",
          "Auf der Konsole wird ein Anschlag innerhalb von 52 ms nach dem letzten verworfen, das Spiel liest also höchstens etwa 19 Anschläge pro Sekunde (15 bei 60 FPS, wo die Bilder es auf 67 ms runden): Schnelles Wechselschlagen verliert Noten. Eingeschaltet zählt jeder Anschlag. Ein Prellen der Anschlagleiste, das nichts trifft, wird weiterhin verziehen, wie auf der Konsole; eines, das auf eine Note fällt, zählt als Anschlag. Aus: wie auf der Konsole.",
          "Wie in Clone Hero und YARG: Halte den Bund eines Hammer-ons oder Pull-offs, bevor er die Schlaglinie erreicht, und er zählt, sobald er ins Trefferfenster kommt, ohne ihn im richtigen Moment erneut zu drücken. Die Regeln des Spiels bleiben: Die Note davor muss getroffen sein, und nach einem Fehler oder einem Überanschlag muss der nächste HOPO angeschlagen werden. Aus, wie auf der Konsole, muss der Bund gedrückt werden, während die Note im Fenster ist.",
          "Das Anti-Ghosting von The Beatles: Rock Band: Drückst du einen Bund, der nicht zum HOPO gehört, während er im Trefferfenster ist, wird sein Hammer-on gesperrt und die Note muss angeschlagen werden. Ein, wie auf der Konsole. Aus sperrt ein falscher Bund nie, wie YARG ohne Anti-Ghosting.",
          "Auf der Konsole beendet ein Überanschlag (ein Anschlag ohne Note) eine gehaltene lange Note, und ihre restlichen Punkte gehen verloren. Eingeschaltet geht die lange Note weiter; der Überanschlag bricht trotzdem deine Serie. Gitarre und Bass. Aus: wie auf der Konsole.",
          "Die im Spiel gebliebene Entwickleroption chord_hopos: Jede Note, die nah genug an der vorherigen liegt (die HOPO-Schwelle des Songs) und andere Bünde hat, ist ein HOPO, Akkorde eingeschlossen. Gilt beim Laden des Songs. Aus, wie auf der Konsole: nur Einzelnoten, die keinen Bund mit der vorherigen teilen.",
          "Das Spiel zeigt bei jedem Start seine Logos, während es lädt, und danach seinen Intro-Film. Eingeschaltet enden die Logos, sobald das Spiel geladen ist, und der Intro-Film wird nicht gezeigt: Der Titelbildschirm kommt sofort.",
      },
      .choices = {
          "Notenbahn-Größe", "Die Größe der Notenbahn, wenn du allein spielst.",
          "Notenbahn-Länge", "Noten früher sehen, von weiter her.",
          "Notenbahn-Perspektive", "Wie geneigt die Bahn wirkt: flacher oder steiler.",
          "Trefferfenster", "Wie früh oder spät eine Note getroffen werden kann.",
          "Sustain-Toleranz", "Wie lange eine lange Note das Loslassen ihres Bunds verzeiht.",
          "Anschlag-Toleranz", "Wie lange ein Anschlag auf die richtigen Bünde wartet.",
          "HOPO-Toleranz", "Wie lange nach dem Fenster ein HOPO noch gehämmert werden kann.",
          "Autoplay", "Instrumente, die das Spiel selbst spielt.",
          "Stärke der Tiefenschärfe", "Wie stark der Hintergrund verschwimmt.",
      },
      .choice_help = {
          "Macht die Notenbahn kleiner oder größer, wenn du allein spielst, verankert an der Schlaglinie. Bei 80 % ist mehr von der Bühne zu sehen. 100 % ist die Größe der Konsole; mit zwei oder mehr Spielern bleiben die Größen des Spiels.",
          "Zeigt jede Note entsprechend früher, wie in Clone Hero: Die Notenbahn der Konsole setzt sich über ihr fernes Ende hinaus in ihrer eigenen Perspektive fort, wird dadurch etwas höher, und die zusätzlichen Noten kommen von weiter her, während jede Note die Schlaglinie mit derselben Geschwindigkeit erreicht. Auf Experte erscheint eine Note normalerweise 1,2 s, bevor du sie spielst; bei 150 % 1,8 s. Das Timing zum Treffen der Noten ändert sich nicht. Gilt für alle Spieler; sie endet, wo die Spuren der Bahn aufhören: bei 150 % mit einem Spieler, 131 % mit zwei, 109 % mit drei. 100 % ist die Notenbahn der Konsole.",
          "Die Perspektive der Notenbahn, als blicke die Kamera von weiter weg (unter 100 %: das ferne Ende breiter, seine Noten größer, mehr von der Bahn gut lesbar) oder von näher (über 100 %: das ferne Ende schmaler und gestauchter); die Schlaglinie bleibt, wo sie ist, und so breit. Die Noten brauchen gleich lang über die Bahn, daher bewegen sie sich unter 100 % nahe der Schlaglinie langsamer (bei 75 % etwa ein Sechstel) und über 100 % schneller: Der Schalter darunter behält das Tempo der Konsole. Die Länge oben setzt dieselbe Perspektive fort. 100 % ist die der Konsole.",
          "Die Zeit um jede Note, in der ein Anschlag oder ein Hammer-on sie trifft, für Gitarre, Bass und Schlagzeug (der Gesang hat seine eigene). Original ist das von The Beatles: Rock Band: 100 ms davor und danach. Warriors of Rock gibt 16 ms mehr vor der Note; das von YARG ist enger, 70 ms auf jeder Seite; Weit sind 130 ms. Hammer-ons behalten ihren zusätzlichen Spielraum nach dem Fenster (HOPO-Toleranz, unten). Außer bei Original sind die Punkte nicht mit denen der Konsole vergleichbar.",
          "Wie in Clone Hero: Lässt du den Bund einer langen Note los, geht sie so lange weiter, als hieltest du ihn noch. Lass einen Moment früher los, um die nächste Note zu erreichen, oder hebe einen Finger kurz an, und der Sustain bricht nicht ab; drückst du den Bund darin wieder, geht er weiter; endet die Note darin, zählt sie als bis zum Ende gehalten. Währenddessen punktet die Note weiter, als würde sie gehalten. Aus (0), wie auf der Konsole, endet ein Sustain, sobald du loslässt.",
          "Schlägst du mit den falschen Bünden an, während eine Note im Trefferfenster ist, wartet das Spiel so lange, bis du sie korrigierst, bevor es einen Überanschlag zählt; korrigierst du rechtzeitig, triffst du die Note. 60 ms sind die der Konsole; YARG nutzt 50.",
          "Ein Hammer-on oder Pull-off kann noch so lange nach dem Schließen des Trefferfensters gespielt werden, erst dann gilt die Note als verfehlt. 60 ms sind die der Konsole; 0 schließt HOPOs mit dem Fenster.",
          "Das eigene Autoplay von The Beatles: Rock Band, das seine Tutorials nutzen: Jede Note eines Instruments wird von selbst getroffen, und die Phrasen des Gesangs werden gesungen. Keine: wie auf der Konsole. Die anderen Instrumente: jeder Spieler der Band außer Spieler 1 (dem ersten der Band), damit du deinen Part mit der restlichen Band spielst; sie treten der Band weiterhin mit ihren Controllern bei. Alle: jeder Spieler, du auch, um einem Song zuzusehen. Gilt beim Start jedes Songs. So erzielte Punkte können als deine gespeichert werden.",
          "Wie stark die Kameraeinstellungen unscharf machen, was außerhalb des Fokus liegt. 100 % ist die Stärke der Konsole: Die meisten Einstellungen machen den Hintergrund ganz unscharf, ein Drittel auch das Motiv ein wenig. 75, 50 und 25 % mischen weniger vom unscharfen Bild bei; der Fokus bleibt, wo die Einstellung ihn setzt.",
      },
      .choice_values = {{{}, {}, {}, {"Original (-100 / +100 ms)", "Warriors of Rock (-116 / +100 ms)", "YARG (-70 / +70 ms)", "Weit (-130 / +130 ms)"}, {"Aus"}, {}, {}, {"Keine", "Die anderen Instrumente", "Alle"}, {}}},
      .dlc_where = "Das Spiel zeigt die Songs mit denen der Disc in der Songliste von Quickplay.",
      .keyboard_tap_title = "Anschlag beim Drücken eines Bunds",
      .keyboard_tap_hint = "Jede Bundtaste schlägt an, wenn du sie drückst; Bünde, die du innerhalb von 20 ms drückst, sind ein Akkord, ein Anschlag.",
      .part_instrument = "Gitarre",
      .part_vocals = "Gesang",
      .gh3_layout_tip = "Spielweise (jeder Controller seine eigene): Controller, wie in Guitar Hero III: Im Song spielt das Spiel ihn mit seinem eigenen Controller-Code für eine Gitarre (dem von Harmonix aus seinen Guitar-Hero-Spielen): ein gedrückter Bund spielt, ein losgelassener nie. Seine Tasten im Song sind eigene, getrennt von denen der Menüs: Im Song die Bünde, Beatlemania und der Whammy-Hebel, jeweils auf bis zu zwei Tasten (LT, LB, RB, RT und A, Back oder das Steuerkreuz, beide Sticks; ein Whammy-Hebel auf einer Taste ist ganz oder gar nicht); Navigation, die Menüs und das Pausenmenü. Gitarre, wie eine Xbox-360-Gitarre: Bünde auf A, B, Y, X und LB, Anschlag auf dem Steuerkreuz, der Whammy-Hebel auf dem rechten Stick: für eine Gitarre, die Windows als Controller sieht (über einen Adapter).",
      .gh3_keyboard_tip = "Spielweise: Controller, wie in Guitar Hero III: Im Song spielt das Spiel die Tastatur mit seinem eigenen Controller-Code für eine Gitarre: eine gedrückte Bundtaste spielt, es gibt keinen Anschlag (die Pfeiltasten tun im Song nichts). Die Menüs behalten ihre Tasten. Gitarre, wie eine Xbox-360-Gitarre: die Pfeiltasten schlagen an.",
      .song_star = "Beatlemania",
  };
  static const GameTexts kFrench{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "Le halo autour des lumières et des surfaces claires.",
          "Profondeur de champ", "L'arrière-plan flou dans certains plans de caméra.",
          "Looks de couleur", "Les looks noir et blanc, sépia, négatif et teintés des salles.",
          "Grain de film", "Le grain sur l'image.",
          "Traînées", "Des images fantômes derrière ce qui bouge, dans certains looks.",
          "Cadence de film", "Certains looks ne rafraîchissent la scène que 30 fois par seconde.",
          "Bandes noires dans les menus", "En ultra-large : les menus en 16:9, noir sur les côtés ; les chansons remplissent l'écran.",
          "Votre voix dans les haut-parleurs", "Le jeu renvoie la voix du chanteur, comme sur la console.",
          "Notes à la vitesse de la console", "Les notes arrivent à la ligne de frappe aussi vite qu'à 100 %.",
          "Sans limite de grattage", "Chaque grattage compte, aussi vite que vous grattiez.",
          "Front-end infini", "Les HOPO frettés en avance comptent dès qu'ils entrent dans la fenêtre.",
          "Verrou de hammer-on", "Une mauvaise frette dans la fenêtre d'un HOPO oblige à le gratter.",
          "Le grattage dans le vide garde le sustain", "Gratter pendant une note longue ne la termine pas.",
          "HOPO sur les accords", "Les accords rapprochés peuvent aussi se jouer en hammer-on.",
          "Passer les vidéos d'intro", "Les logos s'arrêtent une fois chargé ; pas de film d'intro.",
      },
      .toggle_help = {
          "Le halo de lumière autour des projecteurs de la scène et des surfaces les plus claires. Désactivé, l'image est plus nette et plus plate.",
          "Rend l'arrière-plan flou dans certains plans, comme l'objectif d'une caméra. Désactivé, tout reste net.",
          "Les looks entre lesquels les salles alternent pendant une chanson : noir et blanc, sépia, négatif photo, photocopie, couleurs postérisées, teintes et contraste renforcé. Désactivé, la scène garde ses propres couleurs : le Ed Sullivan Show en couleur aussi, et les fondus au noir ou au blanc à la fin d'une chanson disparaissent avec eux.",
          "Un grain fin sur l'image, comme sur un film ou une vieille vidéo.",
          "Certains looks laissent des copies qui s'estompent derrière ce qui bouge, comme une vieille caméra vidéo. Désactivé, il n'y a pas de traînées.",
          "Certains looks montrent la scène comme un film : son image ne change que 30 fois par seconde, tandis que la piste de notes et l'interface restent fluides. Désactivé, la scène bouge à la cadence complète ; elle est alors dessinée à chaque image, plus de travail pour le processeur et la carte graphique.",
          "Avec un format d'image plus large que 16:9, les menus, les écrans de chargement et les vidéos, faits pour le 16:9, sont affichés avec des bandes noires sur les côtés. Dès l'intro d'une chanson, la scène remplit tout l'écran. Désactivé, les menus remplissent aussi l'écran ; leurs images, faites pour le 16:9, s'arrêtent avant les bords.",
          "The Beatles: Rock Band fait entendre ce que capte le micro dans le son du jeu, comme sur la console. Avec des haut-parleurs, un micro sensible peut s'entendre lui-même et siffler (larsen) : désactivez cette option, ou baissez le Gain du micro (Commandes). Le chant et le score ne changent pas.",
          "Avec une perspective autre que 100 %, les notes mettent le même temps à parcourir la piste : elles arrivent donc à la ligne de frappe plus lentement sous 100 % (environ un sixième de moins à 75 %) et plus vite au-dessus. Activé, le temps sur la piste change avec la perspective pour qu'elles y arrivent à la vitesse de la console : sous 100 % chaque note reste visible moins longtemps (en Expert 1,01 s au lieu de 1,2 à 75 % ; une piste plus longue le rend), au-dessus de 100 % plus longtemps. L'Hyperspeed du jeu s'ajoute comme d'habitude. Désactivé, les temps de la console.",
          "Sur la console, un grattage à moins de 52 ms du précédent est ignoré : le jeu lit donc au plus environ 19 grattages par seconde (15 à 60 FPS, où les images l'arrondissent à 67 ms), et le grattage alterné rapide perd des notes. Activé, chaque grattage compte. Un rebond de la barre de grattage qui ne touche rien est toujours pardonné, comme sur la console ; un rebond qui tombe sur une note compte comme un grattage. Désactivé, comme sur la console.",
          "Comme dans Clone Hero et YARG : tenez la frette d'un hammer-on ou d'un pull-off avant qu'il n'atteigne la ligne de frappe et il compte dès qu'il entre dans la fenêtre de frappe, sans la presser à nouveau au bon moment. Les règles du jeu restent : la note précédente doit avoir été touchée, et après une note ratée ou un grattage dans le vide, le HOPO suivant doit être gratté. Désactivé, comme sur la console, la frette doit être pressée pendant que la note est dans la fenêtre.",
          "L'anti-ghosting de The Beatles: Rock Band : presser une frette qui n'est pas celle du HOPO pendant qu'il est dans la fenêtre de frappe verrouille son hammer-on, et la note doit alors être grattée. Activé, comme sur la console. Désactivé, une mauvaise frette ne le verrouille jamais, comme YARG sans anti-ghosting.",
          "Sur la console, un grattage dans le vide (sans note à toucher) pendant une note longue la termine, et vous perdez ses points restants. Activé, la note longue continue ; le grattage dans le vide casse quand même votre série. Guitare et basse. Désactivé, comme sur la console.",
          "L'option des développeurs chord_hopos, restée dans le jeu : toute note assez proche de la précédente (le seuil de HOPO du morceau) dont les frettes diffèrent est un HOPO, accords compris. Elle s'applique au chargement du morceau. Désactivé, comme sur la console : seules les notes simples qui ne partagent aucune frette avec la précédente.",
          "À chaque démarrage, le jeu montre ses logos pendant qu'il charge, puis son film d'intro. Activée, les logos s'arrêtent dès que le jeu est chargé et le film d'intro n'est pas joué : l'écran titre arrive aussitôt.",
      },
      .choices = {
          "Taille de la piste", "La taille de la piste de notes quand vous jouez seul.",
          "Longueur de la piste", "Les notes vues plus tôt, venant de plus loin.",
          "Perspective de la piste", "L'inclinaison de la piste : plus plate ou plus raide.",
          "Fenêtre de frappe", "À quel point une note peut être touchée tôt ou tard.",
          "Tolérance de sustain", "Combien de temps une note longue pardonne de lâcher sa frette.",
          "Tolérance de grattage", "Combien de temps un grattage attend les bonnes frettes.",
          "Tolérance de HOPO", "Combien de temps après la fenêtre un HOPO peut encore être joué.",
          "Jeu automatique", "Les instruments que le jeu joue tout seul.",
          "Intensité de la profondeur de champ", "À quel point l'arrière-plan est flou.",
      },
      .choice_help = {
          "Réduit ou agrandit la piste de notes quand vous jouez seul, ancrée à la ligne de frappe. À 80 %, on voit davantage la scène autour. 100 % est la taille de la console ; à deux joueurs ou plus, les tailles du jeu restent.",
          "Montre chaque note d'autant plus tôt, comme dans Clone Hero : la piste de la console se prolonge au-delà de son bout lointain dans sa propre perspective, elle devient donc un peu plus haute et les notes en plus viennent de plus loin, tandis que chaque note arrive à la ligne de frappe à la même vitesse. En Expert, une note apparaît normalement 1,2 s avant que vous la jouiez ; à 150 %, 1,8 s. Le timing pour toucher les notes ne change pas. S'applique à tous les joueurs ; elle s'arrête là où finissent les couloirs de la piste : 150 % à un joueur, 131 % à deux, 109 % à trois. 100 % est la piste de la console.",
          "La perspective de la piste, comme si la caméra regardait de plus loin (sous 100 % : le bout lointain plus large et ses notes plus grandes, plus de piste facile à lire) ou de plus près (au-dessus de 100 % : le bout lointain plus étroit et plus tassé) ; la ligne de frappe reste à sa place, aussi large. Les notes mettent le même temps à parcourir la piste : sous 100 % elles avancent donc plus lentement près de la ligne de frappe (environ un sixième de moins à 75 %), et plus vite au-dessus de 100 % ; l'interrupteur dessous garde la vitesse de la console. La longueur ci-dessus prolonge la même perspective. 100 % est celle de la console.",
          "Le temps autour de chaque note pendant lequel un grattage ou un hammer-on la touche, pour la guitare, la basse et la batterie (le chant a le sien). Originale est celle de The Beatles: Rock Band : 100 ms avant et après. Warriors of Rock donne 16 ms de plus avant la note ; celle de YARG est plus étroite, 70 ms de chaque côté ; Large fait 130 ms. Les hammer-ons gardent leur marge en plus après la fenêtre (Tolérance de HOPO, ci-dessous). Hors Originale, les scores ne sont pas comparables à ceux de la console.",
          "Comme dans Clone Hero : quand vous lâchez la frette d'une note longue, la note continue aussi longtemps que si vous la teniez encore. Lâchez un instant plus tôt pour atteindre la note suivante, ou levez un doigt un instant, et le sustain n'est pas perdu ; pressez de nouveau la frette pendant ce temps et il continue ; si la note se termine pendant ce temps, elle compte comme tenue jusqu'au bout. Pendant ce temps, la note continue de rapporter des points. Désactivée (0), comme sur la console, un sustain se termine dès que vous lâchez.",
          "Si vous grattez avec les mauvaises frettes pendant qu'une note est dans la fenêtre de frappe, le jeu attend ce temps que vous les corrigiez avant de compter un grattage dans le vide ; corrigées à temps, la note est touchée. 60 ms est la valeur de la console ; YARG utilise 50.",
          "Un hammer-on ou un pull-off peut encore être joué ce temps après la fermeture de la fenêtre de frappe, et la note n'est ratée qu'ensuite. 60 ms est la valeur de la console ; 0 ferme les HOPO avec la fenêtre.",
          "Le jeu automatique de The Beatles: Rock Band, celui de ses tutoriels : chaque note d'un instrument est touchée toute seule, et les phrases du chant sont chantées. Aucun : comme sur la console. Les autres instruments : chaque joueur du groupe sauf le joueur 1 (le premier du groupe), pour jouer votre partie avec le reste du groupe à côté ; ils rejoignent toujours le groupe avec leurs manettes. Tous : chaque joueur, vous aussi, pour regarder un morceau. S'applique au début de chaque morceau. Les scores faits ainsi peuvent être enregistrés comme les vôtres.",
          "La force avec laquelle les plans de caméra rendent flou ce qui est hors du point. 100 % est celle de la console : la plupart des plans floutent entièrement l'arrière-plan, et un tiers d'entre eux aussi un peu le sujet. 75, 50 et 25 % mélangent moins d'image floue ; la mise au point reste là où le plan la place.",
      },
      .choice_values = {{{}, {}, {}, {"Originale (-100 / +100 ms)", "Warriors of Rock (-116 / +100 ms)", "YARG (-70 / +70 ms)", "Large (-130 / +130 ms)"}, {"Désactivée"}, {}, {}, {"Aucun", "Les autres instruments", "Tous"}, {}}},
      .dlc_where = "Le jeu affiche les chansons avec celles du disque dans la liste de Quickplay.",
      .keyboard_tap_title = "Gratter en appuyant sur une frette",
      .keyboard_tap_hint = "Chaque touche de frette gratte quand vous l'appuyez ; des frettes appuyées à moins de 20 ms d'écart forment un accord, un seul grattage.",
      .part_instrument = "Guitare",
      .part_vocals = "Chant",
      .gh3_layout_tip = "Style de jeu (chaque manette le sien) : Manette, comme dans Guitar Hero III : en morceau le jeu la joue avec son propre code de manette pour une guitare (celui d'Harmonix, de ses Guitar Hero) : appuyer sur une frette joue, en relâcher une jamais. Ses boutons en morceau sont les siens, à part de ceux des menus : Dans un morceau, les frettes, Beatlemania et le levier de vibrato, chacun sur jusqu'à deux boutons (LT, LB, RB, RT et A, Back ou la croix, l'un ou l'autre stick ; un levier de vibrato sur un bouton est tout ou rien) ; Navigation, les menus et le menu de pause. Guitare, comme une guitare Xbox 360 : frettes sur A, B, Y, X et LB, grattage sur la croix, le levier de vibrato sur le stick droit : pour une guitare que Windows voit comme une manette (par un adaptateur).",
      .gh3_keyboard_tip = "Style de jeu : Manette, comme dans Guitar Hero III : en morceau le jeu joue le clavier avec son propre code de manette pour une guitare : appuyer sur une touche de frette joue, il n'y a pas de grattage (les flèches ne font rien en morceau). Les menus gardent leurs touches. Guitare, comme une guitare Xbox 360 : les flèches grattent.",
      .song_star = "Beatlemania",
  };
  static const GameTexts kSpanish{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "El resplandor alrededor de las luces y las superficies brillantes.",
          "Profundidad de campo", "El fondo desenfocado en algunas tomas de cámara.",
          "Estilos de color", "Los estilos en blanco y negro, sepia, negativo y con tintes de los escenarios.",
          "Grano de película", "El grano sobre la imagen.",
          "Estelas", "Imágenes fantasma detrás de lo que se mueve, en algunos estilos.",
          "Cuadros de película", "Algunos estilos actualizan el escenario solo 30 veces por segundo.",
          "Barras negras en los menús", "En ultrawide: los menús en 16:9, negro a los lados; las canciones llenan la pantalla.",
          "Tu voz en los altavoces", "El juego reproduce la voz del cantante, como en la consola.",
          "Notas a la velocidad de la consola", "Las notas llegan a la línea de golpe tan rápido como al 100 %.",
          "Sin límite de rasgueo", "Cuenta cada rasgueo, por rápido que rasguees.",
          "Front-end infinito", "Los HOPOs presionados antes cuentan al entrar en la ventana.",
          "Bloqueo de hammer-on", "Un traste equivocado en la ventana de un HOPO obliga a rasguearlo.",
          "Rasguear de más no corta el sustain", "Rasguear durante una nota larga no la termina.",
          "HOPOs en acordes", "Los acordes cercanos también se pueden tocar con hammer-on.",
          "Saltar los videos de introducción", "Los logos terminan al cargar; sin película de intro.",
      },
      .toggle_help = {
          "El halo de luz alrededor de las luces del escenario y de las superficies más brillantes. Desactivado, la imagen es más nítida y más plana.",
          "Desenfoca el fondo en algunas tomas, como lo hace el lente de una cámara. Desactivado, todo queda nítido.",
          "Los estilos entre los que cambian los escenarios durante una canción: blanco y negro, sepia, negativo, fotocopia, colores posterizados, tintes y más contraste. Desactivado, la escena conserva sus propios colores: también el show de Ed Sullivan en color, y con ellos se van los fundidos a negro o a blanco al final de una canción.",
          "Un grano fino sobre la imagen, como en una película o un video antiguo.",
          "Algunos estilos dejan copias que se desvanecen detrás de lo que se mueve, como una cámara de video antigua. Desactivado, no hay estelas.",
          "Algunos estilos muestran el escenario como una película: su imagen cambia solo 30 veces por segundo mientras la autopista de notas y el HUD siguen fluidos. Desactivado, el escenario se mueve a la tasa de cuadros completa; se dibuja entonces en cada cuadro, más trabajo para el procesador y la tarjeta gráfica.",
          "Con un formato de imagen más ancho que 16:9, los menús, las pantallas de carga y los videos, hechos para 16:9, se muestran con barras negras a los lados. Desde la intro de una canción el escenario llena toda la pantalla. Desactivado, los menús también llenan la pantalla; su arte, hecho para 16:9, termina antes de los bordes.",
          "The Beatles: Rock Band reproduce lo que oye el micrófono en el sonido del juego, como en la consola. Con altavoces, un micrófono sensible puede oírse a sí mismo y pitar (acople): desactiva esto, o baja la Ganancia del micrófono (Controles). El canto y la puntuación no cambian.",
          "Con una perspectiva distinta de 100 % las notas tardan lo mismo en recorrer el highway, así que llegan a la línea de golpe más lento bajo 100 % (cerca de una sexta parte menos al 75 %) y más rápido sobre 100 %. Activado, el tiempo en el highway cambia con la perspectiva para que lleguen a la velocidad de la consola: bajo 100 % cada nota se ve menos tiempo (en Experto 1,01 s en vez de 1,2 al 75 %; un highway más largo lo devuelve), sobre 100 % más tiempo. El Hyperspeed del juego funciona encima como siempre. Desactivado, los tiempos de la consola.",
          "En la consola, un rasgueo a menos de 52 ms del anterior se descarta: el juego lee como mucho unos 19 rasgueos por segundo (15 a 60 FPS, donde los cuadros lo redondean a 67 ms), y el rasgueo alternado rápido pierde notas. Activado, cuenta cada rasgueo. Un rebote de la barra que no toca nada se sigue perdonando, como en la consola; uno que cae en una nota cuenta como rasgueo. Desactivado, como en la consola.",
          "Como en Clone Hero y YARG: mantén el traste de un hammer-on o pull-off antes de que llegue a la línea de golpe y cuenta en cuanto entra en la ventana de acierto, sin volver a presionarlo en el momento justo. Las reglas del juego se mantienen: la nota anterior debe haberse acertado, y tras fallar o rasguear de más, el siguiente HOPO hay que rasguearlo. Desactivado, como en la consola, el traste debe presionarse mientras la nota está dentro de la ventana.",
          "El anti-ghosting de The Beatles: Rock Band: presionar un traste que no es el del HOPO mientras está dentro de la ventana de acierto bloquea su hammer-on, y la nota hay que rasguearla. Activado, como en la consola. Desactivado, un traste equivocado nunca lo bloquea, como YARG sin anti-ghosting.",
          "En la consola, rasguear de más (un rasgueo sin nota que acertar) mientras sostienes una nota larga la termina, y pierdes sus puntos restantes. Activado, la nota larga sigue; el rasgueo de más igual rompe tu racha. Guitarra y bajo. Desactivado, como en la consola.",
          "La opción de los desarrolladores chord_hopos, que quedó en el juego: cualquier nota lo bastante cerca de la anterior (el umbral de HOPO de la canción) cuyos trastes sean distintos es un HOPO, acordes incluidos. Se aplica al cargar la canción. Desactivado, como en la consola: solo notas sueltas que no comparten traste con la anterior.",
          "En cada inicio el juego muestra sus logos mientras carga y después su película de introducción. Activado, los logos terminan en cuanto el juego cargó y la película de introducción no se reproduce: la pantalla de título llega enseguida.",
      },
      .choices = {
          "Escala del highway", "El tamaño del highway de notas cuando tocas solo.",
          "Largo del highway", "Las notas se ven antes, desde más lejos.",
          "Perspectiva del highway", "Qué tan inclinado se ve el highway: más plano o más empinado.",
          "Ventana de acierto", "Qué tan antes o después se puede acertar una nota.",
          "Tolerancia de sustain", "Cuánto perdona una nota larga que sueltes su traste.",
          "Tolerancia de rasgueo", "Cuánto espera un rasgueo los trastes correctos.",
          "Tolerancia de HOPO", "Cuánto después de la ventana se puede tocar un HOPO.",
          "Autoplay", "Instrumentos que el juego toca solo.",
          "Intensidad de la profundidad de campo", "Qué tanto se desenfoca el fondo.",
      },
      .choice_help = {
          "Hace el highway de notas más pequeño o más grande cuando tocas solo, anclado en la línea de golpe. Al 80 % se ve más del escenario alrededor. 100 % es el tamaño de la consola; con dos o más jugadores se quedan los tamaños del juego.",
          "Muestra cada nota así de antes, como en Clone Hero: el highway de la consola continúa más allá de su extremo lejano en su propia perspectiva, así que se hace un poco más alto y las notas de más vienen desde más lejos, mientras cada nota llega a la línea de golpe a la misma velocidad. En Experto una nota aparece normalmente 1,2 s antes de tocarla; al 150 %, 1,8 s. El momento para acertar las notas no cambia. Vale para todos los jugadores; llega hasta donde terminan los carriles del highway: 150 % con un jugador, 131 % con dos, 109 % con tres. 100 % es el highway de la consola.",
          "La perspectiva del highway, como si la cámara mirara desde más lejos (bajo 100 %: el extremo lejano más ancho y sus notas más grandes, se lee más del highway) o desde más cerca (sobre 100 %: el extremo lejano más angosto y más comprimido); la línea de golpe se queda en su lugar, igual de ancha. Las notas tardan lo mismo en recorrer el highway, así que bajo 100 % se mueven más lento cerca de la línea de golpe (cerca de una sexta parte menos al 75 %) y sobre 100 % más rápido: el interruptor de abajo mantiene la velocidad de la consola. El largo de arriba continúa la misma perspectiva. 100 % es la de la consola.",
          "El tiempo alrededor de cada nota en el que un rasgueo o un hammer-on la acierta, para guitarra, bajo y batería (la voz tiene la suya). Original es la de The Beatles: Rock Band: 100 ms antes y después. Warriors of Rock da 16 ms más antes de la nota; la de YARG es más estrecha, 70 ms de cada lado; Amplia es de 130 ms. Los hammer-ons conservan su margen extra después de la ventana (Tolerancia de HOPO, abajo). Fuera de Original, los puntajes no son comparables con los de la consola.",
          "Como en Clone Hero: al soltar el traste de una nota larga, la nota sigue este tiempo como si lo mantuvieras. Suelta un momento antes para llegar a la siguiente nota, o levanta un dedo un instante, y el sustain no se pierde; presiona el traste de nuevo dentro de ese tiempo y sigue; si la nota termina dentro de ese tiempo, cuenta como sostenida hasta el final. Mientras perdona, la nota sigue sumando puntos. Desactivada (0), como en la consola, un sustain termina en cuanto sueltas.",
          "Si rasgueas con los trastes equivocados mientras una nota está dentro de la ventana de acierto, el juego espera este tiempo a que los corrijas antes de contar un rasgueo de más; si los corriges a tiempo, aciertas la nota. 60 ms es el de la consola; YARG usa 50.",
          "Un hammer-on o pull-off se puede tocar todavía este tiempo después de que cierra la ventana de acierto, y solo entonces la nota cuenta como fallada. 60 ms es el de la consola; 0 cierra los HOPOs con la ventana.",
          "El autoplay propio de The Beatles: Rock Band, el que usan sus tutoriales: cada nota de un instrumento se acierta sola, y las frases de la voz se cantan. Nadie: como en la consola. Los demás instrumentos: cada jugador de la banda menos el jugador 1 (el primero de la banda), para que toques tu parte con el resto de la banda a tu lado; los demás se siguen uniendo a la banda con sus controles. Todos: cada jugador, tú también, para ver una canción. Se aplica al empezar cada canción. Los puntajes hechos así pueden guardarse como tuyos.",
          "Qué tanto desenfocan las tomas de cámara lo que queda fuera de foco. 100 % es la de la consola: la mayoría de las tomas desenfocan el fondo por completo, y un tercio de ellas también un poco al sujeto. 75, 50 y 25 % mezclan menos de la imagen desenfocada; el foco se queda donde la toma lo pone.",
      },
      .choice_values = {{{}, {}, {}, {"Original (-100 / +100 ms)", "Warriors of Rock (-116 / +100 ms)", "YARG (-70 / +70 ms)", "Amplia (-130 / +130 ms)"}, {"Desactivada"}, {}, {}, {"Nadie", "Los demás instrumentos", "Todos"}, {}}},
      .dlc_where = "El juego muestra las canciones junto a las del disco en la lista de canciones de Quickplay.",
      .keyboard_tap_title = "Rasguear al pulsar un traste",
      .keyboard_tap_hint = "Cada tecla de traste rasguea al pulsarla; los trastes pulsados con menos de 20 ms de diferencia son un acorde, un rasgueo.",
      .part_instrument = "Guitarra",
      .part_vocals = "Voz",
      .gh3_layout_tip = "Estilo de juego (cada control el suyo): Control, como en Guitar Hero III: en una canción el juego lo toca con su propio código de control para una guitarra (el de Harmonix, de sus Guitar Hero): presionar un traste toca, soltarlo nunca. Sus botones en una canción son propios, aparte de los de los menús: En canción, los trastes, Beatlemania y el whammy, cada uno en hasta dos botones (LT, LB, RB, RT y A, Back o la cruceta, cualquier stick; un whammy en un botón es todo o nada); Navegación, los menús y el menú de pausa. Guitarra, como una de Xbox 360: trastes en A, B, Y, X y LB, rasgueo con la cruceta, el whammy en el stick derecho: para una guitarra que Windows ve como control (por un adaptador).",
      .gh3_keyboard_tip = "Estilo de juego: Control, como en Guitar Hero III: en una canción el juego toca el teclado con su propio código de control para una guitarra: presionar una tecla de traste toca y no hay rasgueo (las flechas no hacen nada en una canción). Los menús conservan sus teclas. Guitarra, como una de Xbox 360: las flechas rasguean.",
      .song_star = "Beatlemania",
  };
  static const GameTexts kItalian{
      .welcome_title = nullptr,
      .welcome_text = nullptr,
      .toggles = {
          "Bloom", "Il bagliore attorno alle luci e alle superfici chiare.",
          "Profondità di campo", "Lo sfondo sfocato in alcune inquadrature.",
          "Look di colore", "I look in bianco e nero, seppia, negativo e colorati dei locali.",
          "Grana della pellicola", "La grana sull'immagine.",
          "Scie", "Immagini fantasma dietro ciò che si muove, in alcuni look.",
          "Fotogrammi da pellicola", "Alcuni look aggiornano il palco solo 30 volte al secondo.",
          "Bande nere nei menu", "In ultrawide: i menu in 16:9, nero ai lati; le canzoni riempiono lo schermo.",
          "La tua voce negli altoparlanti", "Il gioco riproduce la voce del cantante, come su console.",
          "Note alla velocità della console", "Le note arrivano alla linea di battuta veloci come al 100 %.",
          "Nessun limite di plettrata", "Ogni plettrata conta, per quanto veloce.",
          "Front-end infinito", "Gli HOPO premuti in anticipo contano quando entrano nella finestra.",
          "Blocco dell'hammer-on", "Un tasto sbagliato nella finestra di un HOPO obbliga a plettrarlo.",
          "La plettrata a vuoto mantiene il sustain", "Plettrare durante una nota lunga non la termina.",
          "HOPO sugli accordi", "Anche gli accordi ravvicinati si possono suonare in hammer-on.",
          "Salta i video introduttivi", "I loghi finiscono a caricamento finito; niente filmato.",
      },
      .toggle_help = {
          "L'alone di luce attorno alle luci del palco e alle superfici più chiare. Disattivato, l'immagine è più nitida e più piatta.",
          "Sfoca lo sfondo in alcune inquadrature, come l'obiettivo di una telecamera. Disattivato, tutto resta nitido.",
          "I look tra cui i locali passano durante una canzone: bianco e nero, seppia, negativo fotografico, fotocopia, colori posterizzati, tinte e contrasto più forte. Disattivato, la scena mantiene i propri colori: anche l'Ed Sullivan Show a colori, e le dissolvenze al nero o al bianco alla fine di una canzone spariscono con essi.",
          "Una grana fine sull'immagine, come su una pellicola o un vecchio video.",
          "Alcuni look lasciano copie che sfumano dietro ciò che si muove, come una vecchia videocamera. Disattivato, non ci sono scie.",
          "Alcuni look mostrano il palco come una pellicola: la sua immagine cambia solo 30 volte al secondo mentre la corsia delle note e l'HUD restano fluidi. Disattivato, il palco si muove al frame rate pieno; viene allora disegnato in ogni fotogramma, più lavoro per il processore e la scheda grafica.",
          "Con un formato d'immagine più largo di 16:9, i menu, le schermate di caricamento e i video, fatti per il 16:9, sono mostrati con bande nere ai lati. Dall'intro di una canzone il palco riempie tutto lo schermo. Disattivato, anche i menu riempiono lo schermo; la loro grafica, fatta per il 16:9, finisce prima dei bordi.",
          "The Beatles: Rock Band riproduce ciò che sente il microfono nel suono del gioco, come su console. Con gli altoparlanti un microfono sensibile può sentire sé stesso e fischiare (larsen): disattiva questa opzione, oppure abbassa il Guadagno del microfono (Controlli). Il canto e il punteggio non cambiano.",
          "Con una prospettiva diversa dal 100 % le note impiegano lo stesso tempo a percorrere la pista, quindi arrivano alla linea di battuta più lente sotto il 100 % (circa un sesto in meno al 75 %) e più veloci sopra. Attivato, il tempo sulla pista cambia con la prospettiva perché vi arrivino alla velocità della console: sotto il 100 % ogni nota resta visibile meno a lungo (in Esperto 1,01 s invece di 1,2 al 75 %; una pista più lunga lo restituisce), sopra il 100 % più a lungo. L'Hyperspeed del gioco si aggiunge come sempre. Disattivato, i tempi della console.",
          "Sulla console una plettrata entro 52 ms dalla precedente viene scartata: il gioco legge al massimo circa 19 plettrate al secondo (15 a 60 FPS, dove i fotogrammi lo arrotondano a 67 ms), e la plettrata alternata veloce perde note. Attivato, ogni plettrata conta. Un rimbalzo della barra che non colpisce nulla resta perdonato, come sulla console; uno che cade su una nota conta come plettrata. Disattivato, come sulla console.",
          "Come in Clone Hero e YARG: tieni il tasto di un hammer-on o pull-off prima che arrivi alla linea di battuta e conta appena entra nella finestra di colpo, senza premerlo di nuovo al momento giusto. Le regole del gioco restano: la nota prima deve essere stata colpita, e dopo un errore o una plettrata a vuoto il prossimo HOPO va plettrato. Disattivato, come sulla console, il tasto va premuto mentre la nota è nella finestra.",
          "L'anti-ghosting di The Beatles: Rock Band: premere un tasto che non è quello dell'HOPO mentre è nella finestra di colpo blocca il suo hammer-on, e la nota va allora plettrata. Attivato, come sulla console. Disattivato, un tasto sbagliato non lo blocca mai, come YARG senza anti-ghosting.",
          "Sulla console una plettrata a vuoto (senza nota da colpire) mentre tieni una nota lunga la termina, e perdi i suoi punti restanti. Attivato, la nota lunga continua; la plettrata a vuoto interrompe comunque la serie. Chitarra e basso. Disattivato, come sulla console.",
          "L'opzione degli sviluppatori chord_hopos, rimasta nel gioco: ogni nota abbastanza vicina alla precedente (la soglia HOPO della canzone) con tasti diversi è un HOPO, accordi compresi. Si applica al caricamento della canzone. Disattivato, come sulla console: solo note singole che non condividono tasti con la precedente.",
          "A ogni avvio il gioco mostra i suoi loghi mentre carica e poi il suo filmato introduttivo. Attivato, i loghi finiscono appena il gioco è caricato e il filmato introduttivo non viene riprodotto: la schermata del titolo arriva subito.",
      },
      .choices = {
          "Dimensione della pista", "La dimensione della pista delle note quando suoni da solo.",
          "Lunghezza della pista", "Le note viste prima, da più lontano.",
          "Prospettiva della pista", "Quanto è inclinata la pista: più piatta o più ripida.",
          "Finestra di colpo", "Quanto in anticipo o in ritardo si può colpire una nota.",
          "Tolleranza del sustain", "Quanto una nota lunga perdona il rilascio del suo tasto.",
          "Tolleranza della plettrata", "Quanto una plettrata aspetta i tasti giusti.",
          "Tolleranza degli HOPO", "Quanto dopo la finestra si può ancora suonare un HOPO.",
          "Autoplay", "Gli strumenti che il gioco suona da solo.",
          "Intensità della profondità di campo", "Quanto viene sfocato lo sfondo.",
      },
      .choice_help = {
          "Rende la pista delle note più piccola o più grande quando suoni da solo, ancorata alla linea di battuta. All'80 % si vede più palco intorno. 100 % è la dimensione della console; con due o più giocatori restano le dimensioni del gioco.",
          "Mostra ogni nota altrettanto prima, come in Clone Hero: la pista della console prosegue oltre la sua estremità lontana nella sua stessa prospettiva, quindi diventa un po' più alta e le note in più arrivano da più lontano, mentre ogni nota arriva alla linea di battuta alla stessa velocità. In Esperto una nota appare normalmente 1,2 s prima di suonarla; al 150 %, 1,8 s. Il tempo per colpire le note non cambia. Vale per tutti i giocatori; arriva fin dove finiscono le corsie della pista: 150 % con un giocatore, 131 % con due, 109 % con tre. 100 % è la pista della console.",
          "La prospettiva della pista, come se la telecamera guardasse da più lontano (sotto il 100 %: l'estremità lontana più larga e le sue note più grandi, si legge più pista) o da più vicino (sopra il 100 %: l'estremità lontana più stretta e più compressa); la linea di battuta resta al suo posto, larga uguale. Le note impiegano lo stesso tempo a percorrere la pista, quindi sotto il 100 % si muovono più lente vicino alla linea di battuta (circa un sesto in meno al 75 %) e sopra il 100 % più veloci: l'interruttore sotto mantiene la velocità della console. La lunghezza sopra prosegue la stessa prospettiva. 100 % è quella della console.",
          "Il tempo attorno a ogni nota in cui una plettrata o un hammer-on la colpisce, per chitarra, basso e batteria (la voce ha la sua). Originale è quella di The Beatles: Rock Band: 100 ms prima e dopo. Warriors of Rock dà 16 ms in più prima della nota; quella di YARG è più stretta, 70 ms per lato; Ampia è di 130 ms. Gli hammer-on mantengono il loro margine extra dopo la finestra (Tolleranza degli HOPO, sotto). Fuori da Originale, i punteggi non sono confrontabili con quelli della console.",
          "Come in Clone Hero: quando rilasci il tasto di una nota lunga, la nota continua per questo tempo come se lo tenessi ancora. Rilascia un attimo prima per raggiungere la nota successiva, o solleva un dito per un istante, e il sustain non si perde; premi di nuovo il tasto in questo tempo e continua; se la nota finisce in questo tempo, conta come tenuta fino alla fine. Intanto la nota continua a dare punti. Disattivata (0), come sulla console, un sustain finisce appena rilasci.",
          "Se plettri con i tasti sbagliati mentre una nota è nella finestra di colpo, il gioco aspetta questo tempo che li correggi prima di contare una plettrata a vuoto; correggendoli in tempo colpisci la nota. 60 ms è il valore della console; YARG usa 50.",
          "Un hammer-on o un pull-off si può ancora suonare per questo tempo dopo la chiusura della finestra di colpo, e solo allora la nota è mancata. 60 ms è il valore della console; 0 chiude gli HOPO con la finestra.",
          "L'autoplay di The Beatles: Rock Band, quello dei suoi tutorial: ogni nota di uno strumento viene colpita da sola, e le frasi della voce vengono cantate. Nessuno: come sulla console. Gli altri strumenti: ogni giocatore della band tranne il giocatore 1 (il primo della band), per suonare la tua parte con il resto della band accanto; gli altri entrano comunque nella band con i loro controller. Tutti: ogni giocatore, anche tu, per guardare una canzone. Si applica all'inizio di ogni canzone. I punteggi fatti così possono essere salvati come tuoi.",
          "Quanto le inquadrature sfocano ciò che è fuori fuoco. 100 % è quella della console: la maggior parte delle inquadrature sfoca del tutto lo sfondo, e un terzo anche un po' il soggetto. 75, 50 e 25 % mescolano meno immagine sfocata; la messa a fuoco resta dove l'inquadratura la mette.",
      },
      .choice_values = {{{}, {}, {}, {"Originale (-100 / +100 ms)", "Warriors of Rock (-116 / +100 ms)", "YARG (-70 / +70 ms)", "Ampia (-130 / +130 ms)"}, {"Disattivata"}, {}, {}, {"Nessuno", "Gli altri strumenti", "Tutti"}, {}}},
      .dlc_where = "Il gioco mostra i brani insieme a quelli del disco nella scaletta di Quickplay.",
      .keyboard_tap_title = "Plettrata alla pressione di un tasto",
      .keyboard_tap_hint = "Ogni tasto plettra quando lo premi; i tasti premuti entro 20 ms l'uno dall'altro sono un accordo, una plettrata.",
      .part_instrument = "Chitarra",
      .part_vocals = "Voce",
      .gh3_layout_tip = "Stile di gioco (ogni controller il suo): Controller, come in Guitar Hero III: in un brano il gioco lo suona con il proprio codice per controller per una chitarra (quello di Harmonix, dai suoi Guitar Hero): premere un tasto suona, rilasciarlo mai. I suoi pulsanti in un brano sono propri, separati da quelli dei menu: In un brano, i tasti, Beatlemania e la leva del vibrato, ognuno su fino a due pulsanti (LT, LB, RB, RT e A, Back o la croce, una delle levette; una leva del vibrato su un pulsante è tutto o niente); Navigazione, i menu e il menu di pausa. Chitarra, come una per Xbox 360: tasti su A, B, Y, X e LB, plettrata sulla croce, la leva del vibrato sulla levetta destra: per una chitarra che Windows vede come controller (tramite un adattatore).",
      .gh3_keyboard_tip = "Stile di gioco: Controller, come in Guitar Hero III: in un brano il gioco suona la tastiera con il proprio codice per controller per una chitarra: premere un tasto della chitarra suona e non c'è plettrata (le frecce non fanno nulla in un brano). I menu mantengono i loro tasti. Chitarra, come una per Xbox 360: le frecce plettrano.",
      .song_star = "Beatlemania",
  };
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

namespace {

// The frets' colors (GH Warriors of Rock's) and the chips' text colors.
constexpr uint32_t kGreen = 0x3FAE5F;
constexpr uint32_t kRed = 0xD9443A;
constexpr uint32_t kYellow = 0xE8C547;
constexpr uint32_t kBlue = 0x3E82D6;
constexpr uint32_t kOrange = 0xEB8A35;
constexpr uint32_t kGrey = 0x2A2A30;
constexpr uint32_t kOnFret = 0x0E0E10;
constexpr uint32_t kOnGrey = 0xC9C9D0;
constexpr uint32_t kOnBeatlemania = 0x8FD3F5;

// One language's words for the guitar's functions.
struct ControlWords {
  const char* frets;
  const char* strum_group;
  const char* menus;
  const char* green;
  const char* red;
  const char* yellow;
  const char* blue;
  const char* orange;
  const char* strum_up;
  const char* strum_down;
  const char* whammy;
  const char* whammy_chip;
  const char* dpad_up;
  const char* dpad_down;
  const char* right_stick;
};

// The game's guitar (and bass) on the Xbox 360 controller, as a Rock Band guitar sends it (what the game reads from a
// guitar, and from a controller or the keyboard reported as one, src/startup.cpp's gamepad_subtype): the frets on A,
// B, Y, X and LB, strumming on the D-pad, the whammy bar on the right stick, Beatlemania on Back.
std::vector<GameControlGroup> Guitar(const ControlWords& w) {
  return {
      {w.frets,
       {
           {int(Bind::kA), "", kGreen, kOnFret, w.green},
           {int(Bind::kB), "", kRed, kOnFret, w.red},
           {int(Bind::kY), "", kYellow, kOnFret, w.yellow},
           {int(Bind::kX), "", kBlue, kOnFret, w.blue},
           {int(Bind::kLeftShoulder), "", kOrange, kOnFret, w.orange},
       }},
      {w.strum_group,
       {
           {int(Bind::kDpadUp), "\xE2\x86\x91", kGrey, kOnGrey, w.strum_up, w.dpad_up},
           {int(Bind::kDpadDown), "\xE2\x86\x93", kGrey, kOnGrey, w.strum_down, w.dpad_down},
           {int(Bind::kRStickRight), w.whammy_chip, kGrey, kOnGrey, w.whammy, w.right_stick},
           {int(Bind::kBack), "BM", kGrey, kOnBeatlemania, "Beatlemania"},
       }},
      {w.menus,
       {
           {int(Bind::kStart), "START", kGrey, kOnGrey, "Start"},
       }},
  };
}

// One language's words for the drums' functions.
struct DrumWords {
  const char* pads;
  const char* kick_group;
  const char* menus;
  const char* red;
  const char* yellow;
  const char* blue;
  const char* green;
  const char* kick;
  const char* kick_chip;
  const char* dpad_up;
  const char* dpad_down;
};

// The game's drums on the Xbox 360 controller, as a Rock Band kit sends them: the pads on B (red), Y (yellow), X
// (blue) and A (green), the kick pedal on LB, Beatlemania on Back; the menus on the D-pad and Start. One kit: the same
// list for both lane settings (game.h's kHasFourLaneDrums is off).
std::vector<GameControlGroup> Drums(const DrumWords& w) {
  return {
      {w.pads,
       {
           {int(Bind::kB), "", kRed, kOnFret, w.red},
           {int(Bind::kY), "", kYellow, kOnFret, w.yellow},
           {int(Bind::kX), "", kBlue, kOnFret, w.blue},
           {int(Bind::kA), "", kGreen, kOnFret, w.green},
       }},
      {w.kick_group,
       {
           {int(Bind::kLeftShoulder), w.kick_chip, kGrey, kOnGrey, w.kick},
           {int(Bind::kBack), "BM", kGrey, kOnBeatlemania, "Beatlemania"},
       }},
      {w.menus,
       {
           {int(Bind::kDpadUp), "\xE2\x86\x91", kGrey, kOnGrey, w.dpad_up, w.dpad_up},
           {int(Bind::kDpadDown), "\xE2\x86\x93", kGrey, kOnGrey, w.dpad_down, w.dpad_down},
           {int(Bind::kStart), "START", kGrey, kOnGrey, "Start"},
       }},
  };
}

}  // namespace

const std::vector<GameControlGroup>& GameDrumControlsFor(uint32_t language, bool) {
  static const std::vector<GameControlGroup> kEnglish = Drums({
      "Drums \xC2\xB7 Pads", "Drums \xC2\xB7 Kick and Beatlemania", "Menus", "Red pad", "Yellow pad", "Blue pad",
      "Green pad", "Kick pedal", "KICK", "D-pad up", "D-pad down"});
  static const std::vector<GameControlGroup> kGerman = Drums({
      "Schlagzeug \xC2\xB7 Pads", "Schlagzeug \xC2\xB7 Bass und Beatlemania", "Menüs", "Rotes Pad", "Gelbes Pad",
      "Blaues Pad", "Grünes Pad", "Bassdrum-Pedal", "BASS", "Steuerkreuz hoch", "Steuerkreuz runter"});
  static const std::vector<GameControlGroup> kFrench = Drums({
      "Batterie \xC2\xB7 Pads", "Batterie \xC2\xB7 Grosse caisse et Beatlemania", "Menus", "Pad rouge", "Pad jaune",
      "Pad bleu", "Pad vert", "Pédale de grosse caisse", "GC", "Croix haut", "Croix bas"});
  static const std::vector<GameControlGroup> kSpanish = Drums({
      "Batería \xC2\xB7 Pads", "Batería \xC2\xB7 Bombo y Beatlemania", "Menús", "Pad rojo", "Pad amarillo",
      "Pad azul", "Pad verde", "Pedal del bombo", "BOMBO", "Cruceta arriba", "Cruceta abajo"});
  static const std::vector<GameControlGroup> kItalian = Drums({
      "Batteria \xC2\xB7 Pad", "Batteria \xC2\xB7 Cassa e Beatlemania", "Menu", "Pad rosso", "Pad giallo", "Pad blu",
      "Pad verde", "Pedale della cassa", "CASSA", "Croce su", "Croce giù"});
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

const std::vector<GameControlGroup>& GameControlsFor(uint32_t language) {
  static const std::vector<GameControlGroup> kEnglish = Guitar({
      "Guitar \xC2\xB7 Frets", "Guitar \xC2\xB7 Strum and effects", "Menus", "Green fret", "Red fret", "Yellow fret",
      "Blue fret", "Orange fret", "Strum up", "Strum down", "Whammy bar", "WHAM", "D-pad up", "D-pad down",
      "Right stick"});
  static const std::vector<GameControlGroup> kGerman = Guitar({
      "Gitarre \xC2\xB7 Bünde", "Gitarre \xC2\xB7 Anschlag und Effekte", "Menüs", "Grüner Bund", "Roter Bund",
      "Gelber Bund", "Blauer Bund", "Oranger Bund", "Anschlag hoch", "Anschlag runter", "Whammy-Hebel", "WHAM",
      "Steuerkreuz hoch", "Steuerkreuz runter", "Rechter Stick"});
  static const std::vector<GameControlGroup> kFrench = Guitar({
      "Guitare \xC2\xB7 Frettes", "Guitare \xC2\xB7 Grattage et effets", "Menus", "Frette verte", "Frette rouge",
      "Frette jaune", "Frette bleue", "Frette orange", "Grattage haut", "Grattage bas", "Levier de vibrato", "VIBR",
      "Croix haut", "Croix bas", "Stick droit"});
  static const std::vector<GameControlGroup> kSpanish = Guitar({
      "Guitarra \xC2\xB7 Trastes", "Guitarra \xC2\xB7 Rasgueo y efectos", "Menús", "Traste verde", "Traste rojo",
      "Traste amarillo", "Traste azul", "Traste naranja", "Rasgueo arriba", "Rasgueo abajo", "Palanca de trémolo",
      "TRÉM", "Cruceta arriba", "Cruceta abajo", "Stick derecho"});
  static const std::vector<GameControlGroup> kItalian = Guitar({
      "Chitarra \xC2\xB7 Tasti", "Chitarra \xC2\xB7 Plettro ed effetti", "Menu", "Tasto verde", "Tasto rosso",
      "Tasto giallo", "Tasto blu", "Tasto arancione", "Plettrata su", "Plettrata giù", "Leva del vibrato", "VIBR",
      "Croce su", "Croce giù", "Levetta destra"});
  switch (language) {
    case 3:
      return kGerman;
    case 4:
      return kFrench;
    case 5:
      return kSpanish;
    case 6:
      return kItalian;
    default:
      return kEnglish;
  }
}

}  // namespace launcher::game
