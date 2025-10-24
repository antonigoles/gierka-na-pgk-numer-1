#pragma once
#include <functional>
#include <glm/vec2.hpp>
#include <vector>
#include <Game/GameObject.hpp>
#include <Game/GameWindow.hpp>

class GameObject;
class GameWindow;

typedef std::vector<glm::vec2> Geometry;

// self, GameWindow, deltaTime
typedef std::function<void(GameObject*, GameWindow*, float)> UpdateHandler;

// Self, Other, ColisionVector, GameWindow, deltaTime
typedef std::function<void(GameObject*, GameObject*, glm::vec2, GameWindow*, float)> ObjectInteractionHandler;

#define PI 3.141592f