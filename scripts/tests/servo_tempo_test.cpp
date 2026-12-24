#include "../../main/servo_tempo.h"

#include <cassert>

int main() {
    assert(ServoFrames(120, 200, false) == 36);
    assert(ServoFrames(120, 200, true) == 19);
    assert(ServoFrames(120, 1001, false) == 51);
    int previous = 0;
    for (int degrees = 1; degrees <= 180; ++degrees) {
        const int frames = ServoFrames(degrees, 100, false);
        assert(frames >= previous);
        assert(frames * SERVO_FRAME_MS * 320 >= 1875 * degrees);
        assert(ServoFrames(degrees, 100, true) == (std::max(100, degrees * 1000 / 320) + 19) / 20);
        previous = frames;
    }
}
