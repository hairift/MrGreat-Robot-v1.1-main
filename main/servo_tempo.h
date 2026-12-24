#pragma once

#include <algorithm>
#include <cmath>

constexpr int SERVO_FRAME_MS = 20;

inline int ServoFrames(int degrees, int requested_ms, bool manual) {
    constexpr int rate = 320;  // derajat/detik
    int minimum_ms = degrees * 1000 / rate;
    if (!manual) {
        // Robot-ML b3fbaea, gerak.py::durasi dan tempo.json (dalam milidetik).
        const float x = degrees / 120.0f;
        const float tempo_ms = 308.589785f + 201.068417f * x + 154.006772f * std::sqrt(x);
        // Kecepatan puncak kurva minimum jerk adalah 1,875 kali rata-rata.
        const float peak_ms = 1875.0f * degrees / rate;
        minimum_ms = static_cast<int>(std::ceil(std::max(tempo_ms, peak_ms)));
    }
    const int ms = std::max(requested_ms, minimum_ms);
    return std::max(1, (ms + SERVO_FRAME_MS - 1) / SERVO_FRAME_MS);
}
