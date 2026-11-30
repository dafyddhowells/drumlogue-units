#pragma once
#include <atomic>
#include <algorithm>
#include <cstdio>
#include "unit.h"
#include "flip-core.h"
#include "flip-fx.h"
class MasterFX {
 public:
  int8_t Init(const unit_runtime_desc_t *desc) {
    if (desc->samplerate != 48000) return k_unit_err_samplerate;
    if ((desc->input_channels != 2 && desc->input_channels != 4) || desc->output_channels != 2) return k_unit_err_geometry;
    if (!desc->get_sample || !desc->get_num_sample_banks || !desc->get_num_samples_for_bank) return k_unit_err_undef;
    runtime_ = *desc;
    for (uint8_t i = 0; i < 17; ++i) p_[i].store(unit_header.params[i].init);
    Reset(); return k_unit_err_none;
  }
  void Reset() { p_[5].store(0); pending_.store(false); stop_.store(true); }
  void setParameter(uint8_t id, int32_t value) {
    if (id >= 17) return;
    static const int32_t mins[17] = {0, 0, 0, 50, 20, 0, 0, 0, 0, 40, 0, 0, 5, 0, 10, 0, 0};
    static const int32_t maxs[17] = {255, 255, 1, 400, 150, 1, 1, 100, 3, 16000, 100, 100, 500, 100, 2000, 100, 100};
    const int32_t clamped = std::max(mins[id], std::min(maxs[id], value));
    const int32_t previous = p_[id].exchange(clamped);
    if (id == 5) {
      if (clamped && !previous) pending_.store(true);
      if (!clamped) { pending_.store(false); stop_.store(true); }
    } else if ((id < 5 || id >= 8) && clamped != previous) {
      // Changing the source or transformation stops playback until PLAY is toggled.
      p_[5].store(0); pending_.store(false); stop_.store(true);
    }
  }
  int32_t getParameterValue(uint8_t id) const { return id < 17 ? p_[id].load() : 0; }
  const sample_wrapper_t * Selected(int bank, int sample) const {
    if (!runtime_.get_num_sample_banks || !runtime_.get_num_samples_for_bank || !runtime_.get_sample) return nullptr;
    if (bank < 0 || bank >= runtime_.get_num_sample_banks()) return nullptr;
    if (sample < 0 || sample >= runtime_.get_num_samples_for_bank(bank)) return nullptr;
    const sample_wrapper_t *s = runtime_.get_sample(bank, sample);
    return s && s->sample_ptr && s->frames && s->channels >= 1 && s->channels <= 2 ? s : nullptr;
  }
  const char *getParameterStrValue(uint8_t id, int32_t value) const {
    if (id == 8) { static const char *names[] = {"OFF", "LOW PASS", "HIGH PASS", "BAND PASS"}; return value >= 0 && value <= 3 ? names[value] : "OFF"; }
    char *label = labels_[id == 1 ? 1 : 0];
    if (id == 0) {
      if (runtime_.get_num_sample_banks && value >= 0 && value < runtime_.get_num_sample_banks()) std::snprintf(label, 48, "%d", value + 1);
      else std::snprintf(label, 48, "EMPTY");
      return label;
    }
    if (id == 1) {
      const sample_wrapper_t *s = Selected(p_[0].load(), value);
      if (s) std::snprintf(label, 48, "%d %.31s", value + 1, s->name);
      else std::snprintf(label, 48, "EMPTY");
      return label;
    }
    return nullptr;
  }
  void LoadPreset(uint8_t idx) { (void)idx; }
  uint8_t getPresetIndex() const { return 0; }
  static const char *getPresetName(uint8_t idx) { (void)idx; return "SAMPLE FLIP"; }
  void Process(const float *in, float *out, size_t frames) {
    if (stop_.exchange(false)) { active_ = false; }
    if (pending_.exchange(false)) {
      const sample_wrapper_t *s = Selected(p_[0].load(), p_[1].load());
      active_ = s != nullptr;
      if (s) {
        const size_t count = std::min(s->frames, static_cast<size_t>(8 * 48000));
        core_.Start(s->sample_ptr, count, s->channels, p_[2].load() != 0, p_[3].load(), p_[4].load());
        played_ = 0;
        fx_.Reset();
      } else p_[5].store(0);
    }
    const float level = 0.7f * p_[7].load() / 100.f;
    const bool loop = p_[6].load() != 0;
    const FlipFxSettings settings = {p_[8].load(), p_[9].load(), p_[10].load(), p_[11].load(), p_[12].load(), p_[13].load(), p_[14].load(), p_[15].load(), p_[16].load()};
    for (size_t i = 0; i < frames; ++i) {
      float left = 0, right = 0;
      if (active_) {
        if (played_ >= core_.Length()) {
          if (loop && core_.Length()) { played_ = 0; fx_.Reset(); }
          else { active_ = false; p_[5].store(0); }
        }
        if (active_) {
          left = static_cast<float>(core_.Frame(0, played_));
          right = static_cast<float>(core_.Frame(1, played_));
          double pair[2]; fx_.Frame(left, right, settings, pair);
          left = static_cast<float>(pair[0]); right = static_cast<float>(pair[1]);
          ++played_;
        }
      }
      const float dryLeft = in ? in[i * runtime_.input_channels] : 0.f;
      const float dryRight = in ? in[i * runtime_.input_channels + 1] : 0.f;
      // Keep the main mix audible when stopped, empty, or at LEVEL=0.
      const float mixedLeft = dryLeft + left * level;
      const float mixedRight = dryRight + right * level;
      out[i * 2] = std::isfinite(mixedLeft) ? std::max(-1.f, std::min(1.f, mixedLeft)) : 0.f;
      out[i * 2 + 1] = std::isfinite(mixedRight) ? std::max(-1.f, std::min(1.f, mixedRight)) : 0.f;
    }
  }
 private:
  unit_runtime_desc_t runtime_ = {};
  std::atomic<int32_t> p_[17];
  std::atomic<bool> pending_{false}, stop_{false};
  FlipCore core_;
  FlipFx fx_;
  bool active_ = false;
  size_t played_ = 0;
  mutable char labels_[2][48] = {};
};
