#pragma once
#include "esphome/core/component.h"
#include "esphome/components/smart_display/plugin_api.h"

namespace esphome::av_wall_panel_controls {

// The plugin: an ESPHome component and a tessera::Plugin. It registers its five tile types in setup(); each lives in
// a file and a namespace of its own and is made by one of these.
tessera::Tile *make_transport(const tessera::Plugin *plugin);  // transport.cpp: skip, stop, play, pause, eject
tessera::Tile *make_dpad(const tessera::Plugin *plugin);       // dpad.cpp: arrows, OK and the four corners
tessera::Tile *make_volume(const tessera::Plugin *plugin);     // volume.cpp: quieter, mute, louder; or channels
tessera::Tile *make_numpad(const tessera::Plugin *plugin);     // numpad.cpp: the digits, Clear and Enter
tessera::Tile *make_grid(const tessera::Plugin *plugin);       // grid.cpp: a selector's options as keys

// Runs `service` on `entity`, with one field `key` set to `value` as text, or with no fields when `key` is null or
// empty: what a key typed in the editor asks for (panel_command.h). Plugin API 0.24 has one form of tessera::action,
// its fields a JSON object.
inline bool run_action(const char *service, const char *entity, const char *key, const char *value) {
  if (!key || !key[0]) return tessera::action(service, entity);
  JsonDocument fields;
  fields[key] = value ? value : "";
  return tessera::action(service, entity, fields);
}

// Whether the screen has this icon in this face: Tessera's set, or one of the screen's own icons (Screen settings, Icons;
// Tessera 0.4.98), which go into the same fonts. A screen with 4 MB of flash has the set only.
inline bool has_icon(tessera::Font face, uint32_t codepoint) {
  const lv_font_t *font = tessera::ui::font(face);
  lv_font_glyph_dsc_t dsc;
  // LVGL answers yes with a placeholder box for a glyph that no font has: that is a no.
  return font && lv_font_get_glyph_dsc(font, &dsc, codepoint, 0) && !dsc.is_placeholder;
}

class AvWallPanelControls : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
};

}  // namespace esphome::av_wall_panel_controls
