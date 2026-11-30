#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
class FlipCore {
 public:
  void Start(const float *data, size_t frames, uint8_t channels, bool reverse, int stretch, int grainMs) {
    data_ = data; frames_ = frames; channels_ = channels;
    reverse_ = reverse; stretch_ = stretch; hop_ = grainMs * 48000 / 2000;
    position_ = 0; length_ = static_cast<size_t>(std::floor(frames * stretch / 100.0));
  }
  double Read(uint8_t channel, double position) const {
    if (!data_ || !frames_ || channels_ < 1 || channels_ > 2) return 0;
    double index = reverse_ ? frames_ - 1.0 - position : position;
    if (index < 0 || index > frames_ - 1.0) return 0;
    size_t i = static_cast<size_t>(std::floor(index));
    size_t next = i + 1 < frames_ ? i + 1 : i;
    channel = channel < channels_ ? channel : 0;
    double a = data_[i * channels_ + channel], b = data_[next * channels_ + channel];
    return a + (b - a) * (index - i);
  }
  double Frame(uint8_t channel, size_t position) const {
    if (position >= length_ || !data_) return 0;
    if (stretch_ == 100) return Read(channel, position);
    int64_t k = static_cast<int64_t>(position / hop_);
    double result = 0;
    for (int64_t grain = k - 1; grain <= k; ++grain) {
      double start = static_cast<double>(grain * hop_), age = position - start;
      double window = 0.5 - 0.5 * std::cos(6.283185307179586 * age / (hop_ * 2.0));
      result += Read(channel, start * 100.0 / stretch_ + age) * window;
    }
    return result;
  }
  void Next(float *left, float *right) {
    *left = static_cast<float>(Frame(0, position_));
    *right = static_cast<float>(Frame(1, position_));
    if (position_ < length_) ++position_;
  }
  size_t Length() const { return length_; }
 private:
  const float *data_ = nullptr;
  size_t frames_ = 0, position_ = 0, length_ = 0;
  uint8_t channels_ = 1;
  bool reverse_ = false;
  int stretch_ = 100, hop_ = 1440;
};
