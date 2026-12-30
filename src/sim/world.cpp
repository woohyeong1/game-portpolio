#include "sim/world.h"

#include <algorithm>
#include <vector>

namespace sim {

    World::World(float min_x, float max_x, float min_y, float max_y)
        : min_x_(min_x), max_x_(max_x), min_y_(min_y), max_y_(max_y) {
    }

    void World::AddEntity(const Entity& entity) {
        entities_[entity.id] = entity;
    }

    const Entity* World::FindEntity(std::uint32_t id) const noexcept {
        auto it = entities_.find(id);
        if (it == entities_.end()) {
            return nullptr;
        }
        return &it->second;
    }

    void World::EnqueueInput(const InputCommand& cmd) {
        InputCommand sanitized = SanitizeInputCommand(cmd);

        if (sanitized.tick < current_tick_) {
            ++dropped_stale_inputs_;
            return;
        }

        input_queue_.push_back(sanitized);
    }

    void World::ApplyCommandsForCurrentTick(float dt) {
        if (input_queue_.empty()) {
            return;
        }

        std::deque<InputCommand> remaining;
        std::vector<InputCommand> current_cmds;

        while (!input_queue_.empty()) {
            InputCommand cmd = input_queue_.front();
            input_queue_.pop_front();

            if (cmd.tick == current_tick_) {
                current_cmds.push_back(cmd);
            }
            else if (cmd.tick > current_tick_) {
                remaining.push_back(cmd);
            }
            else {
                ++dropped_stale_inputs_;
            }
        }

        input_queue_ = std::move(remaining);

        std::sort(current_cmds.begin(), current_cmds.end(),
            [](const InputCommand& a, const InputCommand& b) {
                if (a.entity_id != b.entity_id) return a.entity_id < b.entity_id;
                return a.buttons < b.buttons;
            });

        constexpr float kAccel = 200.0f;

        for (const auto& cmd : current_cmds) {
            auto it = entities_.find(cmd.entity_id);
            if (it == entities_.end()) {
                continue;
            }

            Entity& e = it->second;
            e.vx += cmd.move_x * kAccel * dt;
            e.vy += cmd.move_y * kAccel * dt;

            if ((cmd.buttons & static_cast<std::uint8_t>(InputButtons::Dash)) != 0) {
                e.vx *= 1.25f;
                e.vy *= 1.25f;
            }
        }
    }

    void World::Step(float dt) {
        ApplyCommandsForCurrentTick(dt);

        for (auto& [id, e] : entities_) {
            e.x += e.vx * dt;
            e.y += e.vy * dt;

            if (e.x < min_x_) {
                e.x = min_x_;
                e.vx = -e.vx;
            }
            else if (e.x > max_x_) {
                e.x = max_x_;
                e.vx = -e.vx;
            }

            if (e.y < min_y_) {
                e.y = min_y_;
                e.vy = -e.vy;
            }
            else if (e.y > max_y_) {
                e.y = max_y_;
                e.vy = -e.vy;
            }
        }

        ++current_tick_;
    }

} // namespace sim
