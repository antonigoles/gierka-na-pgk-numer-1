#pragma once
#include <Game/GameObject.hpp>
#include <MonoShaderRepository.hpp>
#include <random>

// hack for now
class GameObject;
class ColisionManager;

class GameWindow {
private:
    int width; int height;
    
    int N;

    unsigned int gameObjectVAO;

    std::vector<GameObject*> gameObjects;
    std::unordered_map<unsigned int, bool> keyMap;

    std::unordered_map<std::string, bool> flags = {
        {"GAME_FINISHED", false}
    };

    std::uniform_real_distribution<float> dis;
    std::mt19937 gen;

    unsigned int playerObjectID;
public:
    GameWindow(int width, int height, int N, int randomSeed);
    void init();
    void drawWindowFrame(float deltaTime);

    void setWidth(int width);
    void setHeight(int height);

    void setFlag(std::string flag, bool value);

    void setKey(unsigned int key, unsigned int status);
    unsigned int getKey(unsigned int key);

    float getRandom();
    void initRandom(int seed);

    void setPlayerObject(int ID);
    GameObject* getPlayerObject();

    MonoShaderRepository* monoShaderRepository;
    ColisionManager *colisionManager;
};