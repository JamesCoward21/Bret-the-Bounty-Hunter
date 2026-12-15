#include "raylib.h"
#include <algorithm>
#include <vector>

// enums for player state and direction. for sprite animations.
enum PlayerState {
  PLAYER_IDLE,
  PLAYER_JUMPING,
  PLAYER_SPLITS,
  PLAYER_WALKING,
};
enum PlayerDirection {
  FACING_LEFT,
  FACING_RIGHT,
  KNOCKBACK_LEFT,
  KNOCKBACK_RIGHT,
};

enum EnemyState {
  ENEMY_IDLE,
  ENEMY_WALKING,
  ENEMY_ATTACKING,
};

enum EnemyDirection {
  ENEMY_FACING_RIGHT,
  ENEMY_FACING_LEFT,
};

enum FlerghoondState {
  FLERGHOOND_IDLE,
  FLERGHOOND_WALKING,
};

enum FlerghoondDirection {
  FLERGHOOND_FACING_RIGHT,
  FLERGHOOND_FACING_LEFT,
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
  int health;
  PlayerDirection knockbackDirection;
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
  Vector2 velocity;
  int health;
  bool isAlive;
  EnemyState state;
  EnemyDirection direction;
  bool hasDetectedPlayer;
  int EnemyWalkingframeIndex;
  float flooberWalkingAnimationTimer;
  int EnemyAttackingframeIndex;
  float flooberAttackingAnimationTimer;
  float flooberAttackCooldown;
  float flooberAttackCooldownDuration;
};

struct Flerghoond {
  Vector2 position;
  Vector2 size;
  Vector2 velocity;
  int health;
  bool isAlive;
  FlerghoondState state;
  FlerghoondDirection direction;
  bool hasDetectedPlayer;
  int flerghoondWalkingframeIndex;
  float flerghoondWalkingAnimationTimer;
  float flerghoondAttackCooldown;
  float flerghoondAttackCooldownDuration;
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

  Image flooberSprite =
      LoadImage("assets/textures/Flergonian_floober_sprite_sheet.png");
  Texture2D flooberTexture = LoadTextureFromImage(flooberSprite);
  UnloadImage(flooberSprite);

  Image bretWalkingAnimationSprites =
      LoadImage("assets/textures/Bret_walking_animation_sprite_sheet.png");
  Texture2D bretWalkingAnimationTextures =
      LoadTextureFromImage(bretWalkingAnimationSprites);
  UnloadImage(bretWalkingAnimationSprites);

  Image flooberWalkingAnimationSprites =
      LoadImage("assets/textures/floober_walking_animation_sprite_sheet.png");
  Texture2D flooberWalkingAnimationTextures =
      LoadTextureFromImage(flooberWalkingAnimationSprites);
  UnloadImage(flooberWalkingAnimationSprites);

  Image flooberAttackingAnimationSprites =
      LoadImage("assets/textures/floober_attacking_animation_sprite_sheet.png");
  Texture2D flooberAttackingAnimationTextures =
      LoadTextureFromImage(flooberAttackingAnimationSprites);
  UnloadImage(flooberAttackingAnimationSprites);

  Image playerHealthBar = LoadImage("assets/textures/player_healthbar.png");
  Texture2D playerHealthBarTexture = LoadTextureFromImage(playerHealthBar);
  UnloadImage(playerHealthBar);

  Image flerghoondWalkingAnimationSprites =
      LoadImage("assets/textures/flerghoond_walking_animation.png");
  Texture2D flerghoondWalkingAnimationTextures =
      LoadTextureFromImage(flerghoondWalkingAnimationSprites);
  UnloadImage(flerghoondWalkingAnimationSprites);

  Player player;
  player.position = {80, 320};
  player.velocity = {0, 0};
  player.size = {94, 80};
  player.isGrounded = false; // is false until player touches platform
  player.spawnPoint = {80, 320};
  player.state = PLAYER_IDLE;
  player.direction = FACING_RIGHT;
  player.health = 100;
  player.knockbackDirection = KNOCKBACK_LEFT;

  float damageCooldown = 0.0;
  float damageCooldownDuration = 0.75; // time until player can be damaged again
  float knockbackCooldown = 0.0;
  float knockbackCooldownDuration =
      0.4;                    // time until player can be knocked back again
  float knockbackTimer = 0.0; // how long knockback movement lasts for

  int PlayerframeIndex = 0;
  float xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;

  int PlayerWalkingframeIndex = 0;
  float xCoordinateOfWalkingAnimationSpriteSheet =
      PlayerWalkingframeIndex * 64.0;
  float walkingAnimationFrameDuration = 0.05;
  float walkingAnimationTimer =
      walkingAnimationFrameDuration * PlayerWalkingframeIndex;

  std::vector<Rectangle> collider{{33, 0, 30, 80}, {31, 0, 34, 80},
                                  {33, 0, 30, 80}, {31, 0, 34, 80},
                                  {15, 0, 64, 66}, {15, 0, 81, 66}};

  Rectangle playercollider = collider[PlayerframeIndex];

