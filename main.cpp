#include <raylib.h>
#include <random>
#include <vector>

const int width = 500;
const int heigth = 600;
const char *title = "Snake";

#define MAX_BODY_PARTS 200
#define SEGMENT_DISTANCE 25.0f
#define SPEED 100.0f
#define MAX_FRUITS 10
#define BODY_COLOR GetColor(0x7d2525ff)
#define HEAD_COLOR GetColor(0xff592fff)
#define GRASS_COLOR GetColor(0xd3ff80ff)

Vector2 previousPositions[MAX_BODY_PARTS];
int positionCount = 0;
int bodyParts = 3;

float dirX = 0;
float dirY = 0;
int Score = 0;

int fruitAmount = 0;

static float pendingDirX = 0.0f;
static float pendingDirY = 0.0f;
static bool hasPendingDirection = false;

Vector2 position = Vector2{150.0f, 150.0f};
float fruitSpawnTimer = 0.0f;
float FRUIT_SPAWN_DELAY = 2.0f;

void SpawnFruits() {
	fruitSpawnTimer += GetFrameTime();
	if (fruitSpawnTimer >= FRUIT_SPAWN_DELAY && fruitAmount < MAX_FRUITS) {
		std::random_device rd;
		std::uniform_real_distribution<float> ydist(1,heigth - 10);
		std::uniform_real_distribution<float> xdist(1, width - 10);

		Vector2 fruitPos = Vector2{xdist(rd), ydist(rd)};
		DrawCircleV(fruitPos, 15.0f, BLUE);
		fruitAmount++;
		fruitSpawnTimer = 0.0f;
	}
}

void HandleSnakeInput() {
	if (IsKeyPressed(KEY_D) && dirX != -1.0f) {
			pendingDirX = 1.0f;
			pendingDirY = 0.0f;
			hasPendingDirection = true;
	}
	else if (IsKeyPressed(KEY_A) && dirX != 1.0f) {
			pendingDirX = -1.0f;
			pendingDirY = 0.0f;
			hasPendingDirection = true;
	}
	else if (IsKeyPressed(KEY_W) && dirY != 1.0f) {
			pendingDirX = 0.0f;
			pendingDirY = -1.0f;
			hasPendingDirection = true;
	}
	else if (IsKeyPressed(KEY_S) && dirY != -1.0f) {
			pendingDirX = 0.0f;
			pendingDirY = 1.0f;
			hasPendingDirection = true;
	}
}

void UpdateSnake() {
  float moveAmount = GetFrameTime() * SPEED;


  static float distanceMoved = 0;
  distanceMoved += moveAmount;

  // Todo: Fix the annoying delay

  if (distanceMoved >= SEGMENT_DISTANCE) {

		if (hasPendingDirection) {
			if (!(dirX == -pendingDirX && dirY == -pendingDirY)) {
				dirX = pendingDirX;
				dirY = pendingDirY;
			}
			hasPendingDirection = false;
		}

		position.x += dirX * SEGMENT_DISTANCE;
		position.y += dirY * SEGMENT_DISTANCE;

    for (int i = positionCount; i > 0; i--) {
      previousPositions[i] = previousPositions[i - 1];
    }
    previousPositions[0] = position;
    positionCount = std::min(positionCount + 1, bodyParts + 1);

    distanceMoved -= SEGMENT_DISTANCE;
  }
}

void DrawSnake() {
  for (int i = 1; i <= bodyParts; i++) {
    if (i < positionCount) {
      DrawRectangleV(previousPositions[i], Vector2{25.0f, 25.0f}, BODY_COLOR);
    }
  }

  DrawRectangleV(position, Vector2{25.0f, 25.0f}, HEAD_COLOR);
}

int main() {

  InitWindow(width, heigth, title);
  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    ClearBackground(GRASS_COLOR);

		HandleSnakeInput();

    UpdateSnake();

    BeginDrawing();

		SpawnFruits();

    DrawText(TextFormat("Score: %03i", Score), 5.0f, 10.0f, 20, BLACK);

    DrawSnake();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
