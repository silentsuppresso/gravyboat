#pragma once

#include "move.hpp"
#include "types.hpp"
#include <array>
#include <string_view>

struct StateInfo {
    Bitboard zobristKey{};
    Bitboard checkers{};
    std::array<Bitboard, to_index(Color::Count)> pinned{};
    Piece capturedPiece = Piece::None;
    uint8_t castlingRights{};
    Square eqSquare = NoSquare;
    uint8_t halfMoveClock{};
};

struct Position {
    // brings back the default ctor as declaring the copy ctor removes
    Position() = default;

    // no copy or move because a copys st would point into the original history
    Position(const Position &) = delete;
    Position &operator=(const Position &) = delete;

    std::array<Bitboard, to_index(PieceType::Count)> pieces{};
    std::array<Bitboard, to_index(Color::Count)> colors{};
    std::array<Piece, to_index(SquareCount)> mailbox{};
    Color sideToMove = Color::White;
    int ply{};

    std::array<StateInfo, MAX_PLY> history{};
    StateInfo *st = nullptr;

    void set_fen(std::string_view fen);
    void make_move(Move m);
    void unmake_move(Move m);
    bool in_check() const {
        return st->checkers != 0;
    }
};