  std::vector<Enemy> enemies{{{350, 306},
                              {64, 64},
                              {0, 0},
                              100,
                              true,
                              ENEMY_IDLE,
                              ENEMY_FACING_LEFT,
                              false,
                              0,
                              0,
                              0,
                              0,
                              0,
                              0.4},
                             {{450, 306},
                              {64, 64},
                              {0, 0},
                              100,
                              true,
                              ENEMY_IDLE,
                              ENEMY_FACING_LEFT,
                              false,
                              0,
                              0,
                              0,
                              0,
                              0,
                              0.4}};

  int EnemyframeIndex = 0;
  float xCoordinateOfFlooberSpriteSheet = EnemyframeIndex * 64;

  int EnemyWalkingframeIndex = 0;
  float xCoordinateOfFlooberWalkingAnimationSpriteSheet =
      EnemyWalkingframeIndex * 64;
  float flooberWalkingAnimationFrameDuration = 0.1;
  float flooberWalkingAnimationTimer =
      flooberWalkingAnimationFrameDuration * EnemyWalkingframeIndex;

  int EnemyAttackingframeIndex = 0;
  float xCoordinateOfFlooberAttackingSpriteSheet =
      EnemyAttackingframeIndex * 96;
  float flooberAttackingAnimationFrameDuration = 0.25;
  float flooberAttackingAnimationTimer =
      flooberAttackingAnimationFrameDuration * EnemyAttackingframeIndex;

  std::vector<Flerghoond> flerghoonds{{{275, 348},
                                       {58, 32},
                                       {0, 0},
                                       50,
                                       true,
                                       FLERGHOOND_IDLE,
                                       FLERGHOOND_FACING_LEFT,
                                       false,
                                       0,
                                       0,
                                       0,
                                       0.4}};

  int flerghoondWalkingframeIndex = 0;
  float xCoordinateOfFlerghoondWalkingAnimationSpriteSheet =
      flerghoondWalkingframeIndex * 58;
  float flerghoondWalkingAnimationFrameDuration = 0.1;
  float flerghoondWalkingAnimationTimer =
      flerghoondWalkingAnimationFrameDuration * flerghoondWalkingframeIndex;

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

    if (damageCooldown > 0) {
      damageCooldown -= deltaTime;
      if (damageCooldown < 0) {
        damageCooldown = 0;
      };
    }

    if (knockbackCooldown > 0) {
      knockbackCooldown -= deltaTime;
      if (knockbackCooldown < 0) {
        knockbackCooldown = 0;
      };
    }

    if (knockbackTimer > 0) {
      knockbackTimer -= deltaTime;
      if (knockbackTimer < 0) {
        knockbackTimer = 0;
      };
    }

    playercollider.x = player.position.x + collider[PlayerframeIndex].x;
    playercollider.y = player.position.y + collider[PlayerframeIndex].y;
    playercollider.width = collider[PlayerframeIndex].width;
    playercollider.height = collider[PlayerframeIndex].height;

    float previousRightSideOfPlayer = playercollider.x + playercollider.width;
    float previousLeftSideOfPlayer = playercollider.x;

    float previousBottomOfPlayer = player.position.y +
                                   collider[PlayerframeIndex].y +
                                   collider[PlayerframeIndex].height;
    float previousTopOfPlayer =
        player.position.y + collider[PlayerframeIndex].y;

    player.velocity.x = 0.0;

    // Idle
    if (player.isGrounded == true && player.state == PLAYER_JUMPING) {
      player.state = PLAYER_IDLE;
    }
    if (player.isGrounded == true && player.velocity.x == 0) {
      player.state = PLAYER_IDLE;
    }

    if (player.isGrounded == false && player.state != PLAYER_SPLITS) {
      player.state = PLAYER_JUMPING;
    }

    if (IsKeyDown(KEY_DOWN) && player.isGrounded == true) {
      player.state = PLAYER_SPLITS;
      player.position.y = player.position.y + 14;
    }

    if (IsKeyPressed(KEY_SPACE) && player.isGrounded) {
      player.state = PLAYER_JUMPING;
      player.velocity.y = jump;
      player.isGrounded = false;
    }

    if (IsKeyDown(KEY_RIGHT) && player.state == PLAYER_SPLITS &&
        player.direction == FACING_LEFT && knockbackTimer == 0) {
      player.direction = FACING_RIGHT;
    }

    if (IsKeyDown(KEY_LEFT) && player.state == PLAYER_SPLITS &&
        player.direction == FACING_RIGHT && knockbackTimer == 0) {
      player.direction = FACING_LEFT;
    }

    if (IsKeyDown(KEY_RIGHT) && player.state != PLAYER_SPLITS &&
        knockbackTimer == 0) {
      player.direction = FACING_RIGHT;
      player.state = PLAYER_WALKING;
      player.velocity.x = speed;
      player.position.x = player.position.x + deltaTime * player.velocity.x;
      if (player.isGrounded == false) {
        player.state = PLAYER_JUMPING;
      }

      if (player.isGrounded == true && player.state == PLAYER_SPLITS) {
        player.velocity.x = 0;
        player.position.y = player.position.y + 14;
      }
    }

