#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/vec2.hpp>
#include <unordered_map>

class MonoShaderRepository {
private:
    unsigned int lastLoadedShader = -1;

    std::unordered_map<std::string, int> shaderMap;

    unsigned int compileShader(const std::string& source, GLenum type);
    std::string loadFile(const std::string &path);

public:
    MonoShaderRepository();

    unsigned int getShaderProgram(std::string label);

    unsigned int loadShaderProgramAs(
        std::string label,
        std::string vertexCodePath, 
        std::string fragmentCodePath
    );

    void useShaderWithDataByLabel(
        const std::string& label,
        const std::unordered_map<std::string, float>& floatVariables,
        const std::unordered_map<std::string, glm::vec2>& vec2Variables
    );

    void useShaderWithDataByID(
        unsigned int shaderID,
        const std::unordered_map<std::string, float>& floatVariables,
        const std::unordered_map<std::string, glm::vec2>& vec2Variables
    );
};