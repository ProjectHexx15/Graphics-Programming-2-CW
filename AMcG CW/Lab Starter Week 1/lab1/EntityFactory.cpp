#include "EntityFactory.h"

std::shared_ptr<Entity> EntityFactory::Create(std::shared_ptr<Model> model, std::shared_ptr<Material> material, const glm::vec3& position, const glm::vec3& scale, const glm::vec3& rotation)
{
    auto entity = std::make_shared<Entity>(model, material);

    entity->GetTransform().SetPos(position);
    entity->GetTransform().SetScale(scale);
    entity->GetTransform().SetRot(rotation);

    return entity;
}