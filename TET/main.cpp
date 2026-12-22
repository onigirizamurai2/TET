
#include "DxLib.h"
#include "Player.h"
#include <cstdlib>
#include <ctime>
#include <tchar.h>

enum GameScene
{
    SCENE_PLAY,
    SCENE_GAMEOVER
};

int main()
{
    ChangeWindowMode(TRUE);
    SetGraphMode(1280, 720, 32);

    if (DxLib_Init() == -1)
        return -1;

    SetDrawScreen(DX_SCREEN_BACK);

    int backgroundHandle = LoadGraph("playscene.png");

    if (backgroundHandle == -1)
    {
        MessageBox(
            NULL,
            _T("背景画像を読み込めませんでした"),
            _T("Error"),
            MB_OK
        );

        DxLib_End();
        return -1;
    }

    srand((unsigned int)time(nullptr));

    Player player1;
    Player player2;

    InitPlayer(player1, 186, GRAVITY_DOWN, GetColor(0, 180, 255));
    InitPlayer(player2, 854, GRAVITY_DOWN, GetColor(255, 70, 150));

    char keys[256] = {};
    char oldKeys[256] = {};

    GameScene scene = SCENE_PLAY;

    while (ProcessMessage() == 0)
    {
        GetHitKeyStateAll(keys);

        if (keys[KEY_INPUT_ESCAPE])
            break;

        if (scene == SCENE_PLAY)
        {
            bool p1Up = false;
            bool p1Down = false;
            bool p2Up = false;
            bool p2Down = false;

            if (player1.gravity == GRAVITY_DOWN)
            {
                p1Up = keys[KEY_INPUT_A] && !oldKeys[KEY_INPUT_A];
                p1Down = keys[KEY_INPUT_D] && !oldKeys[KEY_INPUT_D];
            }
            else
            {
                p1Up = keys[KEY_INPUT_E] && !oldKeys[KEY_INPUT_E];
                p1Down = keys[KEY_INPUT_S] && !oldKeys[KEY_INPUT_S];
            }

            if (player2.gravity == GRAVITY_DOWN)
            {
                p2Up = keys[KEY_INPUT_LEFT] && !oldKeys[KEY_INPUT_LEFT];
                p2Down = keys[KEY_INPUT_RIGHT] && !oldKeys[KEY_INPUT_RIGHT];
            }
            else
            {
                p2Up = keys[KEY_INPUT_I] && !oldKeys[KEY_INPUT_I];
                p2Down = keys[KEY_INPUT_K] && !oldKeys[KEY_INPUT_K];
            }

            bool p1Rotate =
                keys[KEY_INPUT_W] && !oldKeys[KEY_INPUT_W];

            bool p2Rotate =
                keys[KEY_INPUT_UP] && !oldKeys[KEY_INPUT_UP];

            bool p1FastDrop = keys[KEY_INPUT_Z];
            bool p2FastDrop = keys[KEY_INPUT_DOWN];

            int now = GetNowCount();

            UpdatePlayer(
                player1,
                player2,
                p1Up,
                p1Down,
                p1Rotate,
                p1FastDrop,
                now
            );

            UpdatePlayer(
                player2,
                player1,
                p2Up,
                p2Down,
                p2Rotate,
                p2FastDrop,
                now
            );

            if (player1.gameOver || player2.gameOver)
            {
                scene = SCENE_GAMEOVER;
            }
        }

        ClearDrawScreen();

        DrawExtendGraph(
            0, 0,
            1280, 720,
            backgroundHandle,
            FALSE
        );

        if (scene == SCENE_PLAY)
        {
            DrawPlayer(player1);
            DrawPlayer(player2);
        }
        else if (scene == SCENE_GAMEOVER)
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 210);

            DrawBox(
                0, 0,
                1280, 720,
                GetColor(0, 0, 15),
                TRUE
            );

            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

            DrawString(
                450, 210,
                _T("GAME OVER"),
                GetColor(255, 255, 255)
            );

            if (player1.gameOver && !player2.gameOver)
            {
                DrawString(
                    440, 320,
                    _T("PLAYER 2 WIN"),
                    GetColor(255, 70, 150)
                );
            }
            else if (player2.gameOver && !player1.gameOver)
            {
                DrawString(
                    440, 320,
                    _T("PLAYER 1 WIN"),
                    GetColor(0, 180, 255)
                );
            }
            else
            {
                DrawString(
                    570, 320,
                    _T("DRAW"),
                    GetColor(255, 255, 255)
                );
            }

            DrawFormatString(
                470, 410,
                GetColor(255, 255, 255),
                _T("PLAYER 1 SCORE : %d"),
                player1.score
            );

            DrawFormatString(
                470, 450,
                GetColor(255, 255, 255),
                _T("PLAYER 2 SCORE : %d"),
                player2.score
            );

            DrawString(
                490, 550,
                _T("PRESS ESC TO EXIT"),
                GetColor(180, 180, 180)
            );
        }

        ScreenFlip();

        for (int i = 0; i < 256; i++)
            oldKeys[i] = keys[i];
    }

    DeleteGraph(backgroundHandle);

    DxLib_End();

    return 0;
}
