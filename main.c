#include "raylib.h"
#include "rlgl.h"
#include <math.h>

#define BAR_COUNT 12
#define ORB_COUNT 7
#define TRAIL_LEN 14
#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 600
#define TARGET_FPS 30

typedef struct
{
    int width;
    int height;
    int target_fps;
    const char *title;
} Config;

static Color LerpColor(Color a, Color b, float t)
{
    return (Color){
        (unsigned char)(a.r + (b.r - a.r) * t),
        (unsigned char)(a.g + (b.g - a.g) * t),
        (unsigned char)(a.b + (b.b - a.b) * t),
        (unsigned char)(a.a + (b.a - a.a) * t)
    };
}

int main (void)
{
    Config config = {SCREEN_WIDTH, SCREEN_HEIGHT, TARGET_FPS, "PS2 BIOS Clock"};
    InitWindow(config.width, config.height, config.title);
    SetTargetFPS(config.target_fps);

    Image glowImg = GenImageGradientRadial(64, 64, 0.15f, WHITE, BLANK);
    Texture2D glowTex = LoadTextureFromImage(glowImg);
    UnloadImage(glowImg);

    Camera3D camera =   { 0 };
    camera.position =   (Vector3){0.0f, 0.0f, 10.0f};
    camera.target =     (Vector3){0.0f, 0.0f, 0.0f};
    camera.up =         (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy =       45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Color dimFill  = { 35, 95, 200, 75 };
    Color litFill  = { 215, 245, 255, 240 };
    Color dimEdge  = { 100, 165, 255, 145 };
    Color litEdge  = { 255, 255, 255, 255 };
    const float orbSpacing = 0.22f;

    while (!WindowShouldClose())
    {
        float time = (float)GetTime();
        float leadAngle    = -time * 1.35f;
        float clusterAngle = leadAngle + ((ORB_COUNT - 1) * orbSpacing) * 0.5f;
        float lightDirX    = cosf(clusterAngle);
        float lightDirY    = sinf(clusterAngle);

        BeginDrawing();
        ClearBackground((Color){ 6, 8, 22, 255 });

        BeginMode3D(camera);
        rlDisableDepthMask();

        for (int i = 0; i < BAR_COUNT; i++)
        {
            float angleDeg = -i * (360.0f / BAR_COUNT);

            float barAngle = (PI / 2.0f) - i * (2.0f * PI / BAR_COUNT);
            float barDirX  = cosf(barAngle);
            float barDirY  = sinf(barAngle);

            float dot = barDirX * lightDirX + barDirY * lightDirY;
            if (dot < 0.0f) dot = 0.0f;
            if (dot > 1.0f) dot = 1.0f;

            float intensity = powf(dot, 12.0f);

            Color fillColor = LerpColor(dimFill, litFill, intensity);
            Color edgeColor = LerpColor(dimEdge, litEdge, intensity);

            rlPushMatrix();
                rlRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
                rlTranslatef(0.0f, 2.35f, 0.0f);
                DrawCube((Vector3){ 0, 0, 0 }, 0.34f, 1.65f, 0.45f, fillColor);
                DrawCubeWires((Vector3){ 0, 0, 0 }, 0.34f, 1.65f, 0.45f, edgeColor);
            rlPopMatrix();
        }

        BeginBlendMode(BLEND_ADDITIVE);
        for (int i = 0; i < ORB_COUNT; i++)
        {
            float orbAngle = leadAngle + i * orbSpacing;

            for (int t = 0; t < TRAIL_LEN; t++)
            {
                float a = orbAngle + t * 0.04f;
                float radius = 0.92f - t * 0.015f;

                Vector3 pos = {
                    cosf(a) * radius,
                    sinf(a) * radius,
                    0.0f
                };

                float fade = 1.0f - ((float)t / TRAIL_LEN);
                float size = (t == 0) ? 0.36f : 0.25f * fade;

                Color tint = (t == 0)
                    ? (Color){ 225, 248, 255, 255 }
                    : (Color){ 65, 160, 255, (unsigned char)(140 * fade * fade) };

                DrawBillboard(camera, glowTex, pos, size, tint);
            }
        }
        EndBlendMode();

        rlEnableDepthMask();
        EndMode3D();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
