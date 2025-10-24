#include <Game/GameWindow.hpp>
#include <Game/GameTypes.hpp>
#include <Game/ColisionManager.hpp>
#include <random>
#include <GLFW/glfw3.h>
#include <iostream>

GameWindow::GameWindow(int width, int height, int N, int randomSeed) 
: width(width), height(height), N(N)
{
    this->monoShaderRepository = new MonoShaderRepository();
    this->colisionManager = new ColisionManager();

    this->initRandom(randomSeed);
};

float GameWindow::getRandom() {
    return this->dis(this->gen);
};

void GameWindow::initRandom(int seed) {        
    this->gen = std::mt19937(seed);
    this->dis = std::uniform_real_distribution<float>(0.0f, 1.0f);
};

void GameWindow::setFlag(std::string flag, bool value) {
    this->flags[flag] = value;
}

void updatePlayer(
    GameObject *gameObject, 
    GameWindow *gameWindow, 
    float deltaTime
) {
    float velocity = 0.0f; 
    float rotation = 0.0f;

    if (gameWindow->getKey(GLFW_KEY_UP) == GLFW_PRESS) {
        velocity += 1.0f;
    }

    if (gameWindow->getKey(GLFW_KEY_DOWN) == GLFW_PRESS) {
        velocity -= 1.0f;
    }

    if (gameWindow->getKey(GLFW_KEY_LEFT) == GLFW_PRESS) {
        rotation += 1.0f;
    }

    if (gameWindow->getKey(GLFW_KEY_RIGHT) == GLFW_PRESS) {
        rotation -= 1.0f;
    }

    gameObject->setRotation(
        gameObject->getRotation() + rotation * deltaTime * 2.5f
    );

    glm::vec2 forwardVector = {
        cos(gameObject->getRotation()),
        sin(gameObject->getRotation())
    };

    gameObject->setPosition(
        gameObject->getPosition() + forwardVector * deltaTime * 0.5f * velocity
    );

    int coliderID = (int)gameObject->sGet("coliderID");
    bool hasColided = gameWindow->colisionManager->checkCollisionByID(coliderID);
    if (hasColided) {
        // fire colision checking to not steal event handling from other objects
        gameWindow->colisionManager->checkColisions(gameWindow, deltaTime);

        gameObject->setPosition(
            gameObject->getPosition() - forwardVector * deltaTime * 0.5f * velocity
        );
        gameObject->setRotation(
            gameObject->getRotation() - rotation * deltaTime * 2.5f
        );
    }
}

void handleFinishColision(
    GameObject *gameObject, 
    GameObject *otherObject, 
    glm::vec2 colisionVector,
    GameWindow *gameWindow, 
    float deltaTime 
) {
    gameWindow->setFlag("GAME_FINISHED", true);
}

