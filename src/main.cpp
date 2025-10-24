#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <Game/GameWindow.hpp>
#include <cmath>

GameWindow *globalGameWindow;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // force 1:1 aspect ratio
    int nwidth = width > height ? height : width;
    int nheight = nwidth;
    
    int xcenter = width / 2 - nwidth / 2;
    int ycenter = height / 2 - nheight / 2;
    glViewport(xcenter, ycenter, nwidth, nheight);

    globalGameWindow->setHeight(nwidth);
    globalGameWindow->setHeight(nheight);
}

int main(int argc, char *argv[]) {
    int N = 10;
    int randomSeed = 1234567;
    // usage ./program <N> <random seed>
    
    if (argc > 1) {
        N = std::stoi(argv[1]);
    }

    if (argc > 2) {
        randomSeed = std::stoi(argv[2]);
    }

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4); // 4x MSAA

    GLFWwindow* window = glfwCreateWindow(1024, 1024, "Labirynt", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    glfwSwapInterval(0); // get rid of VSYNC

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    globalGameWindow = new GameWindow(1024, 1024, N, randomSeed);
    globalGameWindow->init();
    

    
    // Main loop
    float deltaTime = 0.0f;
    float fpsTimer = 0.0f;
    float frames = 0.0;
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        globalGameWindow->setKey(GLFW_KEY_UP, glfwGetKey(window, GLFW_KEY_UP));
        globalGameWindow->setKey(GLFW_KEY_LEFT, glfwGetKey(window, GLFW_KEY_LEFT));
        globalGameWindow->setKey(GLFW_KEY_RIGHT, glfwGetKey(window, GLFW_KEY_RIGHT));
        globalGameWindow->setKey(GLFW_KEY_DOWN, glfwGetKey(window, GLFW_KEY_DOWN));

        double stamp = glfwGetTime();
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        globalGameWindow->drawWindowFrame(deltaTime);

        glfwSwapBuffers(window);
        float newDeltaTime = glfwGetTime() - stamp;
        // if the difference is more than 5%, lets print debug info
        if (fpsTimer >= 1.0f) {
            std::cout << "avg Frame time: " << fpsTimer/frames << ", FPS: " << (int)(frames/fpsTimer) << "\n"; 
            fpsTimer = 0.0f;
            frames = 0.0f;
        }
        deltaTime = newDeltaTime;
        fpsTimer += deltaTime;
        frames++;
    }

    glfwTerminate();
    return 0;
}
