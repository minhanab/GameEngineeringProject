#include "raylib.h" 
#include <iostream>


class Projectile {
public:
    float x;
    float y;
    float speed = 8;
    float radius = 6;

    bool active = false;

    // Create projectile at player's position
    void Shoot(float startX, float startY) {
        x = startX;
        y = startY;
        active = true;
    }

    // Move projectile upward
    void Update() {
        if (active) {
            x -= speed;

            // Remove projectile when it leaves the screen
            if (y < 0) {
                active = false;
            }
        }
    }

    // Draw projectile
    void Draw() {
        if (active) {
            DrawCircle(x, y, radius, YELLOW);
        }
    }
};





// FIRST: Platforms class
class platforms {
public:
    float x;
    float y;
    int width;
    int height;

    bool blocking = true;

    // Set platform position and size
    void SetPlatform(float newX, float newY, int newWidth, int newHeight) {
        x = newX;
        y = newY;
        width = newWidth;
        height = newHeight;
    }

    // Draw platform
    void DrawPlatform() {
        DrawRectangle(x, y, width, height, BLUE);
    }

    // Check collision with player
    bool CheckCollision(float playerX, float playerY, float radius) {
        return (
            playerX + radius > x &&
            playerX - radius < x + width &&
            playerY + radius > y &&
            playerY - radius < y + height
        );
    }
};


// SECOND: Characters class
class Characters {
public:
    // Starting position
    float x = 325;
    float y = 735;

    float radius = 20;

    // Grid settings
    int cellSize = 50;
    int gridWidth = 700;
    int gridHeight = 700;
    int gridStartY = 60;

    // Check all platforms for collision
    bool HitObstacle(float nextX, float nextY, platforms* envItems, int envItemsLength) {

        for (int i = 0; i < envItemsLength; i++) {
            if (envItems[i].blocking &&
                envItems[i].CheckCollision(nextX, nextY, radius)) {

                return true;
            }
        }

        return false;
    }

    // Update player movement
    void UpdatePlayer(platforms* envItems, int envItemsLength) {

        float nextX = x;
        float nextY = y;

        // Horizontal movement
        if (IsKeyPressed(KEY_A)) nextX -= cellSize;
        if (IsKeyPressed(KEY_D)) nextX += cellSize;

        // Check horizontal collision
        if (!HitObstacle(nextX, y, envItems, envItemsLength) &&
            nextX >= radius && nextX <= gridWidth - radius) {

            x = nextX;
        }

        // Vertical movement
        if (IsKeyPressed(KEY_W)) nextY -= cellSize;
        if (IsKeyPressed(KEY_S)) nextY += cellSize;

        // Check vertical collision
        if (!HitObstacle(x, nextY, envItems, envItemsLength) &&
            nextY >= gridStartY + radius &&
            nextY <= gridStartY + gridHeight - radius) {

            y = nextY;
        }
    }

    // Draw player
    void DrawPerson() {
        DrawCircle(x, y, radius, GREEN);
    }
};


// THIRD: Grid class
class Grid {
public:
    // Grid settings
    int cellSize = 50;
    int columns = 14;
    int rows = 14;

    // Grid dimensions
    int gridWidth = columns * cellSize;
    int gridHeight = rows * cellSize;
    int gridStartY = 60;

    // Draw grid
    void DrawGrid() {

        // Vertical grid lines
        for (int x = 0; x <= gridWidth; x += cellSize) {
            DrawLine(x, gridStartY, x, gridStartY + gridHeight, LIGHTGRAY);
        }

        // Horizontal grid lines
        for (int y = 0; y <= gridHeight; y += cellSize) {
            DrawLine(0, gridStartY + y, gridWidth, gridStartY + y, LIGHTGRAY);
        }
    }
};


// FOURTH: Main
int main() {

    InitWindow(700, 820, "FoundationCode");
    SetTargetFPS(60);

    // Create objects
    Grid myGrid;
    Characters c1;

    platforms p1;
    platforms p2;
    // Set platform positions
    p1.SetPlatform(100, 610, 100, 50);
    p2.SetPlatform(400, 460, 100, 50);

    // Create platform array for collision detection
    platforms envItems[2] = {p1, p2};

    // Create projectiles
    Projectile bullets[50];

    // Game loop
    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(BLACK);

        // Game title
        DrawText("Foundation Game", 275, 25, 20, ORANGE);

        // Draw grid
        myGrid.DrawGrid();

        // Draw platforms
        p1.DrawPlatform();
        p2.DrawPlatform();

        // Update player movement and collision
        c1.UpdatePlayer(envItems, 2);

        // Draw player
        c1.DrawPerson();


// Shoot when E is pressed
if (IsKeyPressed(KEY_E)) {

    for (int i = 0; i < 50; i++) {

        if (!bullets[i].active) {

            bullets[i].Shoot(c1.x, c1.y);
            break;
        }
    }
}

// Update and draw projectiles
for (int i = 0; i < 50; i++) {

    bullets[i].Update();
    bullets[i].Draw();
}


        EndDrawing();
    }

    CloseWindow();

    return 0;
}


 // -- CommandLine needed to run Raylib -- 
    // echo 'eval "$(/opt/homebrew/bin/brew shellenv)"' >> ~/.zprofile
    // eval "$(/opt/homebrew/bin/brew shellenv)"   
    // pkg-config --version
    // clang++ game.cpp -o game $(pkg-config --cflags --libs raylib)
    // ./game