#include "sim/world.h"

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <thread>

int main() {
    using clock = std::chrono::steady_clock;
    constexpr auto kTickInterval = std::chrono::milliseconds(50); // 20Hz
    constexpr float kFixedDt = 0.05f;

    sim::World world(sim::Bounds{ 0.0f, 100.0f, 0.0f, 100.0f });
    world.SpawnEntity(80.0f, 50.0f, 65.0f, 20.0f, 1.0f);

    uint64_t tick = 0;
    auto next_tick = clock::now();

    std::cout << "[Server] Fixed tick loop started (20Hz) with sim::World\n";

    while (tick < 100) {
        next_tick += kTickInterval;

        world.Step(kFixedDt, /*bounce_on_bounds=*/true);

        if (tick % 20 == 0) {
            const auto& e = world.entities().front();
            std::cout << "Tick: " << tick
                << " | pos=(" << std::fixed << std::setprecision(1) << e.x << ", " << e.y << ")"
                << " | vel=(" << e.vx << ", " << e.vy << ")\n";
        }

        ++tick;
        std::this_thread::sleep_until(next_tick);
    }

    std::cout << "[Server] Done.\n";
    return 0;
}
