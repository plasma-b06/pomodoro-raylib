#include "raylib.h"

typedef enum {
    MODE_WORK,
    MODE_BREAK
} PomodoroMode;

int main(void) {
    const int screenWidth = 600;
    const int screenHeight = 400;
    InitWindow(screenWidth, screenHeight, "Raylib Pomodoro Timer");

    const float workDuration = 25 * 60;
    const float breakDuration = 5 * 60;

    PomodoroMode currentMode = MODE_WORK;
    float timeRemaining = workDuration;
    bool isPaused = true;
    int completedCycles = 0;

    SetTargetFPS(60); 

    while (!WindowShouldClose()) {
        
        if (IsKeyPressed(KEY_SPACE)) {
            isPaused = !isPaused;
        }

        if (IsKeyPressed(KEY_R)) {
            timeRemaining = (currentMode == MODE_WORK) ? workDuration : breakDuration;
            isPaused = true;
        }

        if (IsKeyPressed(KEY_S)) {
            if (currentMode == MODE_WORK) {
                currentMode = MODE_BREAK;
                timeRemaining = breakDuration;
            } else {
                currentMode = MODE_WORK;
                timeRemaining = workDuration;
                completedCycles++;
            }
            isPaused = true;
        }

        if (!isPaused && timeRemaining > 0.0f) {
            timeRemaining -= GetFrameTime();
        }

        if (timeRemaining <= 0.0f) {
            timeRemaining = 0.0f;
            isPaused = true; 

            if (currentMode == MODE_WORK) {
                currentMode = MODE_BREAK;
                timeRemaining = breakDuration;
            } else {
                currentMode = MODE_WORK;
                timeRemaining = workDuration;
                completedCycles++;
            }
        }

        int minutes = (int)timeRemaining / 60;
        int seconds = (int)timeRemaining % 60;

        BeginDrawing();
        
        Color bgColor = (currentMode == MODE_WORK) ? DARKBLUE: MAROON;
        ClearBackground(bgColor);

        const char *modeText = (currentMode == MODE_WORK) ? "WORK SESSION" : "BREAK TIME";
        DrawText(modeText, screenWidth / 2 - MeasureText(modeText, 24) / 2, 40, 24, BLACK);

        const char *timeText = TextFormat("%02d:%02d", minutes, seconds);
        DrawText(timeText, screenWidth / 2 - MeasureText(timeText, 64) / 2, 100, 64, BLACK);

        if (isPaused) {
            DrawText("PAUSED", screenWidth / 2 - MeasureText("PAUSED", 20) / 2, 180, 20, GOLD);
        } else {
            DrawText("RUNNING", screenWidth / 2 - MeasureText("RUNNING", 20) / 2, 180, 20, LIGHTGRAY);
        }

        const char *cycleText = TextFormat("Completed Cycles: %d", completedCycles);
        DrawText(cycleText, screenWidth / 2 - MeasureText(cycleText, 18) / 2, 230, 18, BLACK);

        const char *footer = TextFormat("[SPACE] Pause/Resume  |  [R] Reset  |  [S] Skip");
        DrawText(footer, screenWidth/2 - MeasureText(footer,16)/2, 350, 16, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow(); 
    return 0;
}
