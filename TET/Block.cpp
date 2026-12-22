#include "Block.h"
#include <cstdlib>

const int shapes[7][4][4] =
{
    {
        { 0, 0, 0, 0 },
        { 1, 1, 1, 1 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 1, 1, 0 },
        { 0, 1, 1, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 1, 0, 0 },
        { 1, 1, 1, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 1, 0, 0, 0 },
        { 1, 1, 1, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 0, 1, 0 },
        { 1, 1, 1, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 1, 1, 0, 0 },
        { 0, 1, 1, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 1, 1, 0 },
        { 1, 1, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    }
};

bool GetShapeCell(int type, int rotation, int x, int y)
{
    if (type < 0 || type >= 7)
        return false;

    int sourceX = x;
    int sourceY = y;

    for (int i = 0; i < rotation % 4; i++)
    {
        int temp = sourceX;
        sourceX = sourceY;
        sourceY = 3 - temp;
    }

    if (sourceX < 0 || sourceX >= 4 ||
        sourceY < 0 || sourceY >= 4)
        return false;

    return shapes[type][sourceY][sourceX] != 0;
}

Block CreateBlock(GravityDirection gravity)
{
    Block block;

    block.type = rand() % 7;
    block.rotation = 0;

    if (gravity == GRAVITY_DOWN)
    {
        block.x = 3;
        block.y = 0;
    }
    else if (gravity == GRAVITY_LEFT)
    {
        block.x = COLS - 4;
        block.y = 8;
    }
    else
    {
        block.x = 0;
        block.y = 8;
    }

    return block;
}

bool CanMoveBlock(int board[ROWS][COLS], Block block, int dx, int dy)
{
    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 4; x++)
        {
            if (!GetShapeCell(block.type, block.rotation, x, y))
                continue;

            int newX = block.x + x + dx;
            int newY = block.y + y + dy;

            if (newX < 0 || newX >= COLS ||
                newY < 0 || newY >= ROWS)
                return false;

            if (board[newY][newX] != 0)
                return false;
        }
    }

    return true;
}

void RotateBlock(Block& block)
{
    block.rotation = (block.rotation + 1) % 4;
}

void FixBlock(int board[ROWS][COLS], Block block)
{
    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 4; x++)
        {
            if (!GetShapeCell(block.type, block.rotation, x, y))
                continue;

            int boardX = block.x + x;
            int boardY = block.y + y;

            if (boardX >= 0 && boardX < COLS &&
                boardY >= 0 && boardY < ROWS)
            {
                board[boardY][boardX] = 1;
            }
        }
    }
}

void ApplyGravity(int board[ROWS][COLS], GravityDirection gravity)
{
    bool moved = true;

    while (moved)
    {
        moved = false;

        if (gravity == GRAVITY_DOWN)
        {
            for (int y = ROWS - 2; y >= 0; y--)
            {
                for (int x = 0; x < COLS; x++)
                {
                    if (board[y][x] != 0 && board[y + 1][x] == 0)
                    {
                        board[y + 1][x] = board[y][x];
                        board[y][x] = 0;
                        moved = true;
                    }
                }
            }
        }
        else if (gravity == GRAVITY_LEFT)
        {
            for (int x = 1; x < COLS; x++)
            {
                for (int y = 0; y < ROWS; y++)
                {
                    if (board[y][x] != 0 && board[y][x - 1] == 0)
                    {
                        board[y][x - 1] = board[y][x];
                        board[y][x] = 0;
                        moved = true;
                    }
                }
            }
        }
        else if (gravity == GRAVITY_RIGHT)
        {
            for (int x = COLS - 2; x >= 0; x--)
            {
                for (int y = 0; y < ROWS; y++)
                {
                    if (board[y][x] != 0 && board[y][x + 1] == 0)
                    {
                        board[y][x + 1] = board[y][x];
                        board[y][x] = 0;
                        moved = true;
                    }
                }
            }
        }
    }
}