#pragma once
#include <vector>
#include <Game/GameObject.hpp>
#include <Game/GameTypes.hpp>

enum ColiderType {
    STATIC,
    DYNAMIC
};

class GameObject;

class ColisionManager {
private:
    std::vector<GameObject*> gameObjects;

    std::unordered_map<int, ColiderType> coliderTypeMap;
    std::unordered_map<int, ObjectInteractionHandler> colisionHandlers;

    bool checkColisionOfTwoObjects(int ID, int otherID, glm::vec2& colVec);
public:
    ColisionManager();
    
    int addObject(GameObject* object, ColiderType coliderType);
    void registerHandler(int index, ObjectInteractionHandler handler);

    void checkColisions(GameWindow *gameWindow, float deltaTime);
    
    bool checkCollisionByID(int ID);
};