#pragma once

#include <cstdint>
#include <deque>
#include <unordered_map>

#include "sim/entity.h"
#include "sim/input_command.h"

namespace sim {

    class World {
    public:
        World(float min_x = 0.0f, float max_x = 100.0f, float min_y = 0.0f, float max_y = 100.0f);

        void AddEntity(const Entity& entity);
        void EnqueueInput(const InputCommand& cmd);
        void Step(float dt);

        std::uint32_t current_tick() const noexcept { return current_tick_; }
        std::uint64_t dropped_stale_inputs() const noexcept { return dropped_stale_inputs_; }

        const Entity* FindEntity(std::uint32_t id) const noexcept;
        std::unordered_map<std::uint32_t, Entity>& entities() noexcept { return entities_; }
        const std::unordered_map<std::uint32_t, Entity>& entities() const noexcept { return entities_; }

    private:
        void ApplyCommandsForCurrentTick(float dt);

        float min_x_ = 0.0f;
        float max_x_ = 100.0f;
        float min_y_ = 0.0f;
        float max_y_ = 100.0f;

        std::uint32_t current_tick_ = 0;
        std::uint64_t dropped_stale_inputs_ = 0;
        std::deque<InputCommand> input_queue_;
        std::unordered_map<std::uint32_t, Entity> entities_;
    };

} // namespace sim
