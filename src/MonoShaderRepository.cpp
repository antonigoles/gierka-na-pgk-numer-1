#include <MonoShaderRepository.hpp>
#include <iostream>

#include <fstream>
#include <sstream>
#include <iostream>


MonoShaderRepository::MonoShaderRepository() {};

unsigned int MonoShaderRepository::getShaderProgram(std::string label) {
    if (this->shaderMap.find(label) != this->shaderMap.end()) {
        return this->shaderMap[label];
    }

    throw std::invalid_argument("No such shader program as \"" + label + "\"");
};

std::string MonoShaderRepository::loadFile(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open())
        throw std::runtime_error(std::string("Could not open shader file: ") + path);

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
};

unsigned int MonoShaderRepository::compileShader(const std::string& source, GLenum type) {
    unsigned int shader = glCreateShader(type);

    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compilation error: " << infoLog << std::endl;
        throw std::runtime_error("Shader compilation failed!");
    }

    return shader;
};



unsigned int MonoShaderRepository::loadShaderProgramAs(
    std::string label,
    std::string vertexCodePath, 
    std::string fragmentCodePath
) {
    std::string vertexCode = loadFile(vertexCodePath);
    std::string fragmentCode = loadFile(fragmentCodePath);

    unsigned int vertex = compileShader(vertexCode.c_str(), GL_VERTEX_SHADER);
    unsigned int fragment = compileShader(fragmentCode.c_str(), GL_FRAGMENT_SHADER);

    unsigned int ID = glCreateProgram();
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);
    glLinkProgram(ID);

    int success;
    char infoLog[512];
    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(ID, 512, nullptr, infoLog);
        std::cerr << "Linking error: " << infoLog << std::endl;
        throw std::runtime_error("Shader linking failed!");
    }

    this->shaderMap[label] = ID;

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return ID;
};

void MonoShaderRepository::useShaderWithDataByLabel(
    const std::string& label,
    const std::unordered_map<std::string, float>& floatVariables,
    const std::unordered_map<std::string, glm::vec2>& vec2Variables
) {
    unsigned int shaderID = this->getShaderProgram(label);
    this->useShaderWithDataByID(shaderID, floatVariables, vec2Variables);
};

void MonoShaderRepository::useShaderWithDataByID(
    unsigned int shaderID,
    const std::unordered_map<std::string, float>& floatVariables,
    const std::unordered_map<std::string, glm::vec2>& vec2Variables
) {
    if (this->lastLoadedShader != shaderID) glUseProgram(shaderID);
    this->lastLoadedShader = shaderID;

    for (auto variable : floatVariables) {
        glUniform1f(
            glGetUniformLocation(shaderID, variable.first.c_str()), 
            variable.second
        );
    }

    for (auto variable : vec2Variables) {
        glUniform2f(
            glGetUniformLocation(shaderID, variable.first.c_str()), 
            variable.second.x, 
            variable.second.y
        );
    }
};