    if (IsKeyDown(KEY_LEFT) && player.state != PLAYER_SPLITS &&
        knockbackTimer == 0) {
      player.direction = FACING_LEFT;
      player.state = PLAYER_WALKING;
      player.velocity.x = -speed;
      player.position.x = player.position.x + deltaTime * player.velocity.x;
      if (player.isGrounded == false) {
        player.state = PLAYER_JUMPING;
      }

      if (player.isGrounded == true && player.state == PLAYER_SPLITS) {
        player.velocity.x = 0;
        player.position.y = player.position.y + 14;
      }
    }

    if (IsKeyReleased(KEY_RIGHT) && player.isGrounded == true &&
        player.state != PLAYER_SPLITS && player.state != PLAYER_JUMPING &&
        IsKeyDown(KEY_LEFT) == false) {
      player.state = PLAYER_IDLE;
      player.direction = FACING_RIGHT;
      PlayerWalkingframeIndex = 0;
      walkingAnimationTimer = 0.0;
    }

    if (IsKeyReleased(KEY_LEFT) && player.isGrounded == true &&
        player.state != PLAYER_SPLITS && player.state != PLAYER_JUMPING &&
        IsKeyDown(KEY_RIGHT) == false) {
      player.state = PLAYER_IDLE;
      player.direction = FACING_LEFT;
      PlayerWalkingframeIndex = 0;
      walkingAnimationTimer = 0.0;
    }

    if (knockbackTimer > 0 && player.knockbackDirection == KNOCKBACK_RIGHT) {
      player.velocity.x = speed;
      player.position.x = player.position.x + player.velocity.x * deltaTime;
    }

    if (knockbackTimer > 0 && player.knockbackDirection == KNOCKBACK_LEFT) {
      player.velocity.x = -speed;
      player.position.x = player.position.x + player.velocity.x * deltaTime;
    }

    // Splits
    if (IsKeyDown(KEY_DOWN) && player.isGrounded &&
        player.state != PLAYER_SPLITS) {
      player.state = PLAYER_SPLITS;
      player.position.x = player.position.x;
      player.position.y = player.position.y + 14;
      player.isGrounded = true;
    }

    if (IsKeyDown(KEY_DOWN) && IsKeyDown(KEY_RIGHT) &&
        player.isGrounded == false) {
      player.state = PLAYER_SPLITS;
      player.direction = FACING_RIGHT;
      player.isGrounded = false;
      player.position.x = player.position.x + speed * deltaTime;
    }

    if (IsKeyDown(KEY_DOWN) && IsKeyDown(KEY_LEFT) &&
        player.isGrounded == false) {
      player.state = PLAYER_SPLITS;
      player.direction = FACING_LEFT;
      player.position.x = player.position.x - speed * deltaTime;
      player.isGrounded = false;
    }

    if (IsKeyDown(KEY_DOWN) && player.velocity.x == 0 &&
        player.isGrounded == false) {
      player.state = PLAYER_SPLITS;
      player.isGrounded = false;
    }

    if (IsKeyReleased(KEY_DOWN) && player.state == PLAYER_SPLITS &&
        player.isGrounded == true) {
      player.state = PLAYER_IDLE;
      player.position.y = player.position.y - 14;
      player.isGrounded = true;
    }

    if (IsKeyReleased(KEY_DOWN) && player.isGrounded == false &&
        player.state == PLAYER_SPLITS) {
      player.state = PLAYER_IDLE;
      player.position.y = player.position.y;
    }

    if (player.state == PLAYER_IDLE && player.direction == FACING_RIGHT) {
      PlayerframeIndex = 0;
      xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;
      playercollider = collider[PlayerframeIndex];
    }
    if (player.state == PLAYER_IDLE && player.direction == FACING_LEFT) {
      PlayerframeIndex = 1;
      xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;
      playercollider = collider[PlayerframeIndex];
    }
    if (player.state == PLAYER_JUMPING && player.direction == FACING_RIGHT) {
      PlayerframeIndex = 2;
      xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;
      playercollider = collider[PlayerframeIndex];
    }
    if (player.state == PLAYER_JUMPING && player.direction == FACING_LEFT) {
      PlayerframeIndex = 3;
      xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;
      playercollider = collider[PlayerframeIndex];
    }
    if (player.state == PLAYER_SPLITS && player.direction == FACING_RIGHT) {
      PlayerframeIndex = 4;
      xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;
      playercollider = collider[PlayerframeIndex];
    }
    if (player.state == PLAYER_SPLITS && player.direction == FACING_LEFT) {
      PlayerframeIndex = 5;
      xCoordinateOfPlayerSpriteSheet = PlayerframeIndex * 64;
      playercollider = collider[PlayerframeIndex];
    }
    if (player.state == PLAYER_WALKING && player.isGrounded == true) {
      walkingAnimationTimer += deltaTime;

      if (walkingAnimationTimer >= walkingAnimationFrameDuration) {
        PlayerWalkingframeIndex += 1;
        walkingAnimationTimer = 0;
      }

      if (PlayerWalkingframeIndex >= 6) {
        PlayerWalkingframeIndex = 0;
      }

      xCoordinateOfWalkingAnimationSpriteSheet = PlayerWalkingframeIndex * 64;
    }

