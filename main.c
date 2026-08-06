#include "raylib.h"
#include "raymath.h"
//testing change
#define win_width 1000
#define win_height 800
#define base 200
#define speed 400
#define gravity 1750
#define jump 800
#define sp_height 150

int main(void)
{
    InitWindow(win_width, win_height, "Jumping Monster");
    SetTargetFPS(60);

    // Loaing Textures
    Texture background = LoadTexture("assets/bg/orig.png");
    Texture ground = LoadTexture("assets/ground.png");
    Texture spike[4];
    spike[0] = LoadTexture("assets/spike/spike A.png");
    spike[1] = LoadTexture("assets/spike/spike B.png");
    spike[2] = LoadTexture("assets/spike/spike C.png");
    spike[3] = LoadTexture("assets/spike/spike D.png");
    Texture monster[42];
    for (int i = 0; i < 42; i++)
        monster[i] = LoadTexture(TextFormat("assets/monster/og_%03d.png", i));
    Texture lava[45];
    for (int i = 10001; i <= 10045; i++)
        lava[i - 10001] = LoadTexture(TextFormat("assets/lava/%d.png", i));

    // Variables
    bool menu = true;
restart:
    const Vector2 origin = {0, 0};
    Vector2 lava_pos = {-100, win_height - base};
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
            if (IsKeyPressed(KEY_SPACE))
                menu = false;
            DrawTexturePro(background, (Rectangle){0, 0, background.width, background.height}, (Rectangle){0, 0, win_width, win_height}, origin, 0, WHITE);
            DrawText("Jumping Monster", win_width / 2 - 340, win_height / 2 - 150, 80, (Color){250, 125, 0, 255});
            DrawText("Press 'space' to start", win_width / 2 - 150, win_height / 2, 25, BLACK);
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
        // DrawRectangle(0, win_height - base - 5, win_width, 10, DARKGREEN);

        // Spawning Lava & Obstacle
        if (!countdown && isalive && (ct - lastobs) > 1.5 && random > 12)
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
        DrawTexturePro(lava[(int)(ct * speed / 20) % 45], (Rectangle){0, 0, lava[0].width, lava[0].height}, (Rectangle){lava_pos.x, lava_pos.y, 100, 100}, origin, 0, WHITE);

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

        // Main Character / Sprite
        if (countdown || sprite_pos.y != win_height - base - sp_height)
            DrawTexturePro(monster[25], (Rectangle){0, 0, -monster[0].width, monster[0].height}, (Rectangle){sprite_pos.x, sprite_pos.y, 100, sp_height}, origin, 0, WHITE);
        else if (isalive)
            DrawTexturePro(monster[(int)(ct * speed / 2) % 42], (Rectangle){0, 0, -monster[0].width, monster[0].height}, (Rectangle){sprite_pos.x, sprite_pos.y, 100, sp_height}, origin, 0, WHITE);
        else
            DrawTexturePro(monster[25], (Rectangle){0, 0, -monster[0].width, monster[0].height}, (Rectangle){sprite_pos.x, sprite_pos.y, 100, sp_height}, origin, 0, (Color){235, 70, 50, 255});

        // lava effect over MC
        if (fallinlava)
            DrawTexturePro(lava[(int)(ct * speed / 20) % 45], (Rectangle){0, 0, lava[0].width, lava[0].height}, (Rectangle){lava_pos.x, lava_pos.y, 100, 100}, origin, 0, (Color){255, 255, 255, 150});

        // Show Score
        if (!countdown && isalive)
            point += dt * 60;
        DrawText(TextFormat("Score: %d", point), win_width - 200, 50, 25, BLACK);
        if (!isalive)
        {
            DrawRectanglePro((Rectangle){0, 0, win_width, win_height}, origin, 0, (Color){255, 0, 0, 100});
            DrawText("Game Over!!!", win_width / 2 - 300, win_height / 2 - 150, 100, RED);
            DrawText(TextFormat("Your Score: %d", point), win_width / 2 - 225, win_height / 2, 50, BLACK);
            DrawText(TextFormat("Press 'esc' to exit", point), win_width - 200, win_height - 30, 20, (Color){0, 0, 0, 150});
            DrawText(TextFormat("Press 'r' to restart", point), 10, win_height - 30, 20, (Color){0, 0, 0, 150});
            if (IsKeyPressed(KEY_R))
            {
                lasttime = ct;
                goto restart;
            }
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
        {
            countdown = false;
        }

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

    CloseWindow();

    return 0;
}
