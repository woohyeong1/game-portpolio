#include <cstdint>
#include <iomanip>
#include <iostream>

#include "sim/world.h"

int main() {
    constexpr float kFixedDt = 0.05f; // 20Hz
    constexpr int kTotalTicks = 100;

    sim::World world(0.0f, 100.0f, 0.0f, 100.0f);
    world.AddEntity(sim::Entity{
        .id = 1,
        .x = 80.0f,
        .y = 50.0f,
        .vx = 65.0f,
        .vy = 20.0f,
        });

    // 100틱 루프 시작 전 로컬 루프백 입력 예약
    world.EnqueueInput(sim::InputCommand{
        .tick = 10,
        .entity_id = 1,
        .move_x = -1.0f,
        .move_y = 0.0f,
        .buttons = static_cast<std::uint8_t>(sim::InputButtons::Dash),
        });

    world.EnqueueInput(sim::InputCommand{
        .tick = 30,
        .entity_id = 1,
        .move_x = 0.0f,
        .move_y = 1.0f,
        .buttons = 0,
        });

    std::cout << "[Server] Fixed tick loop started (20Hz) with sim::World\n";
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < kTotalTicks; ++i) {
        world.Step(kFixedDt);

        const sim::Entity* e = world.FindEntity(1);
        if (e != nullptr && (i % 20 == 0 || i == 10 || i == 30)) {
            std::cout << "Tick: " << i
                << " | pos=(" << e->x << ", " << e->y << ")"
                << " | vel=(" << e->vx << ", " << e->vy << ")\n";
        }
    }

    std::cout << "[Server] Done. dropped_stale_inputs="
        << world.dropped_stale_inputs() << "\n";
    return 0;
}