    playercollider.x = player.position.x + collider[PlayerframeIndex].x;
    playercollider.y = player.position.y + collider[PlayerframeIndex].y;
    playercollider.width = collider[PlayerframeIndex].width;
    playercollider.height = collider[PlayerframeIndex].height;

    playercollider.x = player.position.x + collider[PlayerframeIndex].x;
    playercollider.y = player.position.y + collider[PlayerframeIndex].y;
    playercollider.width = collider[PlayerframeIndex].width;
    playercollider.height = collider[PlayerframeIndex].height;

    float currentRightSideOfPlayer = playercollider.x + playercollider.width;
    float currentLeftSideOfPlayer = playercollider.x;

    // Bottom Edge of player for detection with platform
    if (player.position.x + collider[PlayerframeIndex].x <=
        0) { // sets left boundary
      player.position.x = -collider[PlayerframeIndex].x;
    }

    player.isGrounded = false; // player only grounded on platform

    // Conditions for not passing through sides of platform
    for (Rectangle platform : platforms) {
      if (CheckCollisionRecs(playercollider, platform)) {
        if (previousRightSideOfPlayer <= platform.x &&
            currentRightSideOfPlayer >= platform.x &&
            playercollider.y + playercollider.height >= platform.y &&
            playercollider.y <= platform.y + platform.height &&
            playercollider.x >= 0) {

          player.position.x = platform.x - collider[PlayerframeIndex].x -
                              collider[PlayerframeIndex].width;
        }
      }
      if (CheckCollisionRecs(playercollider, platform)) {
        if (previousLeftSideOfPlayer >= platform.x + platform.width &&
            currentLeftSideOfPlayer <= platform.x + platform.width &&
            playercollider.y + playercollider.height >= platform.y &&
            playercollider.y <= platform.y + platform.height &&
            player.position.x >= 0) {

          playercollider.x = platform.x + platform.width;
          player.position.x = playercollider.x - collider[PlayerframeIndex].x;
        }
      }

      playercollider.x = player.position.x + collider[PlayerframeIndex].x;
      playercollider.y = player.position.y + collider[PlayerframeIndex].y;
      playercollider.width = collider[PlayerframeIndex].width;
      playercollider.height = collider[PlayerframeIndex].height;
    }

    // Gravity
    player.velocity.y =
        player.velocity.y +
        (deltaTime * gravity); // sets constant downward Velocity.

    player.position.y = player.position.y + (player.velocity.y * deltaTime);
    playercollider.y = player.position.y + collider[PlayerframeIndex].y;

    float currentBottomOfPlayer = player.position.y +
                                  collider[PlayerframeIndex].y +
                                  collider[PlayerframeIndex].height;
    float currentTopOfPlayer = player.position.y + collider[PlayerframeIndex].y;

    // Conditions for not passing through top and bottom of platform
    for (Rectangle platform : platforms) {
      if (CheckCollisionRecs(playercollider, platform)) {
        if (previousBottomOfPlayer <= platform.y &&
            currentBottomOfPlayer >= platform.y &&
            playercollider.x + playercollider.width >= platform.x &&
            playercollider.x <= platform.x + platform.width &&
            player.velocity.y >= 0) {
          player.velocity.y = 0;
          playercollider.y = platform.y - playercollider.height;
          player.position.y = platform.y - collider[PlayerframeIndex].y -
                              collider[PlayerframeIndex].height;
          player.isGrounded = true;
        }
      }
      if (CheckCollisionRecs(playercollider, platform)) {
        if (previousTopOfPlayer >= platform.y + platform.height &&
            currentTopOfPlayer <= platform.y + platform.height &&
            playercollider.x >= platform.x &&
            playercollider.x <= platform.x + platform.width &&
            playercollider.x + playercollider.width >= platform.x &&
            player.velocity.y <= 0) {

          player.velocity.y = 0;
          playercollider.y = platform.y + platform.height;
          player.position.y =
              platform.y + platform.height - collider[PlayerframeIndex].y;
          player.isGrounded = false;
        }
      }
    }

    // Jumping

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
          enemy.hasDetectedPlayer = true;
          enemy.state = ENEMY_WALKING;

