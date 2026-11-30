#include "unit.h"
const __unit_header unit_header_t unit_header = {
  .header_size = sizeof(unit_header_t),
  .target = UNIT_TARGET_PLATFORM | k_unit_module_masterfx,
  .api = UNIT_API_VERSION,
  .dev_id = 0x4B544F4CU, .unit_id = 3U, .version = 0x00010000U,
  .name = "SAMPLE FLIP", .num_presets = 0, .num_params = 17,
  .params = {
    {0, 255, 0, 0, k_unit_param_type_strings, 0, 0, 0, {"BANK"}},
    {0, 255, 0, 0, k_unit_param_type_strings, 0, 0, 0, {"SAMPLE"}},
    {0, 1, 0, 0, k_unit_param_type_onoff, 0, 0, 0, {"REVERSE"}},
    {50, 400, 0, 100, k_unit_param_type_percent, 0, 0, 0, {"STRETCH"}},
    {20, 150, 0, 60, k_unit_param_type_msec, 0, 0, 0, {"TEXTURE"}},
    {0, 1, 0, 0, k_unit_param_type_onoff, 0, 0, 0, {"PLAY"}},
    {0, 1, 0, 0, k_unit_param_type_onoff, 0, 0, 0, {"LOOP"}},
    {0, 100, 0, 100, k_unit_param_type_percent, 0, 0, 0, {"LEVEL"}},
    {0, 3, 0, 0, k_unit_param_type_strings, 0, 0, 0, {"FILTER"}},
    {40, 16000, 0, 8000, k_unit_param_type_hertz, 0, 0, 0, {"CUTOFF"}},
    {0, 100, 0, 0, k_unit_param_type_percent, 0, 0, 0, {"RESON"}},
    {0, 100, 0, 0, k_unit_param_type_percent, 0, 0, 0, {"SWEEP"}},
    {5, 500, 0, 100, k_unit_param_type_hertz, 2, 1, 0, {"RATE"}},
    {0, 100, 0, 0, k_unit_param_type_percent, 0, 0, 0, {"RING MIX"}},
    {10, 2000, 0, 120, k_unit_param_type_hertz, 0, 0, 0, {"RING FREQ"}},
    {0, 100, 0, 0, k_unit_param_type_percent, 0, 0, 0, {"CHORUS"}},
    {0, 100, 0, 35, k_unit_param_type_percent, 0, 0, 0, {"DEPTH"}}
  }
};
