#pragma once

#include "types.hpp"
#include <array>
#include <cstddef>
#include <string_view>

struct StateInfo {
    Bitboard zobristKey;
    Bitboard checkers;
    std::array<Bitboard, static_cast<std::size_t>(Color::Count)> pinned;
    PieceType capturedPiece;
    uint8_t castlingRights;
    Square eqSquare;
    uint8_t halfMoveClock;
};

struct Position {
    std::array<Bitboard, static_cast<std::size_t>(PieceType::Count)> pieces;
    std::array<Bitboard, static_cast<std::size_t>(Color::Count)> colors;
    std::array<PieceType, static_cast<std::size_t>(SquareCount)> mailbox;
    Color sideToMove;
    int ply;

    StateInfo history[MAX_PLY];
    StateInfo *st;

    void set_fen(std::string_view fen);
    // void make_move(Move m);
    // void unmake_move(Move m);
    bool in_check() const {
        return st->checkers != 0;
    }
};