          if (enemy.health <= 0 && enemy.isAlive == true) {
            enemy.isAlive = false;
          }
        }
      }
      for (Flerghoond &flerghoond : flerghoonds) {

        Rectangle flerghoondCollider = {flerghoond.position.x,
                                        flerghoond.position.y,
                                        flerghoond.size.x, flerghoond.size.y};
        if (CheckCollisionRecs(bulletCollider, flerghoondCollider) &&
            bullet.hasHit == false && flerghoond.isAlive == true) {
          bullet.hasHit = true;
          flerghoond.health -= 20;
          flerghoond.hasDetectedPlayer = true;
          flerghoond.state = FLERGHOOND_WALKING;

          if (flerghoond.health <= 0 && flerghoond.isAlive == true) {
            flerghoond.isAlive = false;
          }
        }
      }
    }

    // lambda function to pass through std::remove_if()

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                 [](Bullet bullet) { return bullet.hasHit; }),
                  bullets.end());

    // enemy movement and mechanics

    for (Enemy &enemy : enemies) {

      if (enemy.flooberAttackCooldown > 0) {
        enemy.flooberAttackCooldown -= deltaTime;
        if (enemy.flooberAttackCooldown < 0) {
          enemy.flooberAttackCooldown = 0;
        };
      }

      if (enemy.state == ENEMY_WALKING && enemy.state != ENEMY_ATTACKING) {
        enemy.flooberWalkingAnimationTimer += deltaTime;

        if (enemy.flooberWalkingAnimationTimer >=
            flooberWalkingAnimationFrameDuration) {
          enemy.EnemyWalkingframeIndex += 1;
          enemy.flooberWalkingAnimationTimer = 0;
        }

        if (enemy.EnemyWalkingframeIndex >= 4) {
          enemy.EnemyWalkingframeIndex = 0;
        }

        xCoordinateOfFlooberWalkingAnimationSpriteSheet =
            enemy.EnemyWalkingframeIndex * 64;
      }

      if (enemy.state == ENEMY_ATTACKING && enemy.state != ENEMY_WALKING) {
        enemy.flooberAttackingAnimationTimer += deltaTime;

        if (enemy.flooberAttackingAnimationTimer >=
            flooberAttackingAnimationFrameDuration) {
          enemy.EnemyAttackingframeIndex += 1;
          enemy.flooberAttackingAnimationTimer = 0;
        }

        if (enemy.EnemyAttackingframeIndex >= 4) {
          enemy.EnemyAttackingframeIndex = 0;
          enemy.flooberAttackingAnimationTimer = 0;
          enemy.state = ENEMY_WALKING;
        }

        xCoordinateOfFlooberAttackingSpriteSheet =
            enemy.EnemyAttackingframeIndex * 96;
      }

      Rectangle enemyCollider = {enemy.position.x, enemy.position.y,
                                 enemy.size.x, enemy.size.y};
      Rectangle enemyAttackCollider = {enemy.position.x - 30, enemy.position.y,
                                       enemy.size.x + 94, enemy.size.y};
      Vector2 edgeCheckPoint;

      if (player.position.x < enemy.position.x) {
        enemy.direction = ENEMY_FACING_LEFT;
        EnemyframeIndex = 1;
        xCoordinateOfFlooberSpriteSheet = EnemyframeIndex * 64;
      }

      if (player.position.x > enemy.position.x) {
        enemy.direction = ENEMY_FACING_RIGHT;
        EnemyframeIndex = 0;
        xCoordinateOfFlooberSpriteSheet = EnemyframeIndex * 64;
      }

      if (player.position.x < enemy.position.x + 264 &&
          player.position.x > enemy.position.x - 200 &&
          enemy.hasDetectedPlayer == false) {
        enemy.hasDetectedPlayer = true;
        enemy.state = ENEMY_WALKING;
      }

      if (enemy.direction == ENEMY_FACING_RIGHT) {
        edgeCheckPoint = {enemy.position.x + enemy.size.x + 30,
                          enemy.position.y + enemy.size.y + 35};
      }
      if (enemy.direction == ENEMY_FACING_LEFT) {
        edgeCheckPoint = {enemy.position.x - 30,
                          enemy.position.y + enemy.size.y + 35};
      }

      bool isPlatformAhead = false;

      for (Rectangle platform : platforms) {
        if (CheckCollisionPointRec(edgeCheckPoint, platform)) {
          isPlatformAhead = true;
        }
      }

      if (enemy.hasDetectedPlayer == true &&
          enemy.direction == ENEMY_FACING_LEFT && enemy.isAlive == true &&
          isPlatformAhead == true && enemy.state != ENEMY_ATTACKING) {
        enemy.state = ENEMY_WALKING;
        enemy.velocity.x = -speed / 4;
        enemy.position.x = enemy.position.x + enemy.velocity.x * deltaTime;
      }

      if (enemy.hasDetectedPlayer == true &&
          enemy.direction == ENEMY_FACING_RIGHT && enemy.isAlive == true &&
          isPlatformAhead == true && enemy.state != ENEMY_ATTACKING) {
        enemy.state = ENEMY_WALKING;
        enemy.velocity.x = speed / 4;
        enemy.position.x = enemy.position.x + enemy.velocity.x * deltaTime;
      }

      if (enemy.hasDetectedPlayer == true && enemy.isAlive == true &&
          isPlatformAhead == true &&
          player.position.x > enemy.position.x - 80 &&
          player.position.x < enemy.position.x + 80 &&
          enemy.flooberAttackCooldown == 0 && enemy.state != ENEMY_ATTACKING) {
        enemy.state = ENEMY_ATTACKING;
        enemy.velocity.x = 0;
        enemy.flooberAttackCooldown = enemy.flooberAttackCooldownDuration;
      }

      if (isPlatformAhead == false && enemy.hasDetectedPlayer == true &&
          enemy.isAlive == true) {
        enemy.state = ENEMY_IDLE;
      }

      if (CheckCollisionRecs(enemyCollider, playercollider) &&
          enemy.isAlive == true && damageCooldown == 0) {
        player.health -= 25;
        damageCooldown = damageCooldownDuration;

        if (player.health <= 0) {
          player.position = player.spawnPoint;
          player.health = 100;
        }

        if (CheckCollisionRecs(enemyCollider, playercollider) &&
            enemy.isAlive == true && knockbackCooldown == 0 &&
            enemy.direction == ENEMY_FACING_LEFT) {
          player.knockbackDirection = KNOCKBACK_LEFT;
          knockbackTimer = 0.6;
          player.velocity.y = jump / 2;
          player.velocity.x = -speed;
          knockbackCooldown = knockbackCooldownDuration;
        }

        if (CheckCollisionRecs(enemyCollider, playercollider) &&
            enemy.isAlive == true && knockbackCooldown == 0 &&
            enemy.direction == ENEMY_FACING_RIGHT) {
          player.knockbackDirection = KNOCKBACK_RIGHT;
          knockbackTimer = 0.6;
          player.velocity.y = jump / 2;
          player.velocity.x = speed;
          knockbackCooldown = knockbackCooldownDuration;
        }
      }

      if (CheckCollisionRecs(enemyAttackCollider, playercollider) &&
          enemy.isAlive == true && damageCooldown == 0 &&
          enemy.state == ENEMY_ATTACKING) {
        player.health -= 25;
        damageCooldown = damageCooldownDuration;

        if (player.health <= 0) {
          player.position = player.spawnPoint;
          player.health = 100;
        }

        if (CheckCollisionRecs(enemyAttackCollider, playercollider) &&
            enemy.isAlive == true && knockbackCooldown == 0 &&
            enemy.direction == ENEMY_FACING_LEFT &&
            enemy.state == ENEMY_ATTACKING) {
          player.knockbackDirection = KNOCKBACK_LEFT;
          knockbackTimer = 0.6;
          player.velocity.y = jump / 2;
          player.velocity.x = -speed;
          knockbackCooldown = knockbackCooldownDuration;
        }

        if (CheckCollisionRecs(enemyAttackCollider, playercollider) &&
            enemy.isAlive == true && knockbackCooldown == 0 &&
            enemy.direction == ENEMY_FACING_RIGHT &&
            enemy.state == ENEMY_ATTACKING) {
          player.knockbackDirection = KNOCKBACK_RIGHT;
          knockbackTimer = 0.6;
          player.velocity.y = jump / 2;
          player.velocity.x = speed;
          knockbackCooldown = knockbackCooldownDuration;
        }
      }
    }

    for (Flerghoond &flerghoond : flerghoonds) {

      if (flerghoond.flerghoondAttackCooldown > 0) {
        flerghoond.flerghoondAttackCooldown -= deltaTime;
        if (flerghoond.flerghoondAttackCooldown < 0) {
          flerghoond.flerghoondAttackCooldown = 0;
        };
      }

      if (flerghoond.state == FLERGHOOND_WALKING) {
        flerghoond.flerghoondWalkingAnimationTimer += deltaTime;

        if (flerghoond.flerghoondWalkingAnimationTimer >=
            flerghoondWalkingAnimationFrameDuration) {
          flerghoond.flerghoondWalkingframeIndex += 1;
          flerghoond.flerghoondWalkingAnimationTimer = 0;
        }

        if (flerghoond.flerghoondWalkingframeIndex >= 4) {
          flerghoond.flerghoondWalkingframeIndex = 0;
        }

        xCoordinateOfFlerghoondWalkingAnimationSpriteSheet =
            flerghoond.flerghoondWalkingframeIndex * 58;
      }

      Rectangle flerghoondCollider{flerghoond.position.x, flerghoond.position.y,
                                   flerghoond.size.x, flerghoond.size.y};

      Vector2 flerghoondedgeCheckPoint;

      if (player.position.x < flerghoond.position.x) {
        flerghoond.direction = FLERGHOOND_FACING_LEFT;
        xCoordinateOfFlerghoondWalkingAnimationSpriteSheet =
            flerghoond.flerghoondWalkingframeIndex * 58;
      }

      if (player.position.x > flerghoond.position.x) {
        flerghoond.direction = FLERGHOOND_FACING_RIGHT;
        xCoordinateOfFlerghoondWalkingAnimationSpriteSheet =
            flerghoond.flerghoondWalkingframeIndex * 58;
      }

      if (player.position.x < flerghoond.position.x + 158 &&
          player.position.x > flerghoond.position.x - 100 &&
          flerghoond.hasDetectedPlayer == false) {
        flerghoond.hasDetectedPlayer = true;
        flerghoond.state = FLERGHOOND_WALKING;
      }

      if (flerghoond.direction == FLERGHOOND_FACING_RIGHT) {
        flerghoondedgeCheckPoint = {
            flerghoond.position.x + flerghoond.size.x + 30,
            flerghoond.position.y + flerghoond.size.y + 35};
      }
      if (flerghoond.direction == FLERGHOOND_FACING_LEFT) {
        flerghoondedgeCheckPoint = {flerghoond.position.x - 30,
                                    flerghoond.position.y + flerghoond.size.y +
                                        35};
      }

      bool isPlatformAhead = false;

      for (Rectangle platform : platforms) {
        if (CheckCollisionPointRec(flerghoondedgeCheckPoint, platform)) {
          isPlatformAhead = true;
        }
      }

      if (flerghoond.hasDetectedPlayer == true &&
          flerghoond.direction == FLERGHOOND_FACING_LEFT &&
          flerghoond.isAlive == true && isPlatformAhead == true) {
        flerghoond.state = FLERGHOOND_WALKING;
        flerghoond.velocity.x = -speed / 2;
        flerghoond.position.x =
            flerghoond.position.x + flerghoond.velocity.x * deltaTime;
      }

      if (flerghoond.hasDetectedPlayer == true &&
          flerghoond.direction == FLERGHOOND_FACING_RIGHT &&
          flerghoond.isAlive == true && isPlatformAhead == true) {
        flerghoond.state = FLERGHOOND_WALKING;
        flerghoond.velocity.x = speed / 2;
        flerghoond.position.x =
            flerghoond.position.x + flerghoond.velocity.x * deltaTime;
      }

      if (flerghoond.hasDetectedPlayer == true && flerghoond.isAlive == true &&
          isPlatformAhead == true &&
          player.position.x > flerghoond.position.x - 80 &&
          player.position.x < flerghoond.position.x + 80 &&
          flerghoond.flerghoondAttackCooldown == 0) {
        flerghoond.velocity.x = 0;
        flerghoond.flerghoondAttackCooldown =
            flerghoond.flerghoondAttackCooldownDuration;
      }

      if (isPlatformAhead == false && flerghoond.hasDetectedPlayer == true &&
          flerghoond.isAlive == true) {
        flerghoond.state = FLERGHOOND_IDLE;
      }

      if (CheckCollisionRecs(flerghoondCollider, playercollider) &&
          flerghoond.isAlive == true && damageCooldown == 0) {
        player.health -= 25;
        damageCooldown = damageCooldownDuration;

        if (player.health <= 0) {
          player.position = player.spawnPoint;
          player.health = 100;
        }

        if (CheckCollisionRecs(flerghoondCollider, playercollider) &&
            flerghoond.isAlive == true && knockbackCooldown == 0 &&
            flerghoond.direction == FLERGHOOND_FACING_LEFT) {
          player.knockbackDirection = KNOCKBACK_LEFT;
          knockbackTimer = 0.6;
          player.velocity.y = jump / 2;
          player.velocity.x = -speed;
          knockbackCooldown = knockbackCooldownDuration;
        }

        if (CheckCollisionRecs(flerghoondCollider, playercollider) &&
            flerghoond.isAlive == true && knockbackCooldown == 0 &&
            flerghoond.direction == FLERGHOOND_FACING_RIGHT) {
          player.knockbackDirection = KNOCKBACK_RIGHT;
          knockbackTimer = 0.6;
          player.velocity.y = jump / 2;
          player.velocity.x = speed;
          knockbackCooldown = knockbackCooldownDuration;
        }
      }
    }

    // falling Respawn Condition
    if (player.position.y + player.size.y > 4000) {
      player.position = player.spawnPoint;
      player.velocity.y = 0;
      player.direction = FACING_RIGHT;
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

    // Draw

    BeginDrawing();

    DrawTexturePro(backgroundTexture, {0, 0, 800, 500},
                   {0, 0, screenWidth, screenHeight}, {0, 0}, 0, WHITE);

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

    if (player.state != PLAYER_WALKING) {
      DrawTexturePro(playerTexture, {xCoordinateOfPlayerSpriteSheet, 0, 64, 50},
                     {player.position.x, player.position.y, 94, 80}, {0, 0}, 0,
                     WHITE);
    }

    if (player.state == PLAYER_WALKING && player.direction == FACING_RIGHT) {
      DrawTexturePro(bretWalkingAnimationTextures,
                     {xCoordinateOfWalkingAnimationSpriteSheet, 0, 64, 50},
                     {player.position.x, player.position.y, 94, 80}, {0, 0}, 0,
                     WHITE);
    }

    if (player.state == PLAYER_WALKING && player.direction == FACING_LEFT) {
      DrawTexturePro(bretWalkingAnimationTextures,
                     {xCoordinateOfWalkingAnimationSpriteSheet, 50, 64, 50},
                     {player.position.x, player.position.y, 94, 80}, {0, 0}, 0,
                     WHITE);
    }

    for (Enemy &enemy : enemies) {
      if (enemy.isAlive == true) {

        if (enemy.state == ENEMY_ATTACKING &&
            enemy.direction == ENEMY_FACING_RIGHT && enemy.isAlive == true) {
          DrawTexturePro(
              flooberAttackingAnimationTextures,
              {(float)enemy.EnemyAttackingframeIndex * 96, 0, 96, 64},
              {enemy.position.x, enemy.position.y, 141, 94}, {0, 0}, 0, WHITE);
        } else if (enemy.state == ENEMY_ATTACKING &&
                   enemy.direction == ENEMY_FACING_LEFT &&
                   enemy.isAlive == true) {
          DrawTexturePro(
              flooberAttackingAnimationTextures,
              {(float)enemy.EnemyAttackingframeIndex * 96, 64, 96, 64},
              {enemy.position.x - 50, enemy.position.y, 141, 94}, {0, 0}, 0,
              WHITE);

        }

        else if (enemy.state == ENEMY_WALKING &&
                 enemy.direction == ENEMY_FACING_RIGHT &&
                 enemy.isAlive == true) {
          DrawTexturePro(flooberWalkingAnimationTextures,
                         {(float)enemy.EnemyWalkingframeIndex * 64, 0, 64, 64},
                         {enemy.position.x, enemy.position.y, 94, 94}, {0, 0},
                         0, WHITE);
        }

        else if (enemy.state == ENEMY_WALKING &&
                 enemy.direction == ENEMY_FACING_LEFT &&
                 enemy.isAlive == true) {
          DrawTexturePro(flooberWalkingAnimationTextures,
                         {(float)enemy.EnemyWalkingframeIndex * 64, 64, 64, 64},
                         {enemy.position.x, enemy.position.y, 94, 94}, {0, 0},
                         0, WHITE);
        }

        else {
          DrawTexturePro(
              flooberTexture, {xCoordinateOfFlooberSpriteSheet, 0, 64, 64},
              {enemy.position.x, enemy.position.y, 94, 94}, {0, 0}, 0, WHITE);
        }
      }
    }

    for (Flerghoond &flerghoond : flerghoonds) {
      if (flerghoond.isAlive == true) {

        if (flerghoond.state == FLERGHOOND_WALKING &&
            flerghoond.direction == FLERGHOOND_FACING_RIGHT &&
            flerghoond.isAlive == true) {
          DrawTexturePro(
              flerghoondWalkingAnimationTextures,
              {(float)flerghoond.flerghoondWalkingframeIndex * 58, 32, 58, 32},
              {flerghoond.position.x, flerghoond.position.y, 88, 52}, {0, 0}, 0,
              WHITE);
        }

        else if (flerghoond.state == FLERGHOOND_WALKING &&
                 flerghoond.direction == FLERGHOOND_FACING_LEFT &&
                 flerghoond.isAlive == true) {
          DrawTexturePro(
              flerghoondWalkingAnimationTextures,
              {(float)flerghoond.flerghoondWalkingframeIndex * 58, 0, 58, 32},
              {flerghoond.position.x, flerghoond.position.y, 88, 52}, {0, 0}, 0,
              WHITE);
        }

        if (flerghoond.state != FLERGHOOND_WALKING &&
            flerghoond.state == FLERGHOOND_IDLE &&
            flerghoond.direction == FLERGHOOND_FACING_RIGHT &&
            flerghoond.isAlive == true) {
          DrawTexturePro(flerghoondWalkingAnimationTextures, {0, 32, 58, 32},
                         {flerghoond.position.x, flerghoond.position.y, 88, 52},
                         {0, 0}, 0, WHITE);
        }

        if (flerghoond.state != FLERGHOOND_WALKING &&
            flerghoond.state == FLERGHOOND_IDLE &&
            flerghoond.direction == FLERGHOOND_FACING_LEFT &&
            flerghoond.isAlive == true) {
          DrawTexturePro(flerghoondWalkingAnimationTextures, {0, 0, 58, 32},
                         {flerghoond.position.x, flerghoond.position.y, 88, 52},
                         {0, 0}, 0, WHITE);
        }
      }
    }

    for (Bullet &bullet : bullets) {
      DrawRectangleV(bullet.position, bullet.size, BLUE);
    }

    EndMode2D();

    DrawText("Planet Flergon", 30, 15, 15, WHITE);

    if (player.health == 100) {
      DrawTexturePro(playerHealthBarTexture, {0, 0, 133, 32},
                     {625, 25, 133, 32}, {0, 0}, 0, WHITE);
    } else if (player.health == 75) {
      DrawTexturePro(playerHealthBarTexture, {0, 32, 133, 32},
                     {625, 25, 133, 32}, {0, 0}, 0, WHITE);
    } else if (player.health == 50) {
      DrawTexturePro(playerHealthBarTexture, {0, 64, 133, 32},
                     {625, 25, 133, 32}, {0, 0}, 0, WHITE);
    } else if (player.health == 25) {
      DrawTexturePro(playerHealthBarTexture, {0, 96, 133, 32},
                     {625, 25, 133, 32}, {0, 0}, 0, WHITE);
    } else if (player.health == 0) {
      DrawTexturePro(playerHealthBarTexture, {0, 128, 133, 32},
                     {625, 25, 133, 32}, {0, 0}, 0, WHITE);
    }

    EndDrawing();
  }
  // De-Initialization
  UnloadTexture(underneathTexture);
  UnloadTexture(surfaceTexture);
  UnloadTexture(backgroundTexture);
  UnloadTexture(playerTexture);
  UnloadTexture(flooberTexture);
  UnloadTexture(bretWalkingAnimationTextures);
  UnloadTexture(flooberWalkingAnimationTextures);
  UnloadTexture(flooberAttackingAnimationTextures);
  UnloadTexture(playerHealthBarTexture);
  UnloadTexture(flerghoondWalkingAnimationTextures);

  CloseWindow();

  return 0;
}
