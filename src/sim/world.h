#pragma once

#include "sim/entity.h"

#include <cstdint>
#include <vector>

namespace sim {

    class World {
    public:
        explicit World(Bounds bounds = {});

        uint32_t SpawnEntity(float x, float y, float vx, float vy, float radius = 1.0f);
        void Step(float dt, bool bounce_on_bounds = true);

        uint64_t tick() const { return tick_; }
        const Bounds& bounds() const { return bounds_; }
        const std::vector<Entity>& entities() const { return entities_; }

    private:
        Bounds bounds_;
        uint64_t tick_ = 0;
        uint32_t next_id_ = 1;
        std::vector<Entity> entities_;
    };

} // namespace sim
