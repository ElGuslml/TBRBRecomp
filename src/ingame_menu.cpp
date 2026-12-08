// tbrb - the game menu (the SDK's IUISystem::SetGameMenu, feat/sdk-0.13 change 142; docs/ingame-menu.md,
// local_docs/22-in-game-menu.md).
//
// BACK held for 2 seconds opens a panel at the window's right edge with the note highway's rows (src/highway.cpp):
// its size with one player, its length, its perspective, the notes at the console's speed (with a perspective other
// than 100 %), and a button back to the console's highway. A shorter press of BACK reaches the game when it is let go
// (the SDK hands it back), so every screen keeps its BACK.
//
// Where it opens: the menus (the title's PRESS START, splash_screen, among them) and a song's pause, pause_screen
// pushed over the song's (ui/gen/game.dtb: `{ui push_screen pause_screen}`), with its own screens. The condition is
// asked on the game's input thread (sub_823E4D20, every 4 ms) when a press of BACK begins and at each read while it is
// held (the SDK shows the hold's card in the window's bottom right corner only while it allows). Never while a song
// plays, where BACK deploys Beatlemania (the song's own screen, and the song's time moving:
// src/controller_layout.cpp); never in a video (the intro, the attract loop, the credits, the story's films and the
// media it unlocks), on a loading or saving screen, during a screen's transition, in the calibration (it times the
// player's presses) or the audio sync. The screens' names are the game's (ui/**/*.dtb, `{new BandScreen ...}`;
// local_docs/evidence/22-screens.txt); each screen BACK is first held on is logged with the answer.
//
// The values: the launcher's rows (launcher/game.h: kHighwayScales, kHighwayLengths, kHighwayPerspectives, the keep
// speed switch), changed on the settings' runtime layer (above the launcher's options, which src/options.cpp loads on
// the environment layer) and written into tbrb_options.toml at once under the launcher's names (tbrb_highway_scale,
// ...): each key's line changed in place, a missing one added, the rest of the file as it was (at once, not when the
// panel closes: closing the game with the panel open destroys it without closing it).
// The launcher reads the file again when the game ends (RecompLauncher 3.46.0), so its next save keeps them. In a
// song's pause the highway changes at once (src/highway.cpp); elsewhere the next song takes them.
//
// In a song's pause the card "BACK Menu" shows at rest in the window's bottom right corner (the SDK's hint), so that
// players find the menu; elsewhere only while BACK is held. While the panel is open over the pause, the pause screen
// is not drawn (UIScreen::Draw, sub_824E2CD0, skipped for it: its showing flag at +57 left alone), so the highway
// behind shows whole as it changes.

#include "ingame_menu.h"

#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/ui/game_menu.h>
#include <rex/ui/ui_system.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include "controller_layout.h"
#include "highway.h"
#include "project.h"
#include "screens.h"
#include "settings.h"

