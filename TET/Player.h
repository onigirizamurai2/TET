#pragma once
#include "Block.h"

struct Player
{
    int board[ROWS][COLS];
    Block currentBlock;
    GravityDirection gravity;
    int fieldX;
    int color;
    int score;
    int lastDropTime;
    int dropInterval;
    bool gameOver;
};

void InitPlayer(Player& player, int fieldX, GravityDirection gravity, int color);
void UpdatePlayer(Player& player, Player& opponent, bool moveNegative, bool movePositive, bool rotate, bool fastDrop, int now);
void DrawPlayer(Player& player);
void AttackPlayer(Player& player);