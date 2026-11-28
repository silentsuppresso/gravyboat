#pragma once

#include "move.hpp"
#include "types.hpp"
#include <array>
#include <string_view>

struct StateInfo {
    Bitboard zobristKey;
    Bitboard checkers;
    std::array<Bitboard, to_index(Color::Count)> pinned;
    PieceType capturedPiece;
    uint8_t castlingRights;
    Square eqSquare;
    uint8_t halfMoveClock;
};

struct Position {
    std::array<Bitboard, to_index(PieceType::Count)> pieces;
    std::array<Bitboard, to_index(Color::Count)> colors;
    std::array<PieceType, to_index(SquareCount)> mailbox;
    Color sideToMove;
    int ply;

    std::array<StateInfo, MAX_PLY> history;
    StateInfo *st;

    void set_fen(std::string_view fen);
    void make_move(Move m);
    void unmake_move(Move m);
    bool in_check() const {
        return st->checkers != 0;
    }
};
