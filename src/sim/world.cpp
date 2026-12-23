#include "sim/world.h"

namespace sim {

    World::World(Bounds bounds) : bounds_(bounds) {}

    uint32_t World::SpawnEntity(float x, float y, float vx, float vy, float radius) {
        Entity entity;
        entity.id = next_id_++;
        entity.x = x;
        entity.y = y;
        entity.vx = vx;
        entity.vy = vy;
        entity.radius = radius;
        entities_.push_back(entity);
        return entity.id;
    }

    void World::Step(float dt, bool bounce_on_bounds) {
        for (auto& e : entities_) {
            e.x += e.vx * dt;
            e.y += e.vy * dt;

            const float left = bounds_.min_x + e.radius;
            const float right = bounds_.max_x - e.radius;
            const float bottom = bounds_.min_y + e.radius;
            const float top = bounds_.max_y - e.radius;

            if (e.x < left) {
                e.x = left;
                e.vx = bounce_on_bounds ? -e.vx : 0.0f;
            }
            else if (e.x > right) {
                e.x = right;
                e.vx = bounce_on_bounds ? -e.vx : 0.0f;
            }

            if (e.y < bottom) {
                e.y = bottom;
                e.vy = bounce_on_bounds ? -e.vy : 0.0f;
            }
            else if (e.y > top) {
                e.y = top;
                e.vy = bounce_on_bounds ? -e.vy : 0.0f;
            }
        }

        ++tick_;
    }

} // namespace sim
