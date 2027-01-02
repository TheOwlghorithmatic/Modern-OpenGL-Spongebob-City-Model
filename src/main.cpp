#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
#include "core/Shader.h"
#include "core/Mesh.h"
#include "core/Camera.h"
#include "core/Texture.h"
#include "geometry/Primitives.h"
#include "world/Terrain.h"
#include "world/House.h"
#include "world/KrustyKrab.h"
#include "world/BoatLot.h"
#include "world/GloveWorld.h"
#include "world/RocketPad.h"
#include "core/Sound.h"

Camera cam;
bool firstMouse = true;
double lastX = 400.0, lastY = 300.0;

void mouseCallback(GLFWwindow *win, double xpos, double ypos)
{
    if (glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_RIGHT) != GLFW_PRESS)
    {
        firstMouse = true;
        return;
    }
    if (firstMouse)
    {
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

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *win = glfwCreateWindow(800, 600, "Bikini Bottom", nullptr, nullptr);
    glfwMakeContextCurrent(win);
    glfwSetCursorPosCallback(win, mouseCallback);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);

    Mesh cubeMesh(Primitives::makeCube());
    Mesh cylinderMesh(Primitives::makeCylinder());
    Mesh sphereMesh(Primitives::makeSphere());
    Mesh coneMesh(Primitives::makeCone());
    Shapes shapes{cubeMesh, cylinderMesh, sphereMesh, coneMesh};

    // Lane A (back/north): Pineapple (stays), Chum Bucket (was Patrick), Rock (was Dome)
    float pineappleX = -46.0f, pineappleZ = -31.0f;
    float chumX      = -33.0f, chumZ      = -33.0f;
    float rockX      = -15.0f, rockZ      = -33.0f;

    // Lane B (opposing): Sandy stays at (-26, -6), Krusty Krab sits on the other side of her at (-6, -6)
    float domeX = -26.0f, domeZ = -6.0f;
    float krabX = -6.0f,  krabZ = -6.0f;

    float padX = 36.0f, padZ = -22.0f;

    PineappleHouse pineappleHouse({pineappleX, Terrain::heightAt(pineappleX, pineappleZ), pineappleZ});
    RockHouse rockHouse({rockX, Terrain::heightAt(rockX, rockZ), rockZ});
    DomeHouse domeHouse({domeX, Terrain::heightAt(domeX, domeZ), domeZ}, 10.5f);
    ChumBucket chumBucket({chumX, Terrain::heightAt(chumX, chumZ), chumZ}, 4.0f);
    RocketPad rocketPad({padX, Terrain::heightAt(padX, padZ), padZ});
    Sound rocketSound("assets/audio/rocket_bubbles.mp3");

    Mesh ground(Terrain::makeGround());
    const float waterLevel = 30.0f;
    Mesh water(Terrain::makeWater(waterLevel));
    Shader shader("shaders/basic.vert", "shaders/basic.frag");
    Shader terrainShader("shaders/basic.vert", "shaders/terrain.frag");
    Shader waterShader("shaders/water.vert", "shaders/water.frag");
    Shader skyShader("shaders/sky.vert", "shaders/sky.frag");
    Texture sand("assets/textures/sand.jpeg");

    unsigned int skyVAO;
    glGenVertexArrays(1, &skyVAO);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float lastTime = (float)glfwGetTime();

    float krabDoorOpen = 0.0f;
    bool krabDoorToggle = false;
    bool chumDoorOpen = false;
    bool prevFPressed = false;
    bool flyMode = false;
    bool prevRPressed = false;
    bool prevLPressed = false;

    bool nightMode = false;
    bool prevNPressed = false;
    float nightFactor = 0.0f;

    while (!glfwWindowShouldClose(win))
    {
        float now = (float)glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(win, true);
        if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
            cam.moveForward(dt);
        if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
            cam.moveForward(-dt);
        if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
            cam.moveRight(dt);
        if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS)
            cam.moveRight(-dt);

        if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS)
        {
            flyMode = true;
            cam.moveUp(dt);
        }
        if (glfwGetKey(win, GLFW_KEY_E) == GLFW_PRESS)
        {
            flyMode = true;
            cam.moveUp(-dt);
        }

        // Look around with arrow keys (no mouse needed)
        float lookSpeed = 600.0f * dt;
        float xoff = 0.0f;
        float yoff = 0.0f;

        if (glfwGetKey(win, GLFW_KEY_LEFT) == GLFW_PRESS)
            xoff -= lookSpeed;
        if (glfwGetKey(win, GLFW_KEY_RIGHT) == GLFW_PRESS)
            xoff += lookSpeed;
        if (glfwGetKey(win, GLFW_KEY_UP) == GLFW_PRESS)
            yoff += lookSpeed;
        if (glfwGetKey(win, GLFW_KEY_DOWN) == GLFW_PRESS)
            yoff -= lookSpeed;

        if (xoff != 0.0f || yoff != 0.0f)
            cam.processMouse(xoff, yoff);

        bool rPressed = (glfwGetKey(win, GLFW_KEY_R) == GLFW_PRESS);
        if (rPressed && !prevRPressed)
            flyMode = false;
        prevRPressed = rPressed;

        bool fPressed = (glfwGetKey(win, GLFW_KEY_F) == GLFW_PRESS);
        if (fPressed && !prevFPressed)
        {
            krabDoorToggle = !krabDoorToggle;
            chumDoorOpen = !chumDoorOpen;
        }
        prevFPressed = fPressed;

        bool lPressed = (glfwGetKey(win, GLFW_KEY_L) == GLFW_PRESS);
        if (lPressed && !prevLPressed)
            rocketPad.toggleLaunch();
        prevLPressed = lPressed;
        rocketSound.setPlaying(rocketPad.launching);

        bool nPressed = (glfwGetKey(win, GLFW_KEY_N) == GLFW_PRESS);
        if (nPressed && !prevNPressed)
            nightMode = !nightMode;
        prevNPressed = nPressed;

        float targetNight = nightMode ? 1.0f : 0.0f;
        nightFactor += (targetNight - nightFactor) * std::min(1.0f, dt * 2.5f);

        glm::vec3 krabOrigin(krabX, Terrain::heightAt(krabX, krabZ), krabZ);
        float distToKrab = glm::length(cam.pos - krabOrigin);
        float targetKrabDoor = (krabDoorToggle || distToKrab < 10.0f) ? 1.0f : 0.0f;

        float doorSpeed = 4.0f;
        if (krabDoorOpen < targetKrabDoor)
            krabDoorOpen = std::min(targetKrabDoor, krabDoorOpen + dt * doorSpeed);
        if (krabDoorOpen > targetKrabDoor)
            krabDoorOpen = std::max(targetKrabDoor, krabDoorOpen - dt * doorSpeed);

        float targetChumAngle = chumDoorOpen ? 95.0f : 0.0f;
        chumBucket.doorAngle += (targetChumAngle - chumBucket.doorAngle) * std::min(1.0f, dt * 8.0f);
        chumBucket.interior.screenPulse = 0.5f + 0.5f * std::sin(now * 3.0f);
        rocketPad.update(dt);

        float limit = Terrain::HALF_SIZE - 2.0f;
        cam.pos.x = std::clamp(cam.pos.x, -limit, limit);
        cam.pos.z = std::clamp(cam.pos.z, -limit, limit);

        float floorY = Terrain::heightAt(cam.pos.x, cam.pos.z) + 1.5f;
        if (!flyMode)
            cam.pos.y = floorY;
        else
            cam.pos.y = std::clamp(cam.pos.y, floorY, waterLevel - 1.0f);

        pineappleHouse.collide(cam.pos);
        rockHouse.collide(cam.pos);
        domeHouse.collide(cam.pos);
        chumBucket.collideSmart(cam.pos, chumDoorOpen);

        float lotX = 60.0f, lotZ = 20.0f;
        float lotY = std::max({
            Terrain::heightAt(lotX, lotZ),
            Terrain::heightAt(lotX - 16.0f, lotZ - 12.0f),
            Terrain::heightAt(lotX + 16.0f, lotZ - 12.0f),
            Terrain::heightAt(lotX - 16.0f, lotZ + 12.0f),
            Terrain::heightAt(lotX + 16.0f, lotZ + 12.0f),
            Terrain::heightAt(lotX, lotZ + 12.0f),
            Terrain::heightAt(lotX + 3.1f, lotZ + 8.8f)
        }) + 0.60f;

        float gloveX = 50.0f, gloveZ = -42.0f;
        float gloveY = std::max({
            Terrain::heightAt(gloveX, gloveZ),
            Terrain::heightAt(gloveX - 18.0f, gloveZ - 14.0f),
            Terrain::heightAt(gloveX + 18.0f, gloveZ - 14.0f),
            Terrain::heightAt(gloveX - 18.0f, gloveZ + 14.0f),
            Terrain::heightAt(gloveX + 18.0f, gloveZ + 14.0f)
        }) + 0.5f;

        glm::vec3 krustyLightPos = krabOrigin + glm::vec3(0.0f, 8.8f, 8.5f);
        glm::vec3 chumLightPos   = glm::vec3(chumX, Terrain::heightAt(chumX, chumZ) + 8.2f, chumZ + 7.5f);
        glm::vec3 gloveLightPos  = glm::vec3(gloveX, gloveY + 9.0f, gloveZ + 6.0f);

        int width, height;
        glfwGetFramebufferSize(win, &width, &height);
        if (height > 0)
            glViewport(0, 0, width, height);
        float aspect = height > 0 ? (float)width / height : 1.0f;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 proj = glm::perspective(glm::radians(60.0f), aspect, 0.1f, 300.0f);
        glm::mat4 view = cam.getViewMatrix();

        // 1) background
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);
        skyShader.use();
        skyShader.setMat4("invViewProj", glm::inverse(proj * view));
        skyShader.setVec3("cameraPos", cam.pos);
        skyShader.setFloat("nightFactor", nightFactor);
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
        terrainShader.setFloat("nightFactor", nightFactor);
        terrainShader.setVec3("krustyLightPos", krustyLightPos);
        terrainShader.setVec3("chumLightPos", chumLightPos);
        terrainShader.setVec3("gloveLightPos", gloveLightPos);
        sand.bind();
        ground.draw();

        // 3) opaque objects
        shader.use();
        shader.setMat4("projection", proj);
        shader.setMat4("view", view);
        shader.setVec3("cameraPos", cam.pos);
        shader.setFloat("alpha", 1.0f);
        shader.setInt("patternMode", 0);
        shader.setFloat("nightFactor", nightFactor);
        shader.setVec3("emissiveColor", glm::vec3(0.0f));
        shader.setFloat("emissiveStrength", 0.0f);
        shader.setVec3("krustyLightPos", krustyLightPos);
        shader.setVec3("chumLightPos", chumLightPos);
        shader.setVec3("gloveLightPos", gloveLightPos);

        KrustyKrab::draw(shader, cubeMesh, cylinderMesh, krabOrigin, krabDoorOpen);
        BoatLot::draw(shader, cubeMesh, cylinderMesh, {lotX, lotY, lotZ}, now);
        GloveWorld::draw(shader, cubeMesh, cylinderMesh, sphereMesh, {gloveX, gloveY, gloveZ}, now);

        pineappleHouse.draw(shader, shapes);
        rockHouse.draw(shader, shapes);

        // 4) dome house (contains internal glass blending) + chum bucket + rocket pad
        shader.setFloat("alpha", 1.0f);
        shader.setInt("patternMode", 0);
        shader.setVec3("emissiveColor", glm::vec3(0.0f));
        shader.setFloat("emissiveStrength", 0.0f);
        domeHouse.draw(shader, shapes);

        shader.setFloat("alpha", 1.0f);
        shader.setInt("patternMode", 0);
        shader.setVec3("emissiveColor", glm::vec3(0.0f));
        shader.setFloat("emissiveStrength", 0.0f);
        chumBucket.draw(shader, shapes);

        shader.setFloat("alpha", 1.0f);
        shader.setInt("patternMode", 0);
        shader.setVec3("emissiveColor", glm::vec3(0.0f));
        shader.setFloat("emissiveStrength", 0.0f);
        rocketPad.draw(shader, shapes);

        // 4b) transparent krusty krab glass
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        shader.use();
        shader.setMat4("projection", proj);
        shader.setMat4("view", view);
        shader.setVec3("cameraPos", cam.pos);
        shader.setFloat("nightFactor", nightFactor);
        shader.setVec3("emissiveColor", glm::vec3(0.0f));
        shader.setFloat("emissiveStrength", 0.0f);
        shader.setVec3("krustyLightPos", krustyLightPos);
        shader.setVec3("chumLightPos", chumLightPos);
        shader.setVec3("gloveLightPos", gloveLightPos);
        KrustyKrab::drawGlass(shader, cubeMesh, krabOrigin, krabDoorOpen);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        // 5) transparent water surface
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        waterShader.use();
        waterShader.setMat4("projection", proj);
        waterShader.setMat4("view", view);
        waterShader.setVec3("cameraPos", cam.pos);
        waterShader.setFloat("time", now);
        waterShader.setFloat("nightFactor", nightFactor);
        water.draw();
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
