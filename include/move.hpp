#pragma once

#include "types.hpp"
#include <cstdint>

enum class MoveType : std::uint8_t { Normal = 0, DoublePush, EnPassant, Castling, Promotion };

struct Move {
    Square from = NoSquare;
    Square to = NoSquare;
    MoveType type = MoveType::Normal;
    PieceType promotion = PieceType::Queen;

    // [[nodiscard]] gives warning if return value isnt used
    [[nodiscard]] constexpr bool is_none() const noexcept {
        return from == NoSquare || to == NoSquare;
    }

    // perft uses this
    friend constexpr bool operator==(const Move &, const Move &) = default;
};
