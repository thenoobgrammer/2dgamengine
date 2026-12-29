#include <fstream>
#include <iostream>
#include <SDL.h>
#include <glm/glm.hpp>

#include "../Components/BoxColliderComponent.h"
#include "../Components/CameraFollowComponent.h"
#include "../Components/InventoryComponent.h"
#include "../Components/InputComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Components/TransformComponent.h"
#include "../ECS/EntityManager.h"
#include "../Logger/Logger.h"
#include "../Systems/AnimationSystem.h"
#include "../Systems/CameraMovementSystem.h"
#include "../Systems/CollisionSystem.h"
#include "../Systems/DamageSystem.h"
#include "../Systems/InputControlSystem.h"
#include "../Systems/MovementSystem.h"
#include "../Systems/ProjectileEmitSystem.h"
#include "../Systems/RenderSystem.h"
#include "Game.h"

#include "../Components/MouseTrackComponent.h"
#include "../Components/NameComponent.h"
#include "../Components/PlayerComponent.h"
#include "../Components/TagComponent.h"
#include "../Systems/AISystem.h"
#include "../Systems/HealthSystem.h"
#include "../Systems/MouseTrackingSystem.h"
#include "../Systems/RenderTextSystem.h"
#include "../Systems/InventorySystem.h"
#include "../Systems/ScannerSystem.h"
#include "SDL_events.h"

#include <string>

#include "../Factory/ItemFactory.h"
#include "../Systems/LootSystem.h"
#include "../Systems/MouseControlSystem.h"

struct SettingsComponent;
int Game::windowWidth;
int Game::windowHeight;
int Game::mapWidth;
int Game::mapHeight;
int Game::mouseX;
int Game::mouseY;

const std::string ASSETS = std::string(ASSETS_PATH);

Game::Game() {
  isRunning = false;
  debugColliders = false;
  registry = std::make_unique<Registry>();
  assetStore = std::make_unique<AssetStore>();
  eventBus = std::make_unique<EventBus>();
  enemyFactory = std::make_unique<EnemyFactory>(registry);
  levelFactory = std::make_unique<LevelFactory>(registry, enemyFactory);
  itemFactory = std::make_unique<ItemFactory>(registry);
  mapWidth = 5000;
  mapHeight = 5000;
}

Game::~Game() = default;

void Game::Destroy() const {
  SDL_DestroyWindow(win);
  SDL_DestroyRenderer(renderer);
  SDL_Quit();
}

GLuint CreateMeshProgram() {
  const char* vertexCode = R"(
        #version 330 core
        layout (location = 0) in vec3 vertex;
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        void main() {
            gl_Position = projection * view * model * vec4(vertex, 1.0);
        }
    )";

  const char* fragmentCode = R"(
        #version 330 core
        out vec4 color;
        uniform vec3 objectColor;
        void main() {
            color = vec4(objectColor, 1.0);
        }
    )";

  GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexCode, nullptr);
  glCompileShader(vertexShader);

  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentCode, nullptr);
  glCompileShader(fragmentShader);

  GLuint program = glCreateProgram();
  glAttachShader(program, vertexShader);
  glAttachShader(program, fragmentShader);
  glLinkProgram(program);

  int linked;
  glGetProgramiv(program, GL_LINK_STATUS, &linked);
  Logger::Log("mesh shader linked=" + std::to_string(linked));

  return program;
}

