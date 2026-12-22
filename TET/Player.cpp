#include "DxLib.h"
#include "Player.h"
#include <tchar.h>

void InitPlayer(Player& player, int fieldX, GravityDirection gravity, int color)
{
    for (int y = 0; y < ROWS; y++)
    {
        for (int x = 0; x < COLS; x++)
        {
            player.board[y][x] = 0;
        }
    }

    player.gravity = gravity;
    player.fieldX = fieldX;
    player.color = color;
    player.score = 0;
    player.dropInterval = 500;
    player.lastDropTime = GetNowCount();
    player.gameOver = false;
    player.currentBlock = CreateBlock(gravity);
}

void AttackPlayer(Player& player)
{
    if (player.gameOver)
        return;

    if (player.gravity == GRAVITY_DOWN)
    {
        player.gravity = GRAVITY_LEFT;
    }
    else if (player.gravity == GRAVITY_LEFT)
    {
        player.gravity = GRAVITY_RIGHT;
    }
    else
    {
        player.gravity = GRAVITY_LEFT;
    }

    ApplyGravity(player.board, player.gravity);

    if (!CanMoveBlock(player.board, player.currentBlock, 0, 0))
    {
        player.gameOver = true;
    }
}

int ClearPlayerLines(Player& player)
{
    int cleared = 0;

    if (player.gravity == GRAVITY_DOWN)
    {
        for (int y = ROWS - 1; y >= 0; y--)
        {
            bool full = true;

            for (int x = 0; x < COLS; x++)
            {
                if (player.board[y][x] == 0)
                {
                    full = false;
                    break;
                }
            }

            if (full)
            {
                cleared++;

                for (int yy = y; yy > 0; yy--)
                {
                    for (int x = 0; x < COLS; x++)
                    {
                        player.board[yy][x] = player.board[yy - 1][x];
                    }
                }

                for (int x = 0; x < COLS; x++)
                {
                    player.board[0][x] = 0;
                }

                y++;
            }
        }
    }
    else if (player.gravity == GRAVITY_LEFT)
    {
        for (int x = 0; x < COLS; x++)
        {
            bool full = true;

            for (int y = 0; y < ROWS; y++)
            {
                if (player.board[y][x] == 0)
                {
                    full = false;
                    break;
                }
            }

            if (full)
            {
                cleared++;

                for (int xx = x; xx < COLS - 1; xx++)
                {
                    for (int y = 0; y < ROWS; y++)
                    {
                        player.board[y][xx] = player.board[y][xx + 1];
                    }
                }

                for (int y = 0; y < ROWS; y++)
                {
                    player.board[y][COLS - 1] = 0;
                }

                x--;
            }
        }
    }
    else
    {
        for (int x = COLS - 1; x >= 0; x--)
        {
            bool full = true;

            for (int y = 0; y < ROWS; y++)
            {
                if (player.board[y][x] == 0)
                {
                    full = false;
                    break;
                }
            }

            if (full)
            {
                cleared++;

                for (int xx = x; xx > 0; xx--)
                {
                    for (int y = 0; y < ROWS; y++)
                    {
                        player.board[y][xx] = player.board[y][xx - 1];
                    }
                }

                for (int y = 0; y < ROWS; y++)
                {
                    player.board[y][0] = 0;
                }

                x++;
            }
        }
    }

    return cleared;
}

