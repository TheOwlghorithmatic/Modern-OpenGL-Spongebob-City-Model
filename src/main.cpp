#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Shader.h"
#include "geometry/Primitives.h"

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* win = glfwCreateWindow(800, 600, "Bikini Bottom", nullptr, nullptr);
    glfwMakeContextCurrent(win);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);

    auto cubeVerts = Primitives::makeCube();

    unsigned int vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, cubeVerts.size() * sizeof(Vertex), cubeVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glEnableVertexAttribArray(2);

    Shader shader("shaders/basic.vert", "shaders/basic.frag");
    glm::vec3 camPos(0.0f, 3.0f, 10.0f);

    while (!glfwWindowShouldClose(win)) {
        if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) camPos.z -= 0.08f;
        if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS) camPos.z += 0.08f;
        if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) camPos.x -= 0.08f;
        if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS) camPos.x += 0.08f;
        if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS) camPos.y += 0.08f;
        if (glfwGetKey(win, GLFW_KEY_E) == GLFW_PRESS) camPos.y -= 0.08f;

        glClearColor(0.05f, 0.28f, 0.42f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 proj = glm::perspective(glm::radians(60.0f), 800.0f/600.0f, 0.1f, 200.0f);
        glm::mat4 view = glm::lookAt(camPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        shader.use();
        shader.setMat4("projection", proj);
        shader.setMat4("view", view);

        // Seafloor
        glm::mat4 floorM = glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, -1.0f, 0.0f}), {60.0f, 0.5f, 60.0f});
        shader.setMat4("model", floorM);
        shader.setVec3("objectColor", {0.85f, 0.75f, 0.45f});
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, (int)cubeVerts.size());

        // Placeholder pineapple box
        glm::mat4 boxM = glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, 0.5f, 0.0f}), {2.0f, 3.0f, 2.0f});
        shader.setMat4("model", boxM);
        shader.setVec3("objectColor", {0.95f, 0.72f, 0.15f});
        glDrawArrays(GL_TRIANGLES, 0, (int)cubeVerts.size());

        glfwSwapBuffers(win);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
