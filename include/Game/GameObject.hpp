#pragma once
#include "./GameTypes.hpp"
#include <Game/GameWindow.hpp>
#include <string>
#include <unordered_map>


// hack for now
class GameWindow;

class GameObject {
private:
    const Geometry geometry; 

    unsigned int shaderProgram;

    glm::vec2 position = {0.0f,0.0f};
    float scale = 1.0f;
    float rotation = 0.0f;

    std::unordered_map<std::string, float> scriptVariables;
    std::vector<UpdateHandler> updateScripts;
public:
    GameObject(
        Geometry geometry, 
        unsigned int shaderProgram,
        std::vector<UpdateHandler> updateScripts
    );

    const Geometry& getGeometry();
    unsigned int getShaderProgram();
    glm::vec2 getPosition();
    float getScale();
    float getRotation();

    void setPosition(glm::vec2 position);
    void setScale(float scale);
    void setRotation(float rotation);

    void print_debug();
    void runUpdateScripts(GameWindow *gameWindow, float deltaTime);

    // Set script variable
    void sSet(std::string label, float value);
    
    // Get script variable
    float sGet(std::string label);

    // Check if script variable exists
    bool sExists(std::string label);
};