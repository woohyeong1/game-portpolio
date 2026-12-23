#pragma once

#include <cstdint>

namespace sim {

    struct Entity {
        uint32_t id = 0;
        float x = 0.0f;
        float y = 0.0f;
        float vx = 0.0f;
        float vy = 0.0f;
        float radius = 1.0f;
    };

    struct Bounds {
        float min_x = 0.0f;
        float max_x = 100.0f;
        float min_y = 0.0f;
        float max_y = 100.0f;
    };

} // namespace sim