void Game::Initialize() {
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
    Logger::Log("SDL_Init error");
    return;
  }

  if (TTF_Init() != 0) {
    Logger::Err("Failed to initialize SDL_ttf: " + std::string(TTF_GetError()));
  }

  SDL_DisplayMode displayMode;
  SDL_GetCurrentDisplayMode(0, &displayMode);
  windowWidth = 1280;//displayMode.w;
  windowHeight = 720;//displayMode.h;

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);

  win = SDL_CreateWindow(
    "2d Game Engine",
    SDL_WINDOWPOS_CENTERED,
    SDL_WINDOWPOS_CENTERED,
    windowWidth,
    windowHeight,
    SDL_WINDOW_OPENGL);
  if (!win) {
    Logger::Err("SDL_CreateWindow error");
    return;
  }

  SDL_GLContext context = SDL_GL_CreateContext(win);
  if (!context) {
    Logger::Err("SDL_GL_CreateContext error");
  }
  // glad loads
  gladLoadGLLoader(SDL_GL_GetProcAddress);
  quadRenderer.Init(windowWidth, windowHeight);

  renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    Logger::Err("SDL_CreateRenderer error");
  }

  // SDL_SetWindowFullscreen(win, SDL_WINDOW_FULLSCREEN | SDL_RENDERER_PRESENTVSYNC);
  SDL_SetWindowSize(win, windowWidth, windowHeight);
  isRunning = true;

  meshProgram = CreateMeshProgram();

  std::vector<Vertex> vertices = {
    {{-5.0f, 0.0f, -5.0f}},   // 0
    {{ 5.0f, 0.0f, -5.0f}},   // 1
    {{ 5.0f, 0.0f,  5.0f}},   // 2
    {{-5.0f, 0.0f,  5.0f}}    // 3
  };

  std::vector<unsigned int> indices = {
    0, 1, 2,   // first triangle
    0, 2, 3    // second triangle
  };

  std::vector<Vertex> verticesB = {
    {{-0.5f, -0.5f, -0.5f}},   // 0
    {{-0.5f,  0.5f, -0.5f}},   // 1
    {{ 0.5f,  0.5f, -0.5f}},   // 2
    {{ 0.5f, -0.5f, -0.5f}},   // 3

    {{-0.5f, -0.5f,  0.5f}},   // 4
    {{-0.5f,  0.5f,  0.5f}},   // 5
    {{ 0.5f,  0.5f,  0.5f}},   // 6
    {{ 0.5f, -0.5f,  0.5f}}    // 7
  };

  std::vector<unsigned int> indicesB = {
    0, 1, 2,
    0, 2, 3,
    0, 1, 4,
    0, 4, 5,
    0, 3, 4,
    0, 3, 7,
    1, 2, 5,
    1, 2, 6,
    2, 3, 6,
    2, 3, 7,
    4, 5, 6,
    4, 6, 7
  };

  ground = std::make_unique<Mesh>(vertices, indices);
  player = std::make_unique<Mesh>(verticesB, indicesB);

  // initialize the camera with the entire screen area
  camera.x = 0;
  camera.y = 0;
  camera.w = windowWidth;
  camera.h = windowHeight;
  camera3D.position = glm::vec3(0.0f, 8.0f, 12.0f);
  camera3D.target = glm::vec3(0);
}

void Game::LoadAssets() const {
  // assetStore->LoadTexture(renderer, "player-image", ASSETS + "assets/images/TX Player.png");
  // assetStore->LoadTexture(renderer, "chopper-image", ASSETS + "assets/images/chopper-spritesheet.png");
  // assetStore->LoadTexture(renderer, "tank", ASSETS + "assets/images/tank-panther-right.png");
  // assetStore->LoadTexture(renderer, "truck", ASSETS + "assets/images/truck-ford-right.png");
  // assetStore->LoadTexture(renderer, "radar-image", ASSETS + "assets/images/radar.png");
  // assetStore->LoadTexture(renderer, "tilemap-image", ASSETS + "assets/tilemaps/jungle.png");
  assetStore->LoadTexture(renderer, "bullet-image", ASSETS + "assets/images/bullet.png");
  assetStore->LoadTextureGL("bullet-image", ASSETS + "assets/images/bullet.png");
}

void Game::LoadFonts() const {
  assetStore->LoadFont("damage-font", ASSETS + "assets/fonts/charriot.ttf", 14);
}

void Game::LoadLevel(const int level) const {
  // RegisterSystems();
  LoadAssets();
  LoadFonts();
  levelFactory->LoadLevel(level);
  SpawnEntities(level);
}

void Game::LoadSandbox() const {
  LoadAssets();
  SpawnPlayer();

  Entity box = registry->CreateEntity();
  box.AddComponent<TransformComponent>(glm::vec3(50, 0, 0));
  box.AddComponent<BoxColliderComponent>(50, windowHeight);
  box.AddComponent<SpriteComponent>("", 32, windowHeight, 2);
  box.AddComponent<NameComponent>("Left wall");
  box.AddComponent<TagComponent>(Tag::Obstacle);
}

void Game::ProcessInput() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
      isRunning = false;
    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_BACKQUOTE) {
      debugColliders = !debugColliders;
      continue;
    }
    eventBus->Emit<InputEvent>(event);
  }
}

void Game::RegisterSystems() const {
  registry->AddSystem<MovementSystem>();
  registry->AddSystem<RenderSystem>();
  registry->AddSystem<AnimationSystem>();
  registry->AddSystem<CollisionSystem>();
  registry->AddSystem<DamageSystem>();
  registry->AddSystem<InputControlSystem>();
  registry->AddSystem<MouseControlSystem>();
  registry->AddSystem<CameraMovementSystem>();
  registry->AddSystem<ProjectileEmitSystem>();
  registry->AddSystem<HealthSystem>();
  registry->AddSystem<RenderTextSystem>();
  registry->AddSystem<AISystem>();
  registry->AddSystem<MouseTrackingSystem>();
  registry->AddSystem<InventorySystem>();
  registry->AddSystem<LootSystem>();
  registry->AddSystem<ScannerSystem>();
}

