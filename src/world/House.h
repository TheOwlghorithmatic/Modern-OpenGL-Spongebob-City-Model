#pragma once
#include <glm/glm.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

struct Shapes {
    const Mesh& cube;
    const Mesh& cylinder;
    const Mesh& sphere;
    const Mesh& cone;
};

class House {
public:
    House(glm::vec3 position, float radius) : position(position), radius(radius) {}
    virtual ~House() = default;
    virtual void draw(const Shader& shader, const Shapes& s) const = 0;
    void collide(glm::vec3& p) const;
protected:
    void part(const Shader& shader, const Mesh& mesh, glm::vec3 offset, glm::vec3 size,
              glm::vec3 color, float tilt = 0.0f, glm::vec3 axis = {1, 0, 0}) const;
    glm::vec3 position;
    float radius;
};

class PineappleHouse : public House {
public:
    explicit PineappleHouse(glm::vec3 position) : House(position, 4.2f) {}
    void draw(const Shader& shader, const Shapes& s) const override;
};

class RockHouse : public House {
public:
    explicit RockHouse(glm::vec3 position) : House(position, 4.0f) {}
    void draw(const Shader& shader, const Shapes& s) const override;
};

class DomeHouse : public House {
public:
    using House::House;
    void draw(const Shader& sh, const Shapes& s) const override;
};

#include "ChumBucketInterior.h"

class ChumBucket : public House {
public:
    using House::House;
    float doorAngle = 0.0f;
    bool showInterior = true;
    ChumBucketInterior interior;
    void draw(const Shader& sh, const Shapes& s) const override;
    void collideSmart(glm::vec3& p, bool doorOpen) const;
};