namespace {

using Row = rex::ui::GameMenuRow;

// The launcher's values (launcher/game.h).
constexpr std::array<int32_t, 9> kScales = {80, 85, 90, 95, 100, 105, 110, 115, 120};
constexpr std::array<int32_t, 3> kLengths = {100, 125, 150};
constexpr std::array<int32_t, 6> kPerspectives = {25, 50, 75, 100, 125, 150};

struct Texts {
  const char* title;
  const char* subtitle;
  const char* scale;
  const char* scale_hint;
  const char* length;
  const char* length_hint;
  const char* perspective;
  const char* perspective_hint;
  const char* keep_speed;
  const char* keep_speed_hint;
  const char* reset;
  const char* at_once;
  const char* next_song;
};

// The game's languages (config/system.dta: eng fre ita deu esl) by XLanguage; the rows' names are the launcher's
// (launcher/game.cpp).
const Texts& TextsFor(uint32_t language) {
  static const Texts kEnglish = {
      GAME_TITLE,
      "Note highway",
      "Highway scale",
      "The note highway's size when you play alone.",
      "Highway length",
      "Notes seen earlier, from further away.",
      "Highway perspective",
      "How tilted the highway looks: flatter or steeper.",
      "Notes at the console's speed",
      "The notes reach the strike line as fast as at 100 %.",
      "Back to the console's highway",
      "Changes show at once.",
      "Changes apply from the next song.",
  };
  static const Texts kGerman = {
      GAME_TITLE,
      "Notenbahn",
      "Notenbahn-Größe",
      "Die Größe der Notenbahn, wenn du allein spielst.",
      "Notenbahn-Länge",
      "Noten früher sehen, von weiter her.",
      "Notenbahn-Perspektive",
      "Wie geneigt die Bahn wirkt: flacher oder steiler.",
      "Noten im Tempo der Konsole",
      "Die Noten erreichen die Schlaglinie so schnell wie bei 100 %.",
      "Notenbahn der Konsole",
      "Änderungen sind sofort zu sehen.",
      "Änderungen gelten ab dem nächsten Song.",
  };
  static const Texts kFrench = {
      GAME_TITLE,
      "Piste de notes",
      "Taille de la piste",
      "La taille de la piste de notes quand vous jouez seul.",
      "Longueur de la piste",
      "Les notes vues plus tôt, venant de plus loin.",
      "Perspective de la piste",
      "L'inclinaison de la piste : plus plate ou plus raide.",
      "Notes à la vitesse de la console",
      "Les notes arrivent à la ligne de frappe aussi vite qu'à 100 %.",
      "Piste de la console",
      "Les changements se voient tout de suite.",
      "Les changements s'appliquent à la prochaine chanson.",
  };
  static const Texts kSpanish = {
      GAME_TITLE,
      "Highway de notas",
      "Escala del highway",
      "El tamaño del highway de notas cuando tocas solo.",
      "Largo del highway",
      "Las notas se ven antes, desde más lejos.",
      "Perspectiva del highway",
      "Qué tan inclinado se ve el highway: más plano o más empinado.",
      "Notas a la velocidad de la consola",
      "Las notas llegan a la línea de golpe tan rápido como al 100 %.",
      "Volver al highway de la consola",
      "Los cambios se ven al instante.",
      "Los cambios se aplican desde la próxima canción.",
  };
  static const Texts kItalian = {
      GAME_TITLE,
      "Pista delle note",
      "Dimensione della pista",
      "La dimensione della pista delle note quando suoni da solo.",
      "Lunghezza della pista",
      "Le note viste prima, da più lontano.",
      "Prospettiva della pista",
      "Quanto è inclinata la pista: più piatta o più ripida.",
      "Note alla velocità della console",
      "Le note arrivano alla linea di battuta veloci come al 100 %.",
      "Pista della console",
      "Le modifiche si vedono subito.",
      "Le modifiche valgono dalla prossima canzone.",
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

const uint8_t* GuestBase() {
  rex::kernel::TitleRuntime* runtime = REX_RUNTIME();
  return runtime ? runtime->GetMembase().GetBase() : nullptr;
}

// --- Where the menu opens.

// The videos: the intro (intro_movie_screen), the story's films (story_chaptermovie_screen, story_endmovie_screen), the
// media it unlocks as they play (story_mediaplay_screen; its list, story_media_screen, is a menu), the attract loop and
// the credits.
bool IsVideoScreen(std::string_view screen) {
  return screen.find("movie") != std::string_view::npos || screen == "story_mediaplay_screen" ||
         screen == "attract_screen" || screen == "credits_screen";
}

// The screens whose BACK stays the game's, besides a song's own (tbrb::IsSongScreen) and the videos: the loading ones
// (meta_loading_*, loading_screen, preload_nextsong_screen, practice_preloading_screen, ...), the calibration's
// (cal_*), saving (save_screen), the network audio sync and the empty screen between others.
bool BackStaysTheGames(std::string_view screen) {
  return tbrb::IsSongScreen(screen) || IsVideoScreen(screen) || screen.find("load") != std::string_view::npos ||
         screen.starts_with("cal_") || screen == "save_screen" ||
         screen.find("sync_audio") != std::string_view::npos || screen == "empty_screen";
}

std::mutex g_log_mutex;
std::string g_logged;  // The last screen logged, and its answer.

bool MenuAllowed() {
  const tbrb::Screens screens = tbrb::ReadScreens(GuestBase());
  const char* refused = nullptr;
  if (!screens.valid || screens.current.empty()) {
    refused = "no screen yet";
  } else if (screens.in_transition) {
    refused = "the screen is changing";
  } else if (tbrb::SongPlaying()) {
    refused = "a song is playing";
  } else if (BackStaysTheGames(screens.current)) {
    refused = IsVideoScreen(screens.current) ? "a video or the credits"
                                             : "a song's, loading, saving or calibration screen";
  }
  std::string key(screens.current);
  key += refused ? '-' : '+';
  {
    std::lock_guard<std::mutex> lock(g_log_mutex);
    if (key != g_logged) {
      g_logged = key;
      if (refused) {
        REXLOG_INFO("[ingame_menu] BACK on {} ({} pushed under it): the game's ({})", screens.current, screens.pushed,
                    refused);
      } else {
        REXLOG_INFO("[ingame_menu] BACK on {} ({} pushed under it, {}): held, the menu opens", screens.current,
                    screens.pushed, screens.below.empty() ? std::string_view("none") : screens.below);
      }
    }
  }
  return refused == nullptr;
}

// The card at rest: a song's pause (pause_screen, its own screens not), where MenuAllowed says yes too.
bool PauseHint() {
  const tbrb::Screens screens = tbrb::ReadScreens(GuestBase());
  return screens.valid && !screens.in_transition && screens.current == "pause_screen" && !tbrb::SongPlaying();
}

// --- The pause screen hidden while the panel shows.

std::atomic<rex::ui::IUISystem*> g_ui{nullptr};
constexpr uint32_t kUIScreenDraw = 0x824E2CD0;
constexpr uint32_t kScreenDrawSlot = 22;  // UIScreen's vtable (0x8209F89C): Draw at +88

uint32_t LoadGuestWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

// --- The rows.

// What changed and is not written yet, under the launcher's names. UI thread.
std::map<std::string, std::string> g_changed;
std::filesystem::path g_options_path;

void SaveChanges();

template <typename T>
void Change(rex::Setting<T>& setting, const T& value, const char* launcher_name, std::string text) {
  if (rex::Result<void> set = setting.Set(value); !set) {
    REXLOG_WARN("[ingame_menu] {} not changed: {}", launcher_name, set.error().GetDescription());
    return;
  }
  g_changed[launcher_name] = std::move(text);
  tbrb::RequestHighwayReapply();
  SaveChanges();
}

// The index of the value nearest the setting's.
int32_t NearestIndex(std::span<const int32_t> values, int32_t value) {
  int32_t best = 0;
  for (size_t i = 1; i < values.size(); ++i) {
    if (std::abs(values[i] - value) < std::abs(values[size_t(best)] - value)) best = int32_t(i);
  }
  return best;
}

Row PercentRow(const char* label, const char* hint, std::span<const int32_t> values, rex::Setting<int32_t>& setting,
               const char* launcher_name) {
  Row row;
  row.kind = Row::Kind::kChoice;
  row.label = label;
  row.hint = hint;
  for (const int32_t value : values) row.values.push_back(std::to_string(value) + " %");
  row.get = [values, &setting] { return NearestIndex(values, setting.Get()); };
  row.set = [values, &setting, launcher_name](rex::i32 index) {
    const int32_t value = values[size_t(std::clamp<rex::i32>(index, 0, rex::i32(values.size()) - 1))];
    Change(setting, value, launcher_name, std::to_string(value));
  };
  return row;
}

// The pause screen's Draw must be UIScreen's for the hook below to hide it.
void CheckPauseScreenDraw() {
  static std::atomic<bool> checked{false};
  const uint8_t* base = GuestBase();
  const tbrb::Screens screens = tbrb::ReadScreens(base);
  if (screens.current != "pause_screen" || checked.exchange(true)) return;
  const uint32_t vtable = LoadGuestWord(base, screens.current_screen);
  const uint32_t draw = vtable >= 0x82000000u && vtable < 0x83000000u ? LoadGuestWord(base, vtable + 4 * kScreenDrawSlot)
                                                                      : 0;
  if (draw != kUIScreenDraw) {
    REXLOG_WARN("[ingame_menu] the pause screen's Draw is {:08X}, not UIScreen's: it stays visible behind the menu",
                draw);
  }
}

rex::ui::GameMenuPage BuildPage(uint32_t language) {
  CheckPauseScreenDraw();
  const Texts& texts = TextsFor(language);
  tbrb::Settings& settings = tbrb::GetSettings();
  rex::ui::GameMenuPage page;
  page.title = texts.title;
  page.subtitle = texts.subtitle;
  page.rows.push_back(
      PercentRow(texts.scale, texts.scale_hint, kScales, settings.highway_scale, "tbrb_highway_scale"));
  page.rows.push_back(
      PercentRow(texts.length, texts.length_hint, kLengths, settings.highway_length, "tbrb_highway_length"));
  page.rows.push_back(PercentRow(texts.perspective, texts.perspective_hint, kPerspectives,
                                 settings.highway_perspective, "tbrb_highway_perspective"));

  Row keep;
  keep.kind = Row::Kind::kSwitch;
  keep.label = texts.keep_speed;
  keep.hint = texts.keep_speed_hint;
  keep.get = [&settings] { return settings.highway_keep_speed.Get() ? 1 : 0; };
  keep.set = [&settings](rex::i32 on) {
    Change(settings.highway_keep_speed, on != 0, "tbrb_highway_keep_speed", on != 0 ? "true" : "false");
  };
  // As in the launcher: only with a perspective other than the console's.
  keep.shown = [&settings] { return settings.highway_perspective.Get() != 100; };
  page.rows.push_back(std::move(keep));

  Row reset;
  reset.kind = Row::Kind::kButton;
  reset.label = texts.reset;
  reset.press = [&settings] {
    // Four writes of a small file.
    Change(settings.highway_scale, 100, "tbrb_highway_scale", "100");
    Change(settings.highway_length, 100, "tbrb_highway_length", "100");
    Change(settings.highway_perspective, 100, "tbrb_highway_perspective", "100");
    Change(settings.highway_keep_speed, false, "tbrb_highway_keep_speed", "false");
  };
  page.rows.push_back(std::move(reset));

  Row note;
  note.kind = Row::Kind::kNote;
  note.label = tbrb::HighwayChangesShowAtOnce(GuestBase()) ? texts.at_once : texts.next_song;
  page.rows.push_back(std::move(note));
  return page;
}

// --- Saving.

// Whether a line of the options file sets `key` (top level, "key = value").
bool LineSets(std::string_view line, std::string_view key) {
  const size_t start = line.find_first_not_of(" \t");
  if (start == std::string_view::npos || line.substr(start, key.size()) != key) return false;
  const size_t after = line.find_first_not_of(" \t", start + key.size());
  return after != std::string_view::npos && line[after] == '=';
}

// Writes the values changed into the launcher's options file: each key's line in place (its SDK 0.13 name, tbrb.x,
// counts too), a missing one added at the end, the rest as it was. The file is replaced whole, from a copy beside it.
void SaveChanges() {
  if (g_changed.empty()) return;
  std::map<std::string, std::string> changed = std::exchange(g_changed, {});
  const std::filesystem::path& path = g_options_path;
  std::string text;
  if (std::ifstream in(path, std::ios::binary); in) {
    text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
  }
  const std::string newline = text.find("\r\n") != std::string::npos ? "\r\n" : "\n";
  std::vector<std::string> lines;
  for (size_t at = 0; at < text.size();) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) end = text.size();
    std::string line = text.substr(at, end - at);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    lines.push_back(std::move(line));
    at = end + 1;
  }
  std::string summary;
  for (const auto& [key, value] : changed) {
    const std::string sdk_name = "tbrb." + key.substr(std::string_view("tbrb_").size());
    bool found = false;
    bool top_level = true;
    for (std::string& line : lines) {
      const size_t start = line.find_first_not_of(" \t");
      if (start != std::string::npos && line[start] == '[') top_level = false;  // a [table]: the launcher writes none
      if (!top_level) continue;
      const std::string_view written = LineSets(line, key) ? std::string_view(key)
                                       : LineSets(line, sdk_name) ? std::string_view(sdk_name)
                                                                  : std::string_view();
      if (written.empty()) continue;
      line = std::string(written) + " = " + value;
      found = true;
    }
    if (!found) {
      // Before any [table], so the key stays top level.
      auto table = std::find_if(lines.begin(), lines.end(), [](const std::string& line) {
        const size_t start = line.find_first_not_of(" \t");
        return start != std::string::npos && line[start] == '[';
      });
      while (table != lines.begin() && std::prev(table)->empty()) --table;
      lines.insert(table, key + " = " + value);
    }
    summary += (summary.empty() ? "" : ", ") + key + " = " + value;
  }
  std::string out;
  for (const std::string& line : lines) out += line + newline;
  std::filesystem::path temporary = path;
  temporary += ".tmp";
  {
    std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
    file << out;
    if (!file.flush()) {
      REXLOG_WARN("[ingame_menu] {} not written: the menu's values stay for this session ({})",
                  temporary.string(), summary);
      return;
    }
  }
  std::error_code error;
  std::filesystem::rename(temporary, path, error);
  if (error) {
    REXLOG_WARN("[ingame_menu] {} not replaced ({}): the menu's values stay for this session ({})", path.string(),
                error.message(), summary);
    std::filesystem::remove(temporary, error);
    return;
  }
  REXLOG_INFO("[ingame_menu] {}: {}", path.filename().string(), summary);
}

}  // namespace

