#pragma once

#include <cstdint>
#include <type_traits>

namespace sim {

    enum class InputButtons : std::uint8_t {
        None = 0,
        Jump = 1u << 0,
        Dash = 1u << 1,
        Fire = 1u << 2,
    };

    struct InputCommand {
        std::uint32_t tick = 0;
        std::uint32_t entity_id = 0;
        float move_x = 0.0f;
        float move_y = 0.0f;
        std::uint8_t buttons = 0;
        std::uint8_t reserved[3]{ 0, 0, 0 };
    };

    static_assert(std::is_trivially_copyable_v<InputCommand>,
        "InputCommand must be trivially copyable for memcpy serialization");
    static_assert(sizeof(InputCommand) == 20,
        "Unexpected InputCommand size/padding");

    inline constexpr float ClampInputAxis(float v) noexcept {
        if (v < -1.0f) return -1.0f;
        if (v > 1.0f) return  1.0f;
        return v;
    }

    inline InputCommand SanitizeInputCommand(InputCommand cmd) noexcept {
        cmd.move_x = ClampInputAxis(cmd.move_x);
        cmd.move_y = ClampInputAxis(cmd.move_y);
        cmd.reserved[0] = 0;
        cmd.reserved[1] = 0;
        cmd.reserved[2] = 0;
        return cmd;
    }

} // namespace sim
