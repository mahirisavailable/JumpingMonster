#include "raylib.h"
#include "raymath.h"
#include <stdio.h>

#define win_width 1000
#define win_height 800
#define base 200
#define speed 400
#define gravity 1750
#define jump 800
#define sph 150
int sp_height = sph;

int main(void)
{
    InitWindow(win_width, win_height, "Jumping Monster");
    SetTargetFPS(60);

    // Loaing Textures
    Texture background = LoadTexture("assets/bg/orig.png");
    Texture ground = LoadTexture("assets/ground.png");
    Texture monster[42];
    for (int i = 0; i < 42; i++)
        monster[i] = LoadTexture(TextFormat("assets/monster/og_%03d.png", i));
    Texture lava[45];
    for (int i = 10001; i <= 10045; i++)
        lava[i - 10001] = LoadTexture(TextFormat("assets/lava/%d.png", i));
    Texture spike[4];
    for (int i = 0; i < 4; i++)
        spike[i] = LoadTexture(TextFormat("assets/spike/spike %c.png", 'A'+i));
    Texture crow[4];
    for (int i = 0; i < 4; i++)
        crow[i] = LoadTexture(TextFormat("assets/crow/crow_%d.png", i));
    Texture button[8];
    for (int i = 1; i <= 8; i++)
        button[i - 1] = LoadTexture(TextFormat("assets/buttons/button%d.png", i));

    // Variables
    bool menu = true;
restart:
    const Vector2 origin = {0, 0};
    Vector2 lava_pos = {-100, win_height - base};
    Vector2 crow_pos = {-100, win_height - base - 275};
    Vector2 obs_pos = {-100, win_height - base - 100};
    Vector2 spike_pos[4];
    for (int i = 0; i < 4; i++)
        spike_pos[i] = (Vector2){-100, win_height - base - 100};
    Vector2 background_pos = {0, 0};
    Vector2 background_speed = {-speed, 0};
    Vector2 sprite_pos = {150, win_height - base - sp_height};
    Vector2 sprite_speed = {0, 0};
    Vector2 sprite_acc = {0, gravity};

    int point = 0;
    float lasttime;
    float lastobs;

    bool fallinlava = false;
    bool isalive = true;
    bool countdown = true;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKBROWN);

        float dt = GetFrameTime();
        float ct = GetTime();
        SetRandomSeed(ct);
        int random = GetRandomValue(1, 15);

        // Menu
        if (menu)
        {
            DrawTexturePro(background, (Rectangle){0, 0, background.width, background.height}, (Rectangle){0, 0, win_width, win_height}, origin, 0, WHITE);
            DrawText("Jumping Monster", win_width / 2 - 340, win_height / 2 - 150, 80, (Color){250, 125, 0, 255});

            Rectangle play = {win_width / 2 - 125, win_height / 2, 250, 100};
            if (CheckCollisionPointRec(GetMousePosition(), play))
            {
                DrawTexturePro(button[7], (Rectangle){0, 0, button[7].width, button[7].height}, play, origin, 0, WHITE);
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                menu = false;
            }
            else
                DrawTexturePro(button[6], (Rectangle){0, 0, button[6].width, button[6].height}, play, origin, 0, WHITE);

            lasttime = ct;
            EndDrawing();
            continue;
        }

        // Dieing in lava
        if (!fallinlava && sprite_pos.y == win_height - base - sp_height && (lava_pos.x - 50 <= sprite_pos.x && lava_pos.x + 50 >= sprite_pos.x))
        {
            sprite_speed.y = 0;
            fallinlava = true;
        }
        if (fallinlava)
        {
            isalive = false;
            if (lava_pos.x - 5 < sprite_pos.x)
                sprite_pos.x -= 3;
            if (lava_pos.x > sprite_pos.x)
                sprite_pos.x += 3;
        }

        // Dieing for spike
        for (int i = 0; i < 4; i++)
            if (CheckCollisionRecs((Rectangle){sprite_pos.x + 5, sprite_pos.y + 5, 90, sp_height - 10}, (Rectangle){spike_pos[i].x + 10, spike_pos[i].y + 20, 80, 80}))
                isalive = false;

        // Background Drawing & Movement
        if (!countdown && isalive)
            background_pos = Vector2Add(background_pos, Vector2Scale(background_speed, dt));
        if (background_pos.x < 0)
            background_pos.x += win_width;
        DrawTexturePro(background, (Rectangle){0, 0, background.width, background.height}, (Rectangle){background_pos.x, background_pos.y, win_width, win_height - base}, origin, 0, WHITE);
        DrawTexturePro(background, (Rectangle){0, 0, background.width, background.height}, (Rectangle){background_pos.x - win_width, background_pos.y, win_width, win_height - base}, origin, 0, WHITE);
        DrawTexturePro(ground, (Rectangle){0, 0, background.width, background.height}, (Rectangle){background_pos.x, win_height - base, win_width, base}, origin, 0, WHITE);
        DrawTexturePro(ground, (Rectangle){0, 0, background.width, background.height}, (Rectangle){background_pos.x - win_width, win_height - base, win_width, base}, origin, 0, WHITE);

        // Spawning Lava & Obstacle
        if (!countdown && isalive && (ct - lastobs) > 1.5 && random == 17)
        {
            if (crow_pos.x <= -100)
            {
                crow_pos.x = win_width + 20;
                lastobs = ct;
            }
        } 
        else if (!countdown && isalive && (ct - lastobs) > 1.5 && random > 11)
        {
            if (lava_pos.x <= -100)
            {
                lava_pos.x = win_width + 20;
                lastobs = ct;
            }
        }
        else if (!countdown && isalive && (ct - lastobs) > 1.5)
        {
            if (spike_pos[random % 4].x <= -100)
            {
                spike_pos[random % 4].x = win_width + 20;
                lastobs = ct;
            }
        }

        // Lava
        if (!countdown && isalive)
            lava_pos = Vector2Add(lava_pos, Vector2Scale(background_speed, dt));
        DrawTexturePro(lava[(int)(ct * speed / 40) % 45], (Rectangle){0, 0, lava[0].width, lava[0].height}, (Rectangle){lava_pos.x, lava_pos.y, 100, 100}, origin, 0, WHITE);

        // Crow
        if (!countdown && isalive)
            crow_pos = Vector2Add(crow_pos, Vector2Scale(background_speed, dt));
        DrawTexturePro(crow[(int)(ct * speed / 20) % 4], (Rectangle){0, 0, -crow[0].width, crow[0].height}, (Rectangle){crow_pos.x, crow_pos.y, 100, 200}, origin, 0, WHITE);

        // Spike
        if (!countdown && isalive)
            for (int i = 0; i < 4; i++)
                spike_pos[i] = Vector2Add(spike_pos[i], Vector2Scale(background_speed, dt));
        for (int i = 0; i < 4; i++)
            DrawTexturePro(spike[i], (Rectangle){0, 0, spike[i].width, spike[i].height}, (Rectangle){spike_pos[i].x, spike_pos[i].y, 100, 100}, origin, 0, WHITE);

        // Jump Logic
        if (!countdown && isalive && (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) && sprite_pos.y == win_height - base - sp_height)
            sprite_speed.y = -jump;
        sprite_speed = Vector2Add(sprite_speed, Vector2Scale(sprite_acc, dt));
        sprite_pos = Vector2Add(sprite_pos, Vector2Scale(sprite_speed, dt));

        // Keeping on the ground
        if (!fallinlava && sprite_pos.y > win_height - base - sp_height)
            sprite_pos.y = win_height - base - sp_height;
        if (fallinlava && sprite_pos.y > win_height - base - sp_height + 100)
            sprite_pos.y = win_height - base - sp_height + 100;
        
        // Crouch
        if (!countdown && isalive && sprite_pos.y == win_height - base - sp_height)
        if (IsKeyDown(KEY_DOWN)){
            sp_height = sph*2/3;
            sprite_pos.y = win_height - base - sp_height;
        }
        else {
            sp_height = sph;
            sprite_pos.y = win_height - base - sp_height;
        }
        
        // Main Character / Sprite
        if (countdown || sprite_pos.y != win_height - base - sp_height)
            DrawTexturePro(monster[25], (Rectangle){0, 0, -monster[0].width, monster[0].height}, (Rectangle){sprite_pos.x, sprite_pos.y, 100, sp_height}, origin, 0, WHITE);
        else if (isalive)
            DrawTexturePro(monster[(int)(ct * speed / 5) % 42], (Rectangle){0, 0, -monster[0].width, monster[0].height}, (Rectangle){sprite_pos.x, sprite_pos.y, 100, sp_height}, origin, 0, WHITE);
        else
            DrawTexturePro(monster[25], (Rectangle){0, 0, -monster[0].width, monster[0].height}, (Rectangle){sprite_pos.x, sprite_pos.y, 100, sp_height}, origin, 0, (Color){235, 70, 50, 255});

        // lava effect over MC
        if (fallinlava)
            DrawTexturePro(lava[(int)(ct * speed / 20) % 45], (Rectangle){0, 0, lava[0].width, lava[0].height}, (Rectangle){lava_pos.x, lava_pos.y, 100, 100}, origin, 0, (Color){255, 255, 255, 150});

        // Show Score
        if (!countdown && isalive)
            point += dt * 60;
        DrawText(TextFormat("Score: %d", point), win_width - 200, 50, 25, BLACK);

        // Game Over Screen
        if (!isalive)
        {
            DrawRectanglePro((Rectangle){0, 0, win_width, win_height}, origin, 0, (Color){255, 0, 0, 100});
            DrawText("Game Over!!!", win_width / 2 - 300, win_height / 2 - 200, 100, RED);
            DrawText(TextFormat("Your Score: %d", point), win_width / 2 - 225, win_height / 2 - 50, 50, BLACK);

            Rectangle play_again = {win_width / 2 - 200, win_height / 2 + 100, 80, 80};
            if (CheckCollisionPointRec(GetMousePosition(), play_again))
            {
                DrawTexturePro(button[1], (Rectangle){0, 0, button[1].width, button[1].height}, play_again, origin, 0, WHITE);
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    lasttime = ct;
                    goto restart;
                }
            }
            else
                DrawTexturePro(button[0], (Rectangle){0, 0, button[0].width, button[0].height}, play_again, origin, 0, WHITE);

            Rectangle go_home = {win_width / 2 - 40, win_height / 2 + 100, 80, 80};
            if (CheckCollisionPointRec(GetMousePosition(), go_home))
            {
                DrawTexturePro(button[3], (Rectangle){0, 0, button[3].width, button[3].height}, go_home, origin, 0, WHITE);
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    menu = true;
                    goto restart;
                }
            }
            else
                DrawTexturePro(button[2], (Rectangle){0, 0, button[2].width, button[2].height}, go_home, origin, 0, WHITE);

            Rectangle exit = {win_width / 2 + 120, win_height / 2 + 100, 80, 80};
            if (CheckCollisionPointRec(GetMousePosition(), exit))
            {
                DrawTexturePro(button[5], (Rectangle){0, 0, button[5].width, button[5].height}, exit, origin, 0, WHITE);
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    EndDrawing();
                    break;
                }
            }
            else
                DrawTexturePro(button[4], (Rectangle){0, 0, button[4].width, button[4].height}, exit, origin, 0, WHITE);
        }

        // Countdown
        if (lasttime + 4 > ct)
        {
            int cndn = (int)(4 + lasttime - ct);
            if (cndn)
                DrawText(TextFormat("%d", cndn), win_width / 2 - 20, win_height / 2 - 50, 100, BLACK);
            else
                DrawText(TextFormat("Start!!!", cndn), win_width / 2 - 150, win_height / 2 - 50, 100, BLACK);
            lastobs = ct;
        }
        else
            countdown = false;

        EndDrawing();
    }

    // Texture Unload
    UnloadTexture(background);
    UnloadTexture(ground);
    for (int i = 0; i < 42; i++)
        UnloadTexture(monster[i]);
    for (int i = 0; i < 45; i++)
        UnloadTexture(lava[i]);
    for (int i = 0; i < 4; i++)
        UnloadTexture(spike[i]);
    for (int i = 0; i < 4; i++)
        UnloadTexture(crow[i]);
    for (int i = 0; i < 8; i++)
        UnloadTexture(button[i]);

    CloseWindow();

    return 0;
}
