#pragma once

#include <memory>

#include "Entity.h"
#include "Model.h"
#include "Material.h"

// Simplifies entitiy creation by confirging comon entity components
class EntityFactory
{
public:

    static std::shared_ptr<Entity> Create(std::shared_ptr<Model> model, std::shared_ptr<Material> material, const glm::vec3& position, const glm::vec3& scale, const glm::vec3& rotation);
};