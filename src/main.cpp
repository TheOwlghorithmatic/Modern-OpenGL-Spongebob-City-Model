#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include "core/Shader.h"
#include "core/Mesh.h"
#include "core/Camera.h"
#include "core/Texture.h"
#include "geometry/Primitives.h"
#include "world/Terrain.h"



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
    Mesh ground(Terrain::makeGround());
    const float waterLevel = 30.0f;
    Mesh water(Terrain::makeWater(waterLevel));
    Shader shader("shaders/basic.vert", "shaders/basic.frag");
    Shader terrainShader("shaders/basic.vert", "shaders/terrain.frag");
    Shader waterShader("shaders/water.vert", "shaders/water.frag");
    Shader skyShader("shaders/sky.vert", "shaders/sky.frag");
    Texture sand("C:/opengl/Modern-OpenGL-Spongebob-City-Model/assets/textures/sand.jpeg");

    unsigned int skyVAO;
    glGenVertexArrays(1, &skyVAO);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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

        // keep the camera inside the world, above the ground, under the water
        float limit = Terrain::HALF_SIZE - 2.0f;
        cam.pos.x = std::clamp(cam.pos.x, -limit, limit);
        cam.pos.z = std::clamp(cam.pos.z, -limit, limit);
        float floorY = Terrain::heightAt(cam.pos.x, cam.pos.z) + 1.5f;
        cam.pos.y = std::clamp(cam.pos.y, floorY, waterLevel - 1.0f);

        int width, height;
        glfwGetFramebufferSize(win, &width, &height);
        if (height > 0) glViewport(0, 0, width, height);
        float aspect = height > 0 ? (float)width / height : 1.0f;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 proj = glm::perspective(glm::radians(60.0f), aspect, 0.1f, 300.0f);
        glm::mat4 view = cam.getViewMatrix();

        // 1) background
        glDisable(GL_DEPTH_TEST);
        skyShader.use();
        skyShader.setMat4("invViewProj", glm::inverse(proj * view));
        skyShader.setVec3("cameraPos", cam.pos);
        glBindVertexArray(skyVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glEnable(GL_DEPTH_TEST);

        // 2) sand
        terrainShader.use();
        terrainShader.setMat4("projection", proj);
        terrainShader.setMat4("view", view);
        terrainShader.setMat4("model", glm::mat4(1.0f));
        terrainShader.setVec3("cameraPos", cam.pos);
        terrainShader.setFloat("time", now);
        sand.bind();
        ground.draw();

        // 3) objects
        shader.use();
        shader.setMat4("projection", proj);
        shader.setMat4("view", view);
        shader.setVec3("cameraPos", cam.pos);

        glm::mat4 boxM = glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, 1.5f, 0.0f}), {2.0f, 3.0f, 2.0f});
        shader.setMat4("model", boxM);
        shader.setVec3("objectColor", {0.95f, 0.0f, 0.0f});
        cubeMesh.draw();

        // 4) transparent water surface
        glEnable(GL_BLEND);
        glDepthMask(GL_FALSE);
        waterShader.use();
        waterShader.setMat4("projection", proj);
        waterShader.setMat4("view", view);
        waterShader.setVec3("cameraPos", cam.pos);
        waterShader.setFloat("time", now);
        water.draw();
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}