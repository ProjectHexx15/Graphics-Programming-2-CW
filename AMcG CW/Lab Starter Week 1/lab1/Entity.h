#pragma once

#include <memory>

class Model;
class Material;
class Camera;

#include "Transform.h"

class Entity
{
public:

    Entity(std::shared_ptr<Model> model, std::shared_ptr<Material> material);

    Transform& GetTransform();

    void Draw(const Camera& camera, float explosionAmount = 0.0f) const;

    enum class LODLevel
    {
        High,
        Medium,
        Low
    };

    LODLevel GetLOD(float distance) const;

    void SetExplosionOffset(float offset);
    float GetExplosionOffset() const;

    void SetExplodingObject(bool value);
    bool IsExplodingObject() const;

private:

    bool _isExplodingObject = false;
    float _explosionOffset = 0.0f;

    Transform _transform;

    std::shared_ptr<Model> _model;
    std::shared_ptr<Material> _material;
};