void UpdatePlayer(Player& player, Player& opponent,
    bool moveNegative, bool movePositive,
    bool rotate, bool fastDrop, int now)
{
    if (player.gameOver)
        return;

    int moveX = 0;
    int moveY = 0;

    if (player.gravity == GRAVITY_DOWN)
    {
        if (moveNegative)
            moveX = -1;

        if (movePositive)
            moveX = 1;
    }
    else
    {
        if (moveNegative)
            moveY = -1;

        if (movePositive)
            moveY = 1;
    }

    if (CanMoveBlock(player.board, player.currentBlock, moveX, moveY))
    {
        player.currentBlock.x += moveX;
        player.currentBlock.y += moveY;
    }

    if (rotate)
    {
        Block rotated = player.currentBlock;

        RotateBlock(rotated);

        if (CanMoveBlock(player.board, rotated, 0, 0))
        {
            player.currentBlock = rotated;
        }
    }

    int interval;

    if (fastDrop)
    {
        interval = 50;
    }
    else if (player.gravity == GRAVITY_DOWN)
    {
        interval = 500;
    }
    else
    {
        interval = 800;
    }

    if (now - player.lastDropTime >= interval)
    {
        player.lastDropTime = now;

        int dx = 0;
        int dy = 0;

        if (player.gravity == GRAVITY_DOWN)
            dy = 1;
        else if (player.gravity == GRAVITY_LEFT)
            dx = -1;
        else if (player.gravity == GRAVITY_RIGHT)
            dx = 1;

        if (CanMoveBlock(player.board, player.currentBlock, dx, dy))
        {
            player.currentBlock.x += dx;
            player.currentBlock.y += dy;
        }
        else
        {
            FixBlock(player.board, player.currentBlock);

            int totalCleared = 0;
            int cleared = ClearPlayerLines(player);

            while (cleared > 0)
            {
                totalCleared += cleared;

                ApplyGravity(player.board, player.gravity);

                cleared = ClearPlayerLines(player);
            }

            if (totalCleared > 0)
            {
                player.score += totalCleared * 100;

                AttackPlayer(opponent);
            }

            player.currentBlock = CreateBlock(player.gravity);

            if (!CanMoveBlock(player.board, player.currentBlock, 0, 0))
            {
                player.gameOver = true;
            }
        }
    }
}

void DrawPlayer(Player& player)
{
    // 1. 枠内に収まるように縦横のマスサイズとY座標を調整
    const int fieldY = 91;   // 開始Y座標（92から少し上に戻す）
    const int blockW = 30;   // 1マスの横幅（24〜27の間で枠の横幅に合わせる）
    const int blockH = 23;   // 1マスの高さ（下のSCOREが隠れないように23にする）

    const int white = GetColor(255, 255, 255);
    const int gray = GetColor(80, 80, 80);
    const int black = GetColor(20, 20, 20);

    // 盤面の背景（黒）
    DrawBox(
        player.fieldX,
        fieldY,
        player.fieldX + COLS * blockW,
        fieldY + ROWS * blockH,
        black,
        TRUE
    );

    // 固定ブロックとグリッド線
    for (int y = 0; y < ROWS; y++)
    {
        for (int x = 0; x < COLS; x++)
        {
            int px = player.fieldX + x * blockW;
            int py = fieldY + y * blockH;

            if (player.board[y][x] != 0)
            {
                DrawBox(
                    px + 1, py + 1,
                    px + blockW - 1,
                    py + blockH - 1,
                    player.color,
                    TRUE
                );
            }

            DrawBox(
                px, py,
                px + blockW,
                py + blockH,
                gray,
                FALSE
            );
        }
    }

    // 操作中のブロック
    if (!player.gameOver)
    {
        for (int y = 0; y < 4; y++)
        {
            for (int x = 0; x < 4; x++)
            {
                if (GetShapeCell(
                    player.currentBlock.type,
                    player.currentBlock.rotation,
                    x, y))
                {
                    int bx = player.currentBlock.x + x;
                    int by = player.currentBlock.y + y;

                    if (bx >= 0 && bx < COLS &&
                        by >= 0 && by < ROWS)
                    {
                        int px = player.fieldX + bx * blockW;
                        int py = fieldY + by * blockH;

                        DrawBox(
                            px + 1, py + 1,
                            px + blockW - 1,
                            py + blockH - 1,
                            player.color,
                            TRUE
                        );

                        DrawBox(
                            px + 2, py + 2,
                            px + blockW - 2,
                            py + blockH - 2,
                            white,
                            FALSE
                        );
                    }
                }
            }
        }
    }

    const TCHAR* gravityName = _T("DOWN");

    if (player.gravity == GRAVITY_LEFT)
        gravityName = _T("LEFT");
    else if (player.gravity == GRAVITY_RIGHT)
        gravityName = _T("RIGHT");

    // 2. 重力方向テキスト（盤面とGRAVITY BLOCKの間に配置）
    DrawFormatString(
        player.fieldX + 75,
        fieldY - 22,
        white,
        _T("GRAVITY: %s"),
        gravityName
    );

    // 3. スコア表示（盤面の下、背景のSCOREの右側に出す）
    DrawFormatString(
        player.fieldX + 205,
        fieldY + ROWS * blockH + 18,
        white,
        _T("%d"),
        player.score
    );

    if (player.gameOver)
    {
        DrawString(
            player.fieldX + 60,
            fieldY + 200,
            _T("GAME OVER"),
            white
        );
    }
}
