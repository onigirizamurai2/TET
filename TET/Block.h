#pragma once

const int ROWS = 20;
const int COLS = 10;
const int BLOCK_SIZE = 24;

enum GravityDirection
{
    GRAVITY_DOWN,
    GRAVITY_LEFT,
    GRAVITY_RIGHT
};

struct Block
{
    int x;
    int y;
    int type;
    int rotation;
};

bool GetShapeCell(int type, int rotation, int x, int y);
Block CreateBlock(GravityDirection gravity);
bool CanMoveBlock(int board[ROWS][COLS], Block block, int dx, int dy);
void RotateBlock(Block& block);
void FixBlock(int board[ROWS][COLS], Block block);
void ApplyGravity(int board[ROWS][COLS], GravityDirection gravity);