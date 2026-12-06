#include "raylib.h" 
#include <iostream>

using namespace std;

class GameObject {
public:
    float x = 0;
    float y = 0;
    float radius = 15;
    bool active = true;
  
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual ~GameObject() {}

};

class Projectile: public GameObject {
    public:

    float speed = 8;
   
    Projectile() {
        radius = 6;
        active = false;
    }


    void Shoot(float startX, float startY) {
            x = startX;
            y = startY;
            active = true;



    }

    void Update() override {
// Move projectile right
        if(active) {
            y -=speed;

        }
 // Remove projectile when it leaves the screen
        if(y < 0) {
            active = false;
        }
    }

    // Draw projectile
    void Draw() override {
        if(active) {
            DrawCircle(x, y, radius, YELLOW);
        }
    }

};

class Platforms: public GameObject {
    public:
  int height = 0;
  int width= 0;

  bool blocking = true;

    // Set platform position and size
    void SetPlatform(float newX, float newY, int newWidth, int newHeight) {
        x = newX;
        y = newY;
        width = newWidth;
        height = newHeight;
    }

    void Update() override {}

    // Draw platform
    void Draw() override {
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
class Characters: public GameObject {
public:
// Grid settings
   
 int cellSize = 50;
    int gridWidth = 700;
    int gridHeight = 700;
    int gridStartY = 60;

    

    Platforms* envItems = nullptr;
    int envItemsLength = 0;


// Starting position
    Characters() {
     x = 325;
     y = 735;
    radius = 20;

    }


    // Check all platforms for collision
    bool HitObstacle(float nextX, float nextY) {

        for (int i = 0; i < envItemsLength; i++) {
            if (envItems[i].blocking &&
                envItems[i].CheckCollision(nextX, nextY, radius)) {

                return true;
            }
        }

        return false;
    }

    
    // Update player movement
    void Update() override {

        float nextX = x;
        float nextY = y;

        // Horizontal movement
        if (IsKeyPressed(KEY_A)) nextX -= cellSize;
        if (IsKeyPressed(KEY_D)) nextX += cellSize;

        // Check horizontal collision
        if (!HitObstacle(nextX, y) &&
            nextX >= radius && nextX <= gridWidth - radius) {

            x = nextX;
    
     }

        // Vertical movement
        if (IsKeyPressed(KEY_W)) nextY -= cellSize;
        if (IsKeyPressed(KEY_S)) nextY += cellSize;

        // Check vertical collision
        if (!HitObstacle(x, nextY) &&
            nextY <= gridStartY + gridHeight - radius) {

            y = nextY;
        }
    };

    

    // Draw player
    void Draw() override {
        DrawCircle(x, y, radius, GREEN);
    };

};


// THIRD: Grid class
class Grid: public GameObject {
public:
    // Grid settings
    int cellSize = 50;
    int columns = 14;
    int rows = 14;

    // Grid dimensions
    int gridWidth = columns * cellSize;
    int gridHeight = rows * cellSize;
    int gridStartY = 60;

    void Update() override {}

    // Draw grid
    void Draw() override {
    
        // Vertical grid lines
        for (int lineX= 0; lineX <= gridWidth; lineX += cellSize) {
            DrawLine(lineX, gridStartY, lineX, gridStartY + gridHeight, LIGHTGRAY);
    }

        // Horizontal grid lines
        for (int lineY = 0; lineY <= gridHeight; lineY += cellSize) {
            DrawLine(0, gridStartY + lineY, gridWidth, gridStartY + lineY, LIGHTGRAY);
        }
    }
    

};

class FallingCollision: public GameObject {
    public:
        float speed = 8;
        float size = 24;

        FallingCollision() {
            active = false;
        }

    void Spawn(float startX, float startY) {
        x = startX;
        y = startY;

        active = true;
    }

    void Update() override {
        if(active) {
            y += speed;
            if(y > 820) active = false;
        }
    }

    void Draw() override {
        if(active) DrawRectangle(x, y, size, size, RED);
    }

    bool HitsPlayer(float px, float py, float pr) {
        if(!active) return false;
        Rectangle box  = {x, y, (float) size, (float)size };
        return CheckCollisionCircleRec(Vector2{px, py}, pr, box);
    }
};


// FOURTH: Main
int main() {

    InitWindow(700, 820, "FoundationCode");
    SetTargetFPS(60);

    // Create objects
    Grid myGrid;
    Characters c1;

    Platforms p1;
    Platforms p2;
    // Set platform positions
    p1.SetPlatform(100, 610, 100, 50);
    p2.SetPlatform(400, 460, 100, 50);

    // Create platform array for collision detection
    Platforms envItems[2] = {p1, p2};

    // Create projectiles
    Projectile bullets[50];

    FallingCollision collisons[10];
    float spawnTimer = 0.0f;

    c1.envItems = envItems;
    c1.envItemsLength = 2;

    // Game loop
    while (!WindowShouldClose()) {
        // Update player movement and collision
        c1.Update();


        spawnTimer += GetFrameTime();
        if(spawnTimer > 1.0f) {
            spawnTimer = 0.0f;
            for(int i = 0; i < 10; i++) {
                if(!collisons[i]. active) {
                    collisons[i].Spawn(50 * GetRandomValue(0, 13) + 13, 60);
                    break;
                }
            }
        }

        for(int i = 0; i < 10; i++) {
            collisons[i].Update();
            if (collisons[i].HitsPlayer(c1.x, c1.y, c1.radius)) {
                c1.x = 325;
                c1.y = 735;
                for (int j = 0; j < 10; j++) collisons[j].active = false;
                break;
            }
        }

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
}


        BeginDrawing();
        ClearBackground(BLACK);

        // Game title
        DrawText("Foundation Game", 275, 25, 20, ORANGE);

        // Draw grid
        myGrid.Draw();

        // Draw platforms
       for (int i = 0; i < 2; i++) {
         envItems[i].Draw();
       }
       
        // Draw player
        c1.Draw();


        for(int i = 0; i < 10; i++) collisons[i].Draw(); //Draw collisons

        for(int i = 0; i < 50; i++) bullets[i].Draw();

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

    //Windows
   // g++ game.cpp -o game.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm