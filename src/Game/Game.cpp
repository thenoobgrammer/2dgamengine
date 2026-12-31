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

#include "../Components/MeshComponent.h"
#include "../Factory/ItemFactory.h"
#include "../Factory/MeshFactory.h"
#include "../Systems/LootSystem.h"
#include "../Systems/MeshRenderingSystem.h"
#include "../Systems/MouseControlSystem.h"
#include "../tools/FileManager.h"

struct SettingsComponent;
int Game::mapWidth;
int Game::mapHeight;
int Game::mouseX;
int Game::mouseY;

const std::string ASSETS = std::string(ASSETS_PATH);

Game::Game() {
  isRunning = false;
  debug = false;
  registry = std::make_unique<Registry>();
  assetStore = std::make_unique<AssetStore>();
  eventBus = std::make_unique<EventBus>();
  enemyFactory = std::make_unique<EnemyFactory>(registry);
  levelFactory = std::make_unique<LevelFactory>(registry, enemyFactory);
  itemFactory = std::make_unique<ItemFactory>(registry);
  meshFactory = std::make_unique<MeshFactory>();
  mapWidth = 5000;
  mapHeight = 5000;
}

Game::~Game() = default;

void Game::Destroy() const {
  SDL_DestroyWindow(win);
  SDL_GL_DeleteContext(context);
  SDL_Quit();
}


void Game::Initialize() {
  // creates a sdl window + attaches opengl context to it
  createContextWindow();

  // load glad
  gladLoadGLLoader(SDL_GL_GetProcAddress);

  // create the mesh program
  createMeshProgram();

  // initialize camera position
  initializeCamera();

  // initialize renderer
  renderer = std::make_unique<MeshRenderer>(std::vector<Vertex>{}, std::vector<unsigned int>{});

  isRunning = true;
}

void Game::Run() {
  RegisterSystems();
  LoadSandbox();
  while (isRunning) {
    ProcessInput();
    Update();
    Render();
  }
}
void Game::LoadSandbox() const {
  ground();
  player();
  wall();
}

void Game::RegisterSystems() const {
  registry->AddSystem<MovementSystem>();
  registry->AddSystem<RenderSystem>();
  registry->AddSystem<MeshRenderingSystem>();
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

void Game::ProcessInput() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
      isRunning = false;
    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_BACKQUOTE) {
      debug = !debug;
      continue;
    }
    eventBus->Emit<InputEvent>(event);
  }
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

  if (deltaTime > 0.05) deltaTime = 0.05;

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


void Game::Render() const {
  registry->GetSystem<MeshRenderingSystem>().Update(renderer.get(), meshProgram, camera, debug);
  if (debug) {
    registry->GetSystem<CollisionSystem>().RenderCollisionBox(renderer.get(), meshProgram, meshFactory->CreateCube());
  }
  SDL_GL_SwapWindow(win);
}

void Game::player() const {
  MeshData meshData = meshFactory->CreateCube();
  Entity player = registry->CreateEntity();
  player.AddComponent<PlayerComponent>();
  player.AddComponent<NameComponent>("player");
  player.AddComponent<TransformComponent>(glm::vec3(0.0f, 2.0f, 0.0f), glm::vec3(1));
  player.AddComponent<RigidBodyComponent>(glm::vec3(0), glm::vec3(0), glm::vec3(5.0, 9.5, 5.0), glm::vec3(0, 10, 0));
  player.AddComponent<BoxColliderComponent>(glm::vec3(1, 1, 1));
  player.AddComponent<MeshComponent>(meshData.vertices, meshData.indices, glm::vec3(255, 0, 0));
  player.AddComponent<TagComponent>(Tag::Player);
  player.AddComponent<InputComponent>();
  player.AddComponent<SettingsComponent>();
  player.AddComponent<CameraFollowComponent>();
  player.AddComponent<ProjectileEmitterComponent>(glm::vec3(0), 0, 10000);
  player.AddComponent<MouseTrackComponent>();
  player.AddComponent<InventoryComponent>();
}

void Game::ground() const {
  MeshData meshData = meshFactory->CreateCube();
  Entity ground = registry->CreateEntity();
  ground.AddComponent<MeshComponent>(meshData.vertices, meshData.indices ,glm::vec3(0, 0, 255));
  ground.AddComponent<TransformComponent>(glm::vec3(0, -1, 0), glm::vec3(10, 2, 10));
  ground.AddComponent<BoxColliderComponent>(glm::vec3(10, 2, 10));
  ground.AddComponent<RigidBodyComponent>(glm::vec3(0), glm::vec3(0), glm::vec3(0), glm::vec3(0));
  ground.AddComponent<NameComponent>("ground");
  ground.AddComponent<TagComponent>(Tag::Obstacle);
}

void Game::wall() const {
  MeshData meshData = meshFactory->CreateCube();
  Entity wall = registry->CreateEntity();
  wall.AddComponent<TransformComponent>(glm::vec3(-5.0f, 1.0f, 0.0f), glm::vec3(1, 2, 6));
  wall.AddComponent<BoxColliderComponent>(glm::vec3(1, 2, 6));
  wall.AddComponent<MeshComponent>(meshData.vertices, meshData.indices);
  wall.AddComponent<NameComponent>("Left wall");
  wall.AddComponent<TagComponent>(Tag::Obstacle);
}

void Game::createMeshProgram() {
  std::string vertexSource = FileManager::LocalFileRead(std::string(ASSETS_PATH) + "assets/shaders/mesh.vert");
  std::string fragmentSource = FileManager::LocalFileRead(std::string(ASSETS_PATH) + "assets/shaders/mesh.frag");

  const char* vertexCode = vertexSource.c_str();
  const char* fragmentCode = fragmentSource.c_str();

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

  meshProgram = program;
}

void Game::createContextWindow() {
  if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
    Logger::Log("SDL_Init error");
    return;
  }

  if (TTF_Init() != 0) {
    Logger::Err("Failed to initialize SDL_ttf: " + std::string(TTF_GetError()));
  }

  SDL_DisplayMode displayMode;
  SDL_GetCurrentDisplayMode(0, &displayMode);

  // for mac os
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);

  // define the sdl window
  win = SDL_CreateWindow(
    GAME_TITLE,
    SDL_WINDOWPOS_CENTERED,
    SDL_WINDOWPOS_CENTERED,
    DEFAULT_WINDOW_WIDTH,
    DEFAULT_WINDOW_HEIGHT,
    SDL_WINDOW_OPENGL);
  if (!win) {
    Logger::Err("SDL_CreateWindow error");
    return;
  }

  // set window size
  SDL_SetWindowSize(win, DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT);

  // attaches opengl context to our window
  context = SDL_GL_CreateContext(win);
  if (!context) {
    Logger::Err("SDL_GL_CreateContext error");
  }
}

void Game::initializeCamera() {
  camera.position = glm::vec3(0.0f, 8.0f, 12.0f);
  camera.target = glm::vec3(0);
}

void Game::loadAssets() const {
  assetStore->LoadTextureGL("bullet-image", ASSETS + "assets/images/bullet.png");
}

void Game::loadFonts() const {
  assetStore->LoadFont("damage-font", ASSETS + "assets/fonts/charriot.ttf", 14);
}