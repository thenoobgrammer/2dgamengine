#pragma once

#include <SDL.h>

#include "../AssetStore/AssetStore.h"
#include "../ECS/EntityManager.h"
#include "../EventBus/EventBus.h"
#include "../Factory/EnemyFactory.h"
#include "../Factory/ItemFactory.h"
#include "../Factory/LevelFactory.h"
#include "../Factory/MeshFactory.h"
#include "../Renderer/MeshRenderer.h"
#include "../Renderer/QuadRenderer.h"

inline constexpr int FPS = 60;
inline constexpr int MILLISECONDS_PER_FRAME = 1000 / FPS;
inline constexpr const char* GAME_TITLE = "3D Game Engine";
inline constexpr int DEFAULT_WINDOW_WIDTH = 1280;
inline constexpr int DEFAULT_WINDOW_HEIGHT = 720;
inline constexpr double GRAVITY = 30.0f;

struct Camera {
    glm::vec3 position;
    glm::vec3 target;
};

class Game {
private:
    bool isRunning;
    bool debug;
    int msPreviousFrame = 0;
    SDL_Window* win;
    SDL_GLContext context;
    std::unique_ptr<MeshRenderer> renderer;
    Camera camera;
    GLuint meshProgram;

    std::unique_ptr<Registry> registry;
    std::unique_ptr<AssetStore> assetStore;
    std::unique_ptr<EventBus> eventBus;
    std::unique_ptr<EnemyFactory> enemyFactory;
    std::unique_ptr<LevelFactory> levelFactory;
    std::unique_ptr<ItemFactory> itemFactory;
    std::unique_ptr<MeshFactory> meshFactory;

    void RegisterSystems() const;

    void createMeshProgram();
    void createContextWindow();
    void initializeCamera();
    void loadAssets() const;
    void loadFonts() const;
    void player() const;
    void ground() const;
    void wall() const;

public:
    Game();
    ~Game();
    void Initialize();
    void Run();
    void ProcessInput();
    void Update();
    void Render() const;
    void Destroy() const;
    void LoadSandbox() const;

    static int mapWidth;
    static int mapHeight;
    static int mouseX;
    static int mouseY;
};