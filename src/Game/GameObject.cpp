#include <Game/GameObject.hpp>
#include <iostream>
#include <Game/GameWindow.hpp>


GameObject::GameObject(
    Geometry geometry, 
    unsigned int shaderProgram, 
    std::vector<UpdateHandler> updateScripts
) : geometry(geometry), shaderProgram(shaderProgram), updateScripts(updateScripts)
{};

void GameObject::runUpdateScripts(GameWindow *gameWindow, float deltaTime) {
    for (auto fun : this->updateScripts) {
        fun(this, gameWindow, deltaTime);
    }
}

void GameObject::sSet(std::string label, float value) {
    this->scriptVariables[label] = value;
};

float GameObject::sGet(std::string label) {
    return this->scriptVariables[label];
};

bool GameObject::sExists(std::string label) {
    return this->scriptVariables.find(label) != this->scriptVariables.end();
};

const Geometry& GameObject::getGeometry() {
    return this->geometry;
};

unsigned int GameObject::getShaderProgram() {
    return this->shaderProgram;
};

glm::vec2 GameObject::getPosition() {
    return this->position;
};

float GameObject::getScale() {
    return this->scale;
};

float GameObject::getRotation() {
    return this->rotation;
};

void GameObject::setPosition(glm::vec2 position) {
    this->position = position;
};

void GameObject::setScale(float scale) {
    this->scale = scale;
};

void GameObject::setRotation(float rotation){
    this->rotation = rotation;
};


void GameObject::print_debug() {
    std::cout << "=== GameObject Data ===\n";
    std::cout << "Position: (" << this->position.x << "," << this->position.x  << ")\n";
    std::cout << "Rotation: (" << this->rotation << ")\n";
    std::cout << "Scale: (" << this->scale << ")\n";
}