namespace tbrb {

void RegisterIngameMenu(rex::ui::IUISystem& ui, const std::filesystem::path& options_path) {
  static std::once_flag once;
  std::call_once(once, [&ui, &options_path] {
    g_options_path = options_path;
    g_ui.store(&ui, std::memory_order_release);
    rex::ui::GameMenuConfig config;
    config.build = BuildPage;
    config.condition = MenuAllowed;
    config.hint = PauseHint;
    config.closed = SaveChanges;
    ui.SetGameMenu(std::move(config));
    REXLOG_INFO("[ingame_menu] BACK held for 2 seconds in the menus or a song's pause opens the game menu (the "
                "note highway's rows; ui.game_menu = false turns it off)");
  });
}

}  // namespace tbrb

REX_EXTERN(__imp__sub_824E2CD0);

// UIScreen::Draw (r3 the screen; draws its panels while its showing byte, +57, is set; the screens' vtables have it
// at +88, BandScreen's too): not for the pause screen while the game menu's panel is open over it.
REX_HOOK_RAW(sub_824E2CD0) {
  rex::ui::IUISystem* ui = g_ui.load(std::memory_order_acquire);
  if (ui && ui->IsGameMenuOpen() && tbrb::ScreenName(base, ctx.r3.u32) == "pause_screen") {
    static std::atomic<bool> logged{false};
    if (!logged.exchange(true)) {
      REXLOG_INFO("[ingame_menu] the pause screen hidden while the game menu shows");
    }
    return;
  }
  __imp__sub_824E2CD0(ctx, base);
}
