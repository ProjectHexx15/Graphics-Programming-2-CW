#pragma once

#include <memory>
#include <vector>
#include <iostream>

class Camera;
class Entity;
class Skybox;
class ParticleEmitter;
class Material;
class Shader;
class EnvironmentMap;
class Terrain;
class EntityFactory;

// Creates, manages, renders all objects and systems within the 3D scene

class Scene
{
public:
    Scene();
    ~Scene();

    void Init();
    void Update(float deltaTime);
    void Render();

    void LoadResources();

    void CreateCamera();

    void CreateSkybox();

    void CreateTerrain();

    void CreateMainObjects();

    void PopulateEnvironment();

    void AddEntity(std::shared_ptr<Entity> entity);

    void SetCamera(std::shared_ptr<Camera> camera);
    void SetSkybox(std::shared_ptr<Skybox> skybox);

    void ProcessMouseMotion(int xRel, int yRel);
    void ProcessMouseWheel(float delta);

    std::shared_ptr<Camera> GetCamera() const;

    const std::vector<std::shared_ptr<Entity>>& GetEntities() const;

private:

    std::vector<std::shared_ptr<Entity>> _entitties;

    std::shared_ptr<Entity> _flower;
    std::shared_ptr<Entity> _tree;
    std::shared_ptr<Entity> _rock;
    std::shared_ptr<Entity> _grass;

    std::shared_ptr<Entity> _candy;
    std::shared_ptr<Entity> _lollypop;
    std::shared_ptr<Entity> _sprinkles;

    std::shared_ptr<Shader> pastelShader;

    std::shared_ptr<Material> gemMaterial;
    std::shared_ptr<Shader> gemShader;
    std::shared_ptr<Entity> _gem;

    std::shared_ptr<Material> cupcakeMaterial;
    std::shared_ptr<Shader> cupcakeShader;
    std::shared_ptr<Entity> _cupcake;

    std::shared_ptr<Material> kittyMaterial;
    std::shared_ptr<Shader> kittyShader;
    std::shared_ptr<Entity> _kitty;

    std::shared_ptr<Camera> _camera;
    std::shared_ptr<Skybox> _skybox;

	std::shared_ptr<Terrain> _terrain;
    std::shared_ptr<Shader> _terrainShader;
    std::shared_ptr<Material> _terrainMaterial;

    std::shared_ptr<EnvironmentMap> _environmentMap;


};