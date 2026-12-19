#include "raylib.h"
#include "rlgl.h"

#define BAR_COUNT 12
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

int main (void)
{
    Config config = {SCREEN_WIDTH, SCREEN_HEIGHT, TARGET_FPS, "PS2 BIOS Clock"};
    InitWindow(config.width, config.height, config.title);
    SetTargetFPS(config.target_fps);

    Camera3D camera =   { 0 };
    camera.position =   (Vector3){0.0f, 0.0f, 10.0f};
    camera.target =     (Vector3){0.0f, 0.0f, 0.0f};
    camera.up =         (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy =       45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Color fillColor = { 40, 105, 210, 80 };
    Color edgeColor = { 110, 175, 255, 160 };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground((Color){ 6, 8, 22, 255 });

        BeginMode3D(camera);
        rlDisableDepthMask();

        for (int i = 0; i < BAR_COUNT; i++)
        {
            float angleDeg = -i * (360.0f / BAR_COUNT);

            rlPushMatrix();
                rlRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
                rlTranslatef(0.0f, 2.35f, 0.0f);
                DrawCube((Vector3){ 0, 0, 0 }, 0.34f, 1.65f, 0.45f, fillColor);
                DrawCubeWires((Vector3){ 0, 0, 0 }, 0.34f, 1.65f, 0.45f, edgeColor);
            rlPopMatrix();
        }

        rlEnableDepthMask();
        EndMode3D();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