void GameWindow::init() {
    // Load obstacle shader
    const unsigned int obstacleShader = this->monoShaderRepository->loadShaderProgramAs(
        "obstacleShader",
        "shaders/DiamondShaders/Obstacle.vert",
        "shaders/DiamondShaders/Obstacle.frag"
    );

    const unsigned int playerShader = this->monoShaderRepository->loadShaderProgramAs(
        "playerShader",
        "shaders/DiamondShaders/Player.vert",
        "shaders/DiamondShaders/Player.frag"
    );

    const unsigned int finishShader = this->monoShaderRepository->loadShaderProgramAs(
        "finishShader",
        "shaders/DiamondShaders/Finish.vert",
        "shaders/DiamondShaders/Finish.frag"
    );

    const unsigned int backgroundShader = this->monoShaderRepository->loadShaderProgramAs(
        "backgroundShader",
        "shaders/Misc/Background.vert",
        "shaders/Misc/Background.frag"
    );

    Geometry diamondGeometry = {
        {0.0f, -0.25f},
        {1.0f, 0.0f},
        {0.0f, 0.25f},

        {0.0f, 0.25f},
        {-1.0f, 0.0f},
        {0.0f, -0.25f},
    };

    Geometry backgroundGeometry = {
        {-1.0f, -1.0f},
        {1.0f, -1.0f},
        {1.0f, 1.0f},

        {-1.0f, -1.0f},
        {1.0f, 1.0f},
        {-1.0f, 1.0f},
    };

    // Setup background
    GameObject *backgroundGameObject = new GameObject(
        backgroundGeometry, 
        backgroundShader,
        {}
    );

    // Setup walls as out of bounds objects with colissions
    GameObject *wallsGameObject = new GameObject(
        {
            // left wall
            {-1.0f, -2.0f},
            {-1.0f, 2.0f},
            {-1.5f, 2.0f},

            {-1.5f, -2.0f},
            {-1.0f, -2.0f},
            {-1.5f, 2.0f},

            // right wall
            {1.0f, -2.0f},
            {1.0f, 2.0f},
            {1.5f, 2.0f},

            {1.5f, -2.0f},
            {1.0f, -2.0f},
            {1.5f, 2.0f},

            //top wall
            {-2.0f, 1.0f},
            {2.0f, 1.0f},
            {2.0f, 1.5f},

            {-2.0f, 1.0f},
            {2.0f, 1.5f},
            {-2.0f, 1.5f},

            //bottom wall
            {-2.0f, -1.0f},
            {2.0f, -1.0f},
            {2.0f, -1.5f},

            {-2.0f, -1.0f},
            {2.0f, -1.5f},
            {-2.0f, -1.5f}
        }, 
        backgroundShader,
        {}
    );

    this->colisionManager->addObject(
        wallsGameObject,
        STATIC
    );

    const int N = this->N;
    
    const float fN = (float)N;

    // Setup player
    GameObject *playerGameObject = new GameObject(
        diamondGeometry, 
        playerShader,
        {updatePlayer}
    );

    int playerColiderID = this->colisionManager->addObject(
        playerGameObject,
        DYNAMIC
    );

    // Let's hope types here wont break
    playerGameObject->sSet("coliderID", playerColiderID);


    playerGameObject->setPosition({-0.88f, -0.88f});
    playerGameObject->setScale(0.7f / fN);
    playerGameObject->setRotation((1.0f / 8.0f) * 2.0f * PI);

    // Setup finish
    GameObject *finishGameObject = new GameObject(
        diamondGeometry, 
        finishShader,
        {}
    );

    int finishColiderID = this->colisionManager->addObject(
        finishGameObject,
        DYNAMIC
    );

    this->colisionManager->registerHandler(finishColiderID, handleFinishColision);


    finishGameObject->setPosition({0.88f, 0.88f});
    finishGameObject->setScale(0.7f / fN);
    finishGameObject->setRotation((1.0f / 8.0f) * 2.0f * PI);

    this->gameObjects.push_back(backgroundGameObject);
    this->gameObjects.push_back(playerGameObject);
    this->setPlayerObject(this->gameObjects.size()-1);
    this->gameObjects.push_back(finishGameObject);

    // Build obstacles
    for (int x  = 0; x < N; x++ ) {
        for (int y = 0; y < N; y++) {
            if ((x == N - 1 && y == 0) || (x == 0 && y == N - 1)) continue;
            float fx = (float)x;
            float fy = (float)y;
            GameObject *obj = new GameObject(
                diamondGeometry, 
                obstacleShader,
                {}
            );
            obj->setPosition(
                {
                    ((fx / (fN - 1.0f)) * 2.0f - 1.0f) * 0.88f, 
                    (-(fy / (fN - 1.0f)) * 2.0f + 1.0f) * 0.88f
                }
            );
            obj->setScale(0.7f / fN);
            obj->setRotation(this->getRandom() * 2.0f * PI);
            this->gameObjects.push_back(obj);
            this->colisionManager->addObject(
                obj,
                STATIC
            );
        }
    }

    // build VBOs for Game objects
    std::vector<float> combinedFlat;

    for (auto gameObject : this->gameObjects) {
        for (auto vec : gameObject->getGeometry()) {
            combinedFlat.push_back(vec.x);
            combinedFlat.push_back(vec.y);
            combinedFlat.push_back(0.0f);
        }
    }

    unsigned int GOVAO, GOVBO;
    glGenVertexArrays(1, &GOVAO);
    glGenBuffers(1, &GOVBO);

    this->gameObjectVAO = GOVAO;

    glBindVertexArray(GOVAO);
    glBindBuffer(GL_ARRAY_BUFFER, GOVBO);
    glBufferData(GL_ARRAY_BUFFER, combinedFlat.size() * sizeof(float),
                     combinedFlat.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

void GameWindow::drawWindowFrame(float deltaTime) {
    static float gameFinishedTimer = 0.0f;
    // handle colision logic
    this->colisionManager->checkColisions(this, deltaTime);

    // draw game objects
    glBindVertexArray(this->gameObjectVAO);
    size_t drawnSoFar = 0;
    
    bool gameFinished = this->flags["GAME_FINISHED"];
    if (gameFinished) gameFinishedTimer += deltaTime;

    for (auto gameObject : this->gameObjects) {
        gameObject->runUpdateScripts(this, deltaTime);
        this->monoShaderRepository->useShaderWithDataByID(
            gameObject->getShaderProgram(),
            {
                {"rotation", gameObject->getRotation()},
                {"scale", gameObject->getScale()},
                {"totalTime", glfwGetTime()},
                {"finishAnimationTime", gameFinishedTimer}
            },
            {
                {"position", gameObject->getPosition()},
                {"playerObjectPosition", this->getPlayerObject()->getPosition()}
            }
        );
        glDrawArrays(GL_TRIANGLES, drawnSoFar, gameObject->getGeometry().size());
        drawnSoFar += gameObject->getGeometry().size();
    }
};

void GameWindow::setHeight(int height) {
    this->height = height;
}

void GameWindow::setWidth(int width) {
    this->width = width;
}

void GameWindow::setKey(unsigned int key, unsigned int status) {
    this->keyMap[key] = status;
};

unsigned int GameWindow::getKey(unsigned int key) {
    return this->keyMap[key];
};


void GameWindow::setPlayerObject(int ID) {
    this->playerObjectID = ID;
};

GameObject* GameWindow::getPlayerObject() {
    return this->gameObjects[this->playerObjectID];
};