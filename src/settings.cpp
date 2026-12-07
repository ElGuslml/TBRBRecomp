// tbrb - the game's own settings (see settings.h).

#include "settings.h"

#include <string>

namespace tbrb {

Settings& GetSettings() {
  static Settings settings;
  return settings;
}

rex::Result<void> RegisterSettings(rex::SettingsRegistry& registry) {
  Settings& settings = GetSettings();
  REX_TRY_VOID(registry.Register(settings));
  // The cvar names of SDK 0.10 (tbrb_frame_rate): "tbrb." becomes "tbrb_".
  for (rex::SettingBase* setting : settings.GetOwnedSettings()) {
    const std::string& name = setting->GetName();
    registry.AddAlias("tbrb_" + name.substr(name.find('.') + 1), name);
  }
  return rex::Ok();
}

}  // namespace tbrb