void Game::Render() const {
  glClearColor(21 / 255.0f, 21 / 255.0f, 21 / 255.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::mat4 view = glm::lookAt(camera3D.position, camera3D.target, glm::vec3(0, 1, 0));
  glm::mat4 projection = glm::perspective(glm::radians(45.0f),
      (float)windowWidth / windowHeight, 0.1f, 100.0f);

  glEnable(GL_DEPTH_TEST);
  glUseProgram(meshProgram);
  glUniformMatrix4fv(glGetUniformLocation(meshProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
  glUniformMatrix4fv(glGetUniformLocation(meshProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

  GLint colorLocation = glGetUniformLocation(meshProgram, "objectColor");
  GLint modelLocation = glGetUniformLocation(meshProgram, "model");
  glm::mat4 groundModel = glm::mat4(1.0f);
  glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(groundModel));
  glUniform3f(colorLocation, 0.3f, 0.6f, 0.3f);
  ground->Draw();

  glm::mat4 playerModel = glm::translate(glm::mat4(1.0f), playerPosition);
  glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(playerModel));
  glUniform3f(colorLocation, 0.8f, 0.2f, 0.2f);
  player->Draw();

  glDisable(GL_DEPTH_TEST);

  // registry->GetSystem<RenderSystem>().Update(quadRenderer, assetStore, camera);
  SDL_GL_SwapWindow(win);
}

void Game::Run() {
  RegisterSystems();
  Setup();
  while (isRunning) {
    ProcessInput();
    Update();
    Render();
  }
}

void Game::Setup() {
  LoadSandbox();
}

void Game::SpawnEntities(const int level) const {
  SpawnPlayer();
}

void Game::Update() {
  //  Waste time to let each frame reach its intended MS_PER_FRAME cap
  int timeToWait = MILLISECONDS_PER_FRAME - (SDL_GetTicks() - msPreviousFrame);
  if (timeToWait > 0 && timeToWait < MILLISECONDS_PER_FRAME) {
    SDL_Delay(timeToWait);
  }

  // Difference in ticks since the last frame, converted to seconds
  double deltaTime = (SDL_GetTicks() - msPreviousFrame) / 1000.0;

  msPreviousFrame = SDL_GetTicks();

  // Reset all event handlers for the current frame
  eventBus->Reset();

  // Perform subscriptions of the events of all systems
  registry->GetSystem<DamageSystem>().Subscribe(eventBus);
  registry->GetSystem<InputControlSystem>().Subscribe(eventBus);
  registry->GetSystem<MouseControlSystem>().Subscribe(eventBus);
  registry->GetSystem<MovementSystem>().Subscribe(eventBus);
  registry->GetSystem<HealthSystem>().Subscribe(eventBus, registry);
  registry->GetSystem<MouseTrackingSystem>().Subscribe(eventBus);
  registry->GetSystem<InventorySystem>().Subscribe(eventBus);
  registry->GetSystem<LootSystem>().Subscribe(eventBus, itemFactory);

  // Update the registry to process the netities that are waiting to be created/deleted
  registry->Update();

  // Ask all systems to update
  registry->GetSystem<MovementSystem>().Update(deltaTime);
  registry->GetSystem<AnimationSystem>().Update(deltaTime);
  registry->GetSystem<CollisionSystem>().Update(eventBus);
  registry->GetSystem<ProjectileEmitSystem>().Update(registry);
  // registry->GetSystem<CameraMovementSystem>().Update(camera3D);
  registry->GetSystem<HealthSystem>().Update();
  registry->GetSystem<AISystem>().Update();
  registry->GetSystem<MouseTrackingSystem>().Update();
  registry->GetSystem<InventorySystem>().Update();
  registry->GetSystem<ScannerSystem>().Update(registry, eventBus);
}

void Game::SpawnPlayer() const {
  Entity player = registry->CreateEntity();
  player.AddComponent<PlayerComponent>();
  player.AddComponent<NameComponent>("player");
  player.AddComponent<TransformComponent>(glm::vec3(windowWidth/2 - 32, 0, windowHeight/2-60), glm::vec3(1.0, 0, 1.0), 0.0);
  player.AddComponent<RigidBodyComponent>(glm::vec3(0), glm::vec3(0), glm::vec3(200.0, 0, 200.0));
  player.AddComponent<BoxColliderComponent>(32, 60);
  // player.AddComponent<BoxColliderComponent>(32, 60, 20);
  player.AddComponent<SpriteComponent>("", 32, 60, 2);
  player.AddComponent<TagComponent>(Tag::Player);
  player.AddComponent<InputComponent>();
  player.AddComponent<SettingsComponent>();
  player.AddComponent<CameraFollowComponent>();
  player.AddComponent<ProjectileEmitterComponent>(glm::vec3(0), 0, 10000);
  player.AddComponent<MouseTrackComponent>();
  player.AddComponent<InventoryComponent>();
}
