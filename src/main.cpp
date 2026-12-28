#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Shader.h"
#include "core/Mesh.h"
#include "core/Camera.h"
#include "geometry/Primitives.h"

Camera cam;
bool firstMouse = true;
double lastX = 400.0, lastY = 300.0;

void mouseCallback(GLFWwindow* win, double xpos, double ypos) {
    if (glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_RIGHT) != GLFW_PRESS) {
        firstMouse = true;
        return;
    }
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    float xoffset = (float)(xpos - lastX);
    float yoffset = (float)(lastY - ypos);
    lastX = xpos;
    lastY = ypos;
    cam.processMouse(xoffset, yoffset);
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(800, 600, "Bikini Bottom", nullptr, nullptr);
    glfwMakeContextCurrent(win);
    glfwSetCursorPosCallback(win, mouseCallback);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);

    Mesh cubeMesh(Primitives::makeCube());
    Mesh cylMesh(Primitives::makeCylinder());
    Mesh sphereMesh(Primitives::makeSphere());
    Mesh coneMesh(Primitives::makeCone());
    Shader shader("shaders/basic.vert", "shaders/basic.frag");

    float lastTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(win)) {
        float now = (float)glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(win, true);
        if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) cam.moveForward(dt);
        if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS) cam.moveForward(-dt);
        if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS) cam.moveRight(dt);
        if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) cam.moveRight(-dt);
        if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS) cam.moveUp(dt);
        if (glfwGetKey(win, GLFW_KEY_E) == GLFW_PRESS) cam.moveUp(-dt);

        glClearColor(0.05f, 0.28f, 0.42f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 proj = glm::perspective(glm::radians(60.0f), 800.0f / 600.0f, 0.1f, 200.0f);
        glm::mat4 view = cam.getViewMatrix();

        shader.use();
        shader.setMat4("projection", proj);
        shader.setMat4("view", view);

        // Seafloor
        glm::mat4 floorM = glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, -1.0f, 0.0f}), {60.0f, 0.5f, 60.0f});
        shader.setMat4("model", floorM);
        shader.setVec3("objectColor", {0.85f, 0.75f, 0.45f});
        cubeMesh.draw();

        // Placeholder SpongeBob box
        glm::mat4 boxM = glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, 0.5f, 0.0f}), {2.0f, 3.0f, 2.0f});
        shader.setMat4("model", boxM);
        shader.setVec3("objectColor", {0.95f, 0.72f, 0.15f});
        cubeMesh.draw();

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}