#include "raylib.h"
#include <algorithm>
#include <vector>

// enums for player state and direction. for sprite animations.
enum PlayerState {
  PLAYER_IDLE,
  PLAYER_JUMPING,
  PLAYER_SPLITS,
};
enum PlayerDirection {
  FACING_LEFT,
  FACING_RIGHT,
};

// Struct containing player variables
struct Player {
  Vector2 position;
  Vector2 velocity;
  Vector2 size;
  Rectangle collider;
  bool isGrounded;
  Vector2 spawnPoint;
  PlayerState state;
  PlayerDirection direction;
};

struct Bullet {
  Vector2 position;
  Vector2 velocity;
  Vector2 size;
  bool hasHit;
};

struct Enemy {
  Vector2 position;
  Vector2 size;
  int health;
  bool isAlive;
};

// Program main entry point
int main(void) {

  // Initialization of game and player variables
  const int screenWidth = 800;
  const int screenHeight = 500;

  std::vector<Rectangle> platforms{
      {0, 400, 600, 3000},      {0, 100, 300, 50},      {900, 400, 300, 3000},
      {1400, 250, 200, 3000},   {1800, 100, 200, 3000}, {2500, 800, 500, 3000},
      {3300, 750, 200, 600},    {3800, 700, 200, 2000}, {4000, 700, 800, 500},
      {4000, 1350, 2700, 1000}, {4600, 1100, 600, 100}, {4800, 550, 200, 30},
      {5200, 400, 200, 30},     {5600, 250, 200, 30},   {6000, 250, 100, 1000},
      {6100, 250, 700, 250},    {6700, 600, 100, 1200}, {5200, 100, 200, 30},
      {4800, -50, 200, 30},     {4400, -150, 200, 30},  {3700, -250, 500, 50},
      {3200, -250, 200, 50},    {2600, -250, 300, 50},  {1400, -300, 900, 100},
      {700, -400, 500, 30},     {6100, 1200, 500, 50},  {6100, 1150, 125, 50},
      {6500, 1000, 200, 50},    {6625, 880, 75, 120},   {6500, 725, 100, 50},
      {6100, 650, 75, 50},      {6800, 600, 300, 50},   {6800, 450, 50, 50},
      {7100, 350, 800, 50},     {8200, 350, 300, 2000}, {8700, 250, 300, 2500},
      {9200, 150, 300, 3000},   {9800, 150, 200, 3000}, {10200, 350, 600, 50},
      {10000, 275, 100, 125},   {10000, 600, 700, 50},  {10100, 150, 1000, 50}};

  InitWindow(screenWidth, screenHeight, "Bret The Bounty Hunter");

  Image surfaceTile =
      LoadImage("assets/textures/Planet_flergon_rock_surface_tile.png");
  Texture2D surfaceTexture = LoadTextureFromImage(surfaceTile);
  UnloadImage(surfaceTile);

  Image underneathTile =
      LoadImage("assets/textures/Planet_flergon_rock_tile.png");
  Texture2D underneathTexture = LoadTextureFromImage(underneathTile);
  UnloadImage(underneathTile);

  Image Background =
      LoadImage("assets/textures/Planet_flergon_background_2.png");
  Texture2D backgroundTexture = LoadTextureFromImage(Background);
  UnloadImage(Background);

  Image playerSprite =
      LoadImage("assets/textures/Bret_character_sprite_sheet.png");
  Texture2D playerTexture = LoadTextureFromImage(playerSprite);
  UnloadImage(playerSprite);

  Player player;
  player.position = {80, 320};
  player.velocity = {0, 0};
  player.size = {94, 80};
  player.isGrounded = false; // is false until player touches platform
  player.spawnPoint = {80, 320};
  player.state = PLAYER_IDLE;
  player.direction = FACING_RIGHT;

  int frameIndex = 0;
  float xCoordinateOfSpriteSheet = frameIndex * 64;

  std::vector<Enemy> enemies{{{350, 320}, {50, 80}, 100, true},
                             {{450, 320}, {50, 80}, 100, true},
                             {{550, 320}, {50, 80}, 100, true}};

  std::vector<Bullet> bullets;

  const float speed = 300.0;
  const float jump = -600.0;
  const float gravity = 1000.0;

  const float bulletSpeed = 750.0;
  const float fireRate = 0.25;
  float fireTimer = 0.0;

  SetTargetFPS(60); // Set game to run at 60 FPS

  // Camera Initialization
  Camera2D camera = {0};
  camera.target = (Vector2){400, player.position.y + 25};
  camera.offset = (Vector2){400, 250};
  camera.rotation = 0;
  camera.zoom = 1;

  // Main Game Loop
  while (!WindowShouldClose()) // Detect Window close button or ESC key
  {
    // Insert varibles here

    // Player Movement

    float deltaTime = GetFrameTime(); // temporary variables outside struct
    float previousRightSideOfPlayer = player.position.x + player.size.x;
    float previousLeftSideOfPlayer = player.position.x;

    if (IsKeyDown(KEY_RIGHT) && player.state == PLAYER_SPLITS &&
        player.direction == FACING_LEFT) {
      player.direction = FACING_RIGHT;
    }

    if (IsKeyDown(KEY_LEFT) && player.state == PLAYER_SPLITS &&
        player.direction == FACING_RIGHT) {
      player.direction = FACING_LEFT;
    }

    if (IsKeyDown(KEY_RIGHT) && player.state != PLAYER_SPLITS) {
      player.direction = FACING_RIGHT;
      player.position.x = player.position.x + deltaTime * speed;
    }

    if (IsKeyDown(KEY_LEFT) && player.state != PLAYER_SPLITS) {
      player.direction = FACING_LEFT;
      player.position.x = player.position.x + deltaTime * -speed;
    }

    // Bottom Edge of player for detection with platform
    if (player.position.x <= 0) { // sets left boundary
      player.position.x = 0;
    }

    // player collision detection
    player.collider.x = player.position.x;
    player.collider.y = player.position.y;
    player.collider.width = player.size.x;
    player.collider.height = player.size.y;

    player.isGrounded = false; // player only grounded on platform

    float currentRightSideOfPlayer = player.position.x + player.size.x;
    float currentLeftSideOfPlayer = player.position.x;

    // Conditions for not passing through sides of platform
    for (Rectangle platform : platforms) {
      if (CheckCollisionRecs(player.collider, platform)) {
        if (previousRightSideOfPlayer <= platform.x &&
            currentRightSideOfPlayer >= platform.x &&
            player.position.y + player.size.y >= platform.y &&
            player.position.y <= platform.y + platform.height &&
            player.position.x >= 0) {

          player.position.x = platform.x - player.size.x;
        }
      }
      if (CheckCollisionRecs(player.collider, platform)) {
        if (previousLeftSideOfPlayer >= platform.x + platform.width &&
            currentLeftSideOfPlayer <= platform.x + platform.width &&
            player.position.y + player.size.y >= platform.y &&
            player.position.y <= platform.y + platform.height &&
            player.position.x >= 0) {

          player.position.x = platform.x + platform.width;
        }
      }
    }

    float previousBottomOfPlayer = player.position.y + player.size.y;
    float previousTopOfPlayer = player.position.y;

    // Gravity
    player.velocity.y =
        player.velocity.y +
        (deltaTime * gravity); // sets constant downward Velocity.

    player.position.y = player.position.y + (player.velocity.y * deltaTime);

    float currentBottomOfPlayer = player.position.y + player.size.y;
    float currentTopOfPlayer = player.position.y;

    player.collider.x = player.position.x;
    player.collider.y = player.position.y;
    player.collider.width = player.size.x;
    player.collider.height = player.size.y;

    // Conditions for not passing through top and bottom of platform
    for (Rectangle platform : platforms) {
      if (CheckCollisionRecs(player.collider, platform)) {
        if (previousBottomOfPlayer <= platform.y &&
            currentBottomOfPlayer >= platform.y &&
            player.position.x + player.size.x >= platform.x &&
            player.position.x <= platform.x + platform.width &&
            player.velocity.y >= 0) {
          player.velocity.y = 0;
          player.position.y = platform.y - player.size.y;
          player.isGrounded = true;
        }
      }
      if (CheckCollisionRecs(player.collider, platform)) {
        if (previousTopOfPlayer >= platform.y + platform.height &&
            currentTopOfPlayer <= platform.y + platform.height &&
            player.position.x + player.size.x >= platform.x &&
            player.position.x <= platform.x + platform.width &&
            player.velocity.y <= 0) {

          player.velocity.y = 0;
          player.position.y = platform.y + platform.height;
          player.isGrounded = false;
        }
      }
    }

    // Idle
    if (player.isGrounded == true) {
      player.state = PLAYER_IDLE;
    }

    // Jumping
    if (IsKeyPressed(KEY_SPACE) && player.isGrounded) {
      player.state = PLAYER_JUMPING;
      player.velocity.y = jump;
      player.isGrounded = false;
    }

    // Splits
    if (IsKeyDown(KEY_DOWN) && player.isGrounded) {
      player.state = PLAYER_SPLITS;
      player.velocity.y = 0;
      player.velocity.x = 0;
      player.position.x = player.position.x;
      player.position.y = player.position.y;
      player.isGrounded = true;
    }

    if (IsKeyReleased(KEY_DOWN)) {
      player.state = PLAYER_IDLE;
    }

    // Bullet firing

    fireTimer += deltaTime;

    if (IsKeyDown(KEY_S) && fireTimer >= fireRate &&
        player.direction == FACING_RIGHT) {
      Bullet bullet;
      bullet.position = {player.position.x + 80, player.position.y + 27};
      bullet.velocity = {bulletSpeed, 0};
      bullet.size = {24, 4};
      bullet.hasHit = false;

      fireTimer = 0;

      bullets.push_back(bullet);
    }

    if (IsKeyDown(KEY_S) && fireTimer >= fireRate &&
        player.direction == FACING_LEFT) {
      Bullet bullet;
      bullet.position = {player.position.x - 10, player.position.y + 27};
      bullet.velocity = {-bulletSpeed, 0};
      bullet.size = {24, 4};
      bullet.hasHit = false;

      fireTimer = 0;

      bullets.push_back(bullet);
    }

    // loops over all bullets and checks collision with platforms
    for (Bullet &bullet : bullets) {
      bullet.position.x = bullet.position.x + bullet.velocity.x * deltaTime;
      Rectangle bulletCollider = {bullet.position.x, bullet.position.y,
                                  bullet.size.x, bullet.size.y};

      for (Rectangle platform : platforms) {
        if (CheckCollisionRecs(bulletCollider, platform)) {
          bullet.hasHit = true;
          break;
        }
      }

      for (Enemy &enemy : enemies) {
        Rectangle enemyCollider = {enemy.position.x, enemy.position.y,
                                   enemy.size.x, enemy.size.y};
        if (CheckCollisionRecs(bulletCollider, enemyCollider) &&
            bullet.hasHit == false && enemy.isAlive == true) {
          bullet.hasHit = true;
          enemy.health -= 20;

          if (enemy.health <= 0 && enemy.isAlive == true) {
            enemy.isAlive = false;
          }

          break;
        }
      }
    }

    // lambda function to pass through std::remove_if()

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                 [](Bullet bullet) { return bullet.hasHit; }),
                  bullets.end());

    // Respawn Condition
    if (player.position.y + player.size.y > 4000) {
      player.position = player.spawnPoint;
      player.velocity.y = 0;
    }
    // Camera target follows player. updated camera to work inside game loop
    camera.target = (Vector2){400, player.position.y + 40};
    camera.offset = (Vector2){400, 250};
    camera.rotation = 0;
    camera.zoom = 1;

    // Camera dead zone at spawn point. camera picks up player as they moce
    // right
    if (player.position.x >= 360) {
      camera.target.x = player.position.x + 40;
    }

    // Camera stops in y direction so player falls to death off screen
    if (player.position.y >= 2000) {
      camera.target.y = 1920;
    }

    // Tells game what sprite to draw. ie what frame of sprite sheet to use
    if (player.state == PLAYER_IDLE && player.direction == FACING_RIGHT) {
      frameIndex = 0;
      xCoordinateOfSpriteSheet = frameIndex * 64;
    }
    if (player.state == PLAYER_IDLE && player.direction == FACING_LEFT) {
      frameIndex = 1;
      xCoordinateOfSpriteSheet = frameIndex * 64;
    }
    if (player.state == PLAYER_JUMPING && player.direction == FACING_RIGHT) {
      frameIndex = 2;
      xCoordinateOfSpriteSheet = frameIndex * 64;
    }
    if (player.state == PLAYER_JUMPING && player.direction == FACING_LEFT) {
      frameIndex = 3;
      xCoordinateOfSpriteSheet = frameIndex * 64;
    }
    if (player.state == PLAYER_SPLITS && player.direction == FACING_RIGHT) {
      frameIndex = 4;
      xCoordinateOfSpriteSheet = frameIndex * 64;
    }
    if (player.state == PLAYER_SPLITS && player.direction == FACING_LEFT) {
      frameIndex = 5;
      xCoordinateOfSpriteSheet = frameIndex * 64;
    }

    // Draw

    BeginDrawing();

    DrawTexturePro(backgroundTexture, {0, 0, 800, 500},
                   {0, 0, screenWidth, screenHeight}, {0, 0}, 0, WHITE);

    DrawText("Planet Flergon", 50, 30, 20, GRAY);

    BeginMode2D(camera);

    // Making textures fit platform size
    for (Rectangle platform : platforms) {

      float surfaceHeight = std::min(64.0f, platform.height);

      for (float xOffset = 0.0f; xOffset < platform.width; xOffset += 64) {

        DrawTexturePro(
            surfaceTexture,
            {0, 0, std::min(64.0f, platform.width - xOffset), surfaceHeight},
            {platform.x + xOffset, platform.y,
             std::min(64.0f, platform.width - xOffset), surfaceHeight},
            {0, 0}, 0, WHITE);
      }

      float xOffset = 0.0;

      for (float yOffset = surfaceHeight; yOffset < platform.height;
           yOffset += 64)
        for (xOffset = 0; xOffset < platform.width; xOffset += 64)

          DrawTexturePro(underneathTexture,
                         {0, 0, std::min(64.0f, platform.width - xOffset),
                          std::min(64.0f, platform.height - yOffset)},
                         {platform.x + xOffset, platform.y + yOffset,
                          std::min(64.0f, platform.width - xOffset),
                          std::min(64.0f, platform.height - yOffset)},
                         {0, 0}, 0, WHITE);
    }

    // for (Rectangle platform : platforms) {
    // DrawRectangleRec(platform, DARKGRAY);
    //}

    // DrawRectangleV(
    // player.position, player.size,
    // BLUE);// Draws Chaeacter as rectangle. need V at the end as
    //  we've put. also note the {50, 50}. Because we used one
    //  the vector Player position for the position on the
    //  screen, the characters size also needs to be one
    //  argument. the position in as the vector PlayerPosition
    //

    DrawTexturePro(playerTexture, {xCoordinateOfSpriteSheet, 0, 64, 50},
                   {player.position.x, player.position.y, 94, 80}, {0, 0}, 0,
                   WHITE);

    for (Bullet &bullet : bullets) {
      DrawRectangleV(bullet.position, bullet.size, BLUE);
    }

    for (Enemy &enemy : enemies) {
      if (enemy.isAlive == true) {
        DrawRectangleV(enemy.position, enemy.size, RED);
      }
    }

    EndMode2D();

    EndDrawing();
  }
  // De-Initialization
  UnloadTexture(underneathTexture);
  UnloadTexture(surfaceTexture);
  UnloadTexture(backgroundTexture);
  UnloadTexture(playerTexture);

  CloseWindow();

  return 0;
}
