#include "unit.h"
#include "masterfx.h"
static MasterFX effect;
__unit_callback int8_t unit_init(const unit_runtime_desc_t *desc) {
  if (!desc) return k_unit_err_undef;
  if (desc->target != unit_header.target) return k_unit_err_target;
  if (!UNIT_API_IS_COMPAT(desc->api)) return k_unit_err_api_version;
  return effect.Init(desc);
}
__unit_callback void unit_teardown() { effect.Reset(); }
__unit_callback void unit_reset() { effect.Reset(); }
__unit_callback void unit_resume() { effect.Reset(); }
__unit_callback void unit_suspend() { effect.Reset(); }
__unit_callback void unit_render(const float *in, float *out, uint32_t frames) { effect.Process(in, out, frames); }
__unit_callback void unit_set_param_value(uint8_t id, int32_t value) { effect.setParameter(id, value); }
__unit_callback int32_t unit_get_param_value(uint8_t id) { return effect.getParameterValue(id); }
__unit_callback const char *unit_get_param_str_value(uint8_t id, int32_t value) { return effect.getParameterStrValue(id, value); }
__unit_callback const uint8_t *unit_get_param_bmp_value(uint8_t id, int32_t value) { (void)id; (void)value; return nullptr; }
__unit_callback void unit_set_tempo(uint32_t tempo) { (void)tempo; }
__unit_callback void unit_load_preset(uint8_t idx) { effect.LoadPreset(idx); }
__unit_callback uint8_t unit_get_preset_index() { return effect.getPresetIndex(); }
__unit_callback const char *unit_get_preset_name(uint8_t idx) { return MasterFX::getPresetName(idx); }
