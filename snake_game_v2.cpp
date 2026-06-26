#include <raylib.h>
#include <deque>
#include <cstdlib>
#include <ctime>
#include <iostream>

// Game constants
const int SCREEN_WIDTH = 900;
const int SCREEN_HEIGHT = 600;
const int GRID_SIZE = 20;
const int BASE_FPS = 8; // Starting snake movement speed
const int MAX_FPS = 25; // Maximum speed (safety cap)
const int RENDER_FPS = 60; // Smooth rendering FPS
const int SPEED_INCREASE_INTERVAL = 30; // Increase speed every 30 points

// Direction enumeration
enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// Game screen states
enum GameScreenState {
    MENU,
    PLAYING,
    GAME_OVER,
    PAUSED
};

// Game state structure
struct GameState {
    std::deque<Vector2> snake;
    Vector2 food;
    Direction currentDirection;
    Direction nextDirection;
    int score;
    int currentFPS;
    bool gameOver;
    bool gamePaused;
    int moveCounter;
    GameScreenState screenState;
    int foodsEaten;
};

class SnakeGame {
private:
    GameState state;
    double timeSinceLastMove;
    double moveInterval;

public:
    SnakeGame() {
        state.currentDirection = RIGHT;
        state.nextDirection = RIGHT;
        state.score = 0;
        state.currentFPS = BASE_FPS;
        state.gameOver = false;
        state.gamePaused = false;
        state.moveCounter = 0;
        state.screenState = MENU;
        state.foodsEaten = 0;
        timeSinceLastMove = 0.0;
        updateMoveInterval();

        // Initialize snake in the middle
        // Head at center, body extends to the LEFT (opposite of movement direction RIGHT)
        state.snake.push_back({(float)(SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE, 
                               (float)(SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE});
        state.snake.push_back({(float)(SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE - GRID_SIZE, 
                               (float)(SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE});
        state.snake.push_back({(float)(SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE - 2 * GRID_SIZE, 
                               (float)(SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE});

        // Spawn first food
        spawnFood();
    }

    void updateMoveInterval() {
        moveInterval = 1.0 / state.currentFPS;
    }

    void updateDifficulty() {
        // Increase speed based on score
        int expectedFPS = BASE_FPS + (state.foodsEaten / SPEED_INCREASE_INTERVAL);
        state.currentFPS = (expectedFPS > MAX_FPS) ? MAX_FPS : expectedFPS;
        updateMoveInterval();
    }

    void spawnFood() {
        bool validPosition = false;
        while (!validPosition) {
            state.food.x = (float)(rand() % (SCREEN_WIDTH / GRID_SIZE)) * GRID_SIZE;
            state.food.y = (float)(rand() % (SCREEN_HEIGHT / GRID_SIZE)) * GRID_SIZE;

            validPosition = true;
            for (const auto& segment : state.snake) {
                if (segment.x == state.food.x && segment.y == state.food.y) {
                    validPosition = false;
                    break;
                }
            }
        }
    }

    void handleInput() {
        // Menu screen input
        if (state.screenState == MENU) {
            if (IsKeyPressed(KEY_SPACE)) {
                startGame();
            }
            return;
        }

        // Game over screen input
        if (state.screenState == GAME_OVER) {
            if (IsKeyPressed(KEY_R)) {
                resetGame();
            }
            if (IsKeyPressed(KEY_M)) {
                goToMenu();
            }
            return;
        }

        // Playing screen input
        if (state.screenState == PLAYING) {
            // Change direction based on input
            // Prevent 180-degree turns (snake can't go directly backwards)
            if (IsKeyPressed(KEY_UP) && state.currentDirection != DOWN) {
                state.nextDirection = UP;
            }
            else if (IsKeyPressed(KEY_DOWN) && state.currentDirection != UP) {
                state.nextDirection = DOWN;
            }
            else if (IsKeyPressed(KEY_LEFT) && state.currentDirection != RIGHT) {
                state.nextDirection = LEFT;
            }
            else if (IsKeyPressed(KEY_RIGHT) && state.currentDirection != LEFT) {
                state.nextDirection = RIGHT;
            }

            // Pause/Resume
            if (IsKeyPressed(KEY_SPACE)) {
                state.screenState = PAUSED;
            }
        }

        // Paused screen input
        if (state.screenState == PAUSED) {
            if (IsKeyPressed(KEY_SPACE)) {
                state.screenState = PLAYING;
            }
            if (IsKeyPressed(KEY_M)) {
                goToMenu();
            }
        }
    }

    void update() {
        if (state.screenState != PLAYING) {
            return;
        }

        timeSinceLastMove += GetFrameTime();

        if (timeSinceLastMove >= moveInterval) {
            timeSinceLastMove = 0.0;
            state.moveCounter++;

            // Apply direction change
            state.currentDirection = state.nextDirection;

            // Calculate new head position
            Vector2 newHead = state.snake[0];

            switch (state.currentDirection) {
                case UP:
                    newHead.y -= GRID_SIZE;
                    break;
                case DOWN:
                    newHead.y += GRID_SIZE;
                    break;
                case LEFT:
                    newHead.x -= GRID_SIZE;
                    break;
                case RIGHT:
                    newHead.x += GRID_SIZE;
                    break;
            }

            // Check wall collisions
            if (newHead.x < 0 || newHead.x >= SCREEN_WIDTH || 
                newHead.y < 0 || newHead.y >= SCREEN_HEIGHT) {
                endGame();
                return;
            }

            // Check self collision
            for (const auto& segment : state.snake) {
                if (newHead.x == segment.x && newHead.y == segment.y) {
                    endGame();
                    return;
                }
            }

            // Add new head
            state.snake.push_front(newHead);

            // Check food collision
            if (newHead.x == state.food.x && newHead.y == state.food.y) {
                state.score += 10;
                state.foodsEaten++;
                updateDifficulty();
                spawnFood();
            }
            else {
                // Remove tail if no food eaten
                state.snake.pop_back();
            }
        }
    }

    void draw() {
        BeginDrawing();
        ClearBackground(Color{20, 20, 30, 255}); // Dark background

        // Draw grid (optional, for better visuals)
        drawGrid();

        // Draw based on screen state
        if (state.screenState == MENU) {
            drawMenuScreen();
        }
        else if (state.screenState == PAUSED) {
            drawPausedScreen();
        }
        else if (state.screenState == GAME_OVER) {
            drawGameOverScreen();
        }
        else {
            // Draw food
            DrawRectangle((int)state.food.x + 2, (int)state.food.y + 2, 
                          GRID_SIZE - 4, GRID_SIZE - 4, Color{255, 100, 100, 255}); // Red food

            // Draw snake
            for (size_t i = 0; i < state.snake.size(); i++) {
                Color snakeColor;
                if (i == 0) {
                    // Head - brighter green
                    snakeColor = Color{100, 255, 100, 255};
                }
                else if (i < 3) {
                    // Body gradient
                    snakeColor = Color{80, 200, 80, 255};
                }
                else {
                    // Tail
                    snakeColor = Color{60, 150, 60, 255};
                }

                DrawRectangle((int)state.snake[i].x + 1, (int)state.snake[i].y + 1, 
                              GRID_SIZE - 2, GRID_SIZE - 2, snakeColor);
            }

            // Draw UI
            drawGameUI();
        }

        EndDrawing();
    }

    void drawMenuScreen() {
        // Draw semi-transparent overlay
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{0, 0, 0, 100});
        
        // Draw title
        DrawText("SNAKE GAME", SCREEN_WIDTH / 2 - 200, 100, 80, YELLOW);
        
        // Draw subtitle
        DrawText("Classic Snake Gameplay", SCREEN_WIDTH / 2 - 180, 200, 30, LIGHTGRAY);
        
        // Draw instructions
        DrawText("Press SPACE to Start", SCREEN_WIDTH / 2 - 180, SCREEN_HEIGHT / 2, 40, GREEN);
        
        // Draw features
        DrawText("Features:", 50, 380, 25, YELLOW);
        DrawText("- Speed increases as you eat more food", 80, 420, 20, WHITE);
        DrawText("- Arrow Keys to move", 80, 450, 20, WHITE);
        DrawText("- SPACE to pause during game", 80, 480, 20, WHITE);
        DrawText("- Try to get the highest score!", 80, 510, 20, WHITE);
    }

    void drawPausedScreen() {
        // Draw game
        // Food
        DrawRectangle((int)state.food.x + 2, (int)state.food.y + 2, 
                      GRID_SIZE - 4, GRID_SIZE - 4, Color{255, 100, 100, 255});

        // Snake
        for (size_t i = 0; i < state.snake.size(); i++) {
            Color snakeColor;
            if (i == 0) {
                snakeColor = Color{100, 255, 100, 255};
            }
            else if (i < 3) {
                snakeColor = Color{80, 200, 80, 255};
            }
            else {
                snakeColor = Color{60, 150, 60, 255};
            }
            DrawRectangle((int)state.snake[i].x + 1, (int)state.snake[i].y + 1, 
                          GRID_SIZE - 2, GRID_SIZE - 2, snakeColor);
        }

        // Draw pause overlay
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{0, 0, 0, 150});
        DrawText("PAUSED", SCREEN_WIDTH / 2 - 120, SCREEN_HEIGHT / 2 - 60, 70, YELLOW);
        DrawText("Press SPACE to resume", SCREEN_WIDTH / 2 - 180, SCREEN_HEIGHT / 2 + 30, 25, WHITE);
        DrawText("Press M for Menu", SCREEN_WIDTH / 2 - 140, SCREEN_HEIGHT / 2 + 80, 25, WHITE);

        // Draw current score
        DrawText(TextFormat("Score: %d", state.score), 20, 20, 30, YELLOW);
        DrawText(TextFormat("Speed Level: %d", state.currentFPS - BASE_FPS + 1), 20, 60, 20, LIGHTGRAY);
    }

    void drawGameOverScreen() {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{0, 0, 0, 200});
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - 220, SCREEN_HEIGHT / 2 - 100, 80, RED);
        DrawText(TextFormat("Final Score: %d", state.score), 
                SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 10, 50, YELLOW);
        DrawText(TextFormat("Foods Eaten: %d", state.foodsEaten), 
                SCREEN_WIDTH / 2 - 180, SCREEN_HEIGHT / 2 + 60, 35, SKYBLUE);
        DrawText(TextFormat("Speed Level Reached: %d", state.currentFPS - BASE_FPS + 1), 
                SCREEN_WIDTH / 2 - 250, SCREEN_HEIGHT / 2 + 120, 30, LIGHTGRAY);
        DrawText("Press R to restart | Press M for Menu", 
                SCREEN_WIDTH / 2 - 250, SCREEN_HEIGHT / 2 + 200, 25, WHITE);
    }

    void drawGameUI() {
        // Draw score
        DrawText(TextFormat("Score: %d", state.score), 20, 20, 30, YELLOW);

        // Draw current speed level
        int speedLevel = state.currentFPS - BASE_FPS + 1;
        DrawText(TextFormat("Speed Level: %d", speedLevel), 20, 60, 20, LIGHTGRAY);
        DrawText(TextFormat("Next level at: %d points", (speedLevel) * SPEED_INCREASE_INTERVAL), 
                20, 85, 16, SKYBLUE);

        // Draw food counter
        DrawText(TextFormat("Foods: %d", state.foodsEaten), 20, 110, 20, LIME);

        // Draw controls info
        DrawText("Arrow Keys: Move | SPACE: Pause | M: Menu", 20, SCREEN_HEIGHT - 40, 18, LIGHTGRAY);
    }

    void drawGrid() {
        // Draw subtle grid lines
        for (int i = 0; i <= SCREEN_WIDTH; i += GRID_SIZE) {
            DrawLine(i, 0, i, SCREEN_HEIGHT, Color{60, 60, 70, 100});
        }
        for (int i = 0; i <= SCREEN_HEIGHT; i += GRID_SIZE) {
            DrawLine(0, i, SCREEN_WIDTH, i, Color{60, 60, 70, 100});
        }
    }

    void startGame() {
        state.screenState = PLAYING;
        state.gamePaused = false;
    }

    void endGame() {
        state.screenState = GAME_OVER;
        state.gameOver = true;
    }

    void goToMenu() {
        resetGame();
        state.screenState = MENU;
    }

    void resetGame() {
        state.snake.clear();
        state.currentDirection = RIGHT;
        state.nextDirection = RIGHT;
        state.score = 0;
        state.currentFPS = BASE_FPS;
        state.gameOver = false;
        state.gamePaused = false;
        state.moveCounter = 0;
        state.foodsEaten = 0;
        state.screenState = MENU;
        timeSinceLastMove = 0.0;
        updateMoveInterval();

        // Reinitialize snake
        state.snake.push_back({(float)(SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE, 
                               (float)(SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE});
        state.snake.push_back({(float)(SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE - GRID_SIZE, 
                               (float)(SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE});
        state.snake.push_back({(float)(SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE - 2 * GRID_SIZE, 
                               (float)(SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE});

        spawnFood();
    }

    void run() {
        InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Game - Progressive Difficulty");
        SetTargetFPS(RENDER_FPS); // Smooth 60 FPS rendering

        while (!WindowShouldClose()) {
            handleInput();
            update();
            draw();
        }

        CloseWindow();
    }
};

int main() {
    srand((unsigned)time(NULL));

    SnakeGame game;
    game.run();

    return 0;
}
