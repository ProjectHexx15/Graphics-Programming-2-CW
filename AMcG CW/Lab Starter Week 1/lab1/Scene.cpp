#include "Scene.h"
#include "Camera.h"
#include "Shader.h"
#include "Mesh.h"
#include "Transform.h"
#include "Skybox.h"
#include "Entity.h"
#include "Material.h"
#include "ObjectLoader.h"
#include "ResourceManager.h"
#include "EnviornmentMap.h"
#include "Terrain.h"
#include "EntityFactory.h"

#include <SDL/SDL.h>
#include <cmath>
#include <cstdlib>

Scene::Scene()
{

}

Scene::~Scene()
{

}

void Scene::Init()
{
    CreateCamera();
    LoadResources();
    CreateSkybox();
    CreateTerrain();
    CreateMainObjects();
    PopulateEnvironment();
}

void Scene::CreateCamera()
{
    _camera = std::make_shared<Camera>(10.0f, 1280.0f / 720.0f);
}

void Scene::CreateSkybox()
{
    std::vector<std::string> faces =
    {
        "..\\Assets\\Textures\\right.png",
        "..\\Assets\\Textures\\left.png",
        "..\\Assets\\Textures\\top.png",
        "..\\Assets\\Textures\\bottom.png",
        "..\\Assets\\Textures\\front.png",
        "..\\Assets\\Textures\\back.png"
    };

    _environmentMap = std::make_shared<EnvironmentMap>(faces);

    _skybox = std::make_shared<Skybox>(_environmentMap);
}

void Scene::CreateTerrain()
{
    _terrainShader = ResourceManager::GetShader("Terrain");

    _terrainMaterial = std::make_shared<Material>(_terrainShader, ResourceManager::GetTexture("TerrainTexture"));

    _terrain = std::make_shared<Terrain>(0, 0, 50.0f);

    _terrain->GenerateTerrain();
}

void Scene::CreateMainObjects()
{
    auto gemMaterial = ResourceManager::GetMaterial("gemMaterial");

    if (!gemMaterial)
    {
        return;
    }

    gemMaterial->SetEnvironmentMap(_environmentMap->GetCubemap());
    _gem = EntityFactory::Create(ResourceManager::GetModel("Gem"), gemMaterial, glm::vec3(0.0f, 5.0f, 0.0f), glm::vec3(1.75f), glm::vec3(0.0f));
    AddEntity(_gem);

    _kitty = EntityFactory::Create(ResourceManager::GetModel("Kitty"), ResourceManager::GetMaterial("kittyMaterial"), glm::vec3(0.0f, 0.0f, -3.0f), glm::vec3(1.5f), glm::vec3(0.0f));
    AddEntity(_kitty);
}

void Scene::PopulateEnvironment()
{
    auto cupcakeModel = ResourceManager::GetModel("Cupcake");

    auto cupcakeMaterial = ResourceManager::GetMaterial("cupcakeMaterial");
    auto candyMaterial = ResourceManager::GetMaterial("candyMaterial");
    auto sprinkleMaterial = ResourceManager::GetMaterial("sprinkleMaterial");

    auto lollyModel = ResourceManager::GetModel("Lollypop");
    auto candyModel = ResourceManager::GetModel("Candy");
    auto sprinkleModel = ResourceManager::GetModel("Sprinkles");

    auto treeMaterial = std::make_shared<Material>(ResourceManager::GetShader("Pastel"), ResourceManager::GetTexture("TreeTexture"));
    auto rockMaterial = std::make_shared<Material>(ResourceManager::GetShader("Pastel"), ResourceManager::GetTexture("RockTexture"));
    auto flowerMaterial = std::make_shared<Material>(ResourceManager::GetShader("Pastel"), ResourceManager::GetTexture("FlowerTexture"));
    auto grassMaterial = std::make_shared<Material>(ResourceManager::GetShader("Pastel"), ResourceManager::GetTexture("GrassTexture"));

    auto lollyMaterial = std::make_shared<Material>(ResourceManager::GetShader("Candy"), ResourceManager::GetTexture("LollypopTexture"));


    auto CreateRandomObjects = [&](std::shared_ptr<Model> model, std::shared_ptr<Material> material, int count, float minScale,float maxScale)
        {
            for (int i = 0; i < count; i++)
            {
                float x = ((rand() % 200) - 100) * 0.15f;
                float z = ((rand() % 200) - 100) * 0.15f;
                float scale = minScale + ((float)rand() / RAND_MAX) * (maxScale - minScale);
                float y = _terrain->GetHeight(x, z);

                auto entity = EntityFactory::Create(model, material, glm::vec3( x, y + scale * 0.15f, z), glm::vec3(scale), glm::vec3(0.0f, rand() % 360, 0.0f));
                AddEntity(entity);
            }
        };

    CreateRandomObjects(ResourceManager::GetModel("Tree"), treeMaterial, 10, 3.0f,5.0f);
    CreateRandomObjects(ResourceManager::GetModel("Rock"), rockMaterial, 12, 0.5f, 1.0f);
    CreateRandomObjects(ResourceManager::GetModel("Flower"), flowerMaterial, 40, 0.25f, 0.6f);
    CreateRandomObjects(ResourceManager::GetModel("Grass"), grassMaterial, 80, 0.15f, 0.4f);

    for (int i = 0; i < 15; i++)
    {
        float x = ((rand() % 120) - 60) * 0.1f;
        float z = -6.0f - (rand() % 60) * 0.1f;
        float y = _terrain->GetHeight(x, z);

        auto cupcake = EntityFactory::Create(cupcakeModel, cupcakeMaterial, glm::vec3(x, y + 0.3f, z), glm::vec3(1.0f + ((float)rand() / RAND_MAX) * 0.5f), glm::vec3(0.0f, rand() % 360, 0.0f));

        AddEntity(cupcake);
    }

    for (int i = 0; i < 20; i++)
    {
        float x = ((rand() % 160) - 80) * 0.1f;
        float z = ((rand() % 160) - 80) * 0.1f;
        float y = _terrain->GetHeight(x, z);

        auto sprinkle = EntityFactory::Create(sprinkleModel, sprinkleMaterial, glm::vec3( x, y + 0.25f, z), glm::vec3(0.15f), glm::vec3(0.0f, rand() % 360, 0.0f));

        AddEntity(sprinkle);
    }

    std::vector<glm::vec2> landmarkPositions =
    {
        glm::vec2(14.0f, 12.0f),
        glm::vec2(-14.0f, 10.0f),
        glm::vec2(12.0f, -14.0f),
        glm::vec2(-12.0f, -12.0f),
        glm::vec2(0.0f, 18.0f)
    };

    for (const auto& pos : landmarkPositions)
    {
        float y = _terrain->GetHeight(pos.x, pos.y);

        auto giantCupcake = EntityFactory::Create(cupcakeModel, cupcakeMaterial, glm::vec3(pos.x, y + 0.6f, pos.y), glm::vec3(2.0f + ((float)rand() / RAND_MAX)), glm::vec3(0.0f, rand() % 360, 0.0f));

        giantCupcake->SetExplodingObject(true);
        giantCupcake->SetExplosionOffset(((float)rand() / RAND_MAX) * 20.0f);

        AddEntity(giantCupcake);

        for (int i = 0; i < 8; i++)
        {
            float angle = ((float)rand() / RAND_MAX) * 6.28318f;
            float distance = ((float)rand() / RAND_MAX) * 3.5f;

            float x = pos.x + cos(angle) * distance;
            float z = pos.y + sin(angle) * distance;
            float clusterY = _terrain->GetHeight(x, z);

            auto cupcake =EntityFactory::Create(cupcakeModel, cupcakeMaterial, glm::vec3(x, clusterY + 0.3f, z), glm::vec3(0.8f), glm::vec3(0.0f, rand() % 360, 0.0f));

            cupcake->SetExplodingObject(true);
            cupcake->SetExplosionOffset(((float)rand() / RAND_MAX) * 20.0f);

            AddEntity(cupcake);
        }
    }


    for (int i = 0; i < 20; i++)
    {
        float x = ((rand() % 250) - 125) * 0.1f;
        float z = ((rand() % 250) - 125) * 0.1f;
        float y = _terrain->GetHeight(x, z);

        auto candy = EntityFactory::Create(candyModel, candyMaterial, glm::vec3(x, y + 0.2f, z), glm::vec3(0.35f), glm::vec3(0.0f, rand() % 360, 0.0f));

        AddEntity(candy);
    }

    for (int i = 0; i < 10; i++)
    {
        float x = ((rand() % 200) - 100) * 0.1f;
        float z = ((rand() % 200) - 100) * 0.1f;
        float y = _terrain->GetHeight(x, z);

        auto lolly = EntityFactory::Create(lollyModel, lollyMaterial, glm::vec3(x, y + 0.25f, z), glm::vec3(0.2f), glm::vec3(0.0f, rand() % 360, 0.0f));

        AddEntity(lolly);
    }
}

void Scene::LoadResources()
{

// shaders
    ResourceManager::LoadShader("Gem", "..\\Assets\\Shaders\\crystal_apple.vert", "..\\Assets\\Shaders\\crystal_apple.frag");
    ResourceManager::LoadShader("Cupcake", "..\\Assets\\Shaders\\cupcake.vert", "..\\Assets\\Shaders\\cupcake.frag", "..\\Assets\\Shaders\\cupcake.geom");
    ResourceManager::LoadShader("Kitty", "..\\Assets\\Shaders\\kitty.vert", "..\\Assets\\Shaders\\kitty.frag");
    ResourceManager::LoadShader("Terrain", "..\\Assets\\Shaders\\terrain.vert", "..\\Assets\\Shaders\\terrain.frag");
    ResourceManager::LoadShader("Pastel", "..\\Assets\\Shaders\\pastel_watercolour.vert", "..\\Assets\\Shaders\\pastel_watercolour.frag");
    ResourceManager::LoadShader("Candy", "..\\Assets\\Shaders\\candy.vert", "..\\Assets\\Shaders\\candy.frag");


 // textures
    ResourceManager::LoadTexture("GemTexture", "..\\Assets\\Textures\\GemTexture.png");
    ResourceManager::LoadTexture("CupcakeTexture","..\\Assets\\Textures\\CupcakeTexture.png");
    ResourceManager::LoadTexture("KittyTexture", "..\\Assets\\Textures\\KittyTexture.png");
    ResourceManager::LoadTexture("TerrainTexture", "..\\Assets\\Textures\\TerrainFlowerTexture.jpg");
    ResourceManager::LoadTexture("TreeTexture", "..\\Assets\\Textures\\GrassTexture.jpg");
    ResourceManager::LoadTexture("RockTexture", "..\\Assets\\Textures\\RockTexture.jpg");
    ResourceManager::LoadTexture("FlowerTexture", "..\\Assets\\Textures\\FlowerTexture.jpg");
    ResourceManager::LoadTexture("GrassTexture", "..\\Assets\\Textures\\GrassTexture.jpg");
    ResourceManager::LoadTexture("LollypopTexture", "..\\Assets\\Textures\\LollypopTexture.png");
    ResourceManager::LoadTexture("CandyTexture", "..\\Assets\\Textures\\GemTexture.png");
    ResourceManager::LoadTexture("SprinklesTexture", "..\\Assets\\Textures\\SprinkleTexture.png");


    // models
    ResourceManager::LoadModel("Gem", "..\\Assets\\Objects\\gem.obj");
    ResourceManager::LoadModel("Cupcake", "..\\Assets\\Objects\\cupcake.obj");
    ResourceManager::LoadModel("Kitty", "..\\Assets\\Objects\\kitty.obj");

    ResourceManager::LoadModel("Tree", "..\\Assets\\Objects\\tree.obj");
    ResourceManager::LoadModel("Rock", "..\\Assets\\Objects\\rock.obj");
    ResourceManager::LoadModel("Flower", "..\\Assets\\Objects\\flower.obj");
    ResourceManager::LoadModel("Grass", "..\\Assets\\Objects\\grass.obj");

    ResourceManager::LoadModel("Lollypop", "..\\Assets\\Objects\\lollypop.obj");
    ResourceManager::LoadModel("Candy", "..\\Assets\\Objects\\candy.obj");
    ResourceManager::LoadModel("Sprinkles", "..\\Assets\\Objects\\sprinkles.obj");


    // mAterials
    auto gemMaterial = std::make_shared<Material>(ResourceManager::GetShader("Gem"), ResourceManager::GetTexture("GemTexture"));
    ResourceManager::AddMaterial("gemMaterial", gemMaterial);

    auto cupcakeMaterial = std::make_shared<Material>(ResourceManager::GetShader("Cupcake"), ResourceManager::GetTexture("CupcakeTexture"));
    ResourceManager::AddMaterial("cupcakeMaterial", cupcakeMaterial);

    auto kittyMaterial = std::make_shared<Material>(ResourceManager::GetShader("Kitty"), ResourceManager::GetTexture("KittyTexture"));
    ResourceManager::AddMaterial("kittyMaterial", kittyMaterial);

    auto pastelMaterial = std::make_shared<Material>(ResourceManager::GetShader("Pastel"), ResourceManager::GetTexture("GrassTexture"));
    ResourceManager::AddMaterial("pastelMaterial", pastelMaterial);

    auto candyMaterial = std::make_shared<Material>(ResourceManager::GetShader("Candy"), ResourceManager::GetTexture("CandyTexture"));
    ResourceManager::AddMaterial("candyMaterial", candyMaterial);

    auto sprinkleMaterial = std::make_shared<Material>(ResourceManager::GetShader("Candy"), ResourceManager::GetTexture("SprinklesTexture"));
    ResourceManager::AddMaterial("sprinkleMaterial", sprinkleMaterial);
}

void Scene::Update(float deltaTime)
{
    float time = SDL_GetTicks() / 1000.0f;

    _gem->GetTransform().SetRot(glm::vec3(0.0f, time * 50.0f, 0.0f));
    _gem->GetTransform().SetPos(glm::vec3(0.0f, 4.5f + sin(time * 2.0f) * 0.15f, 0.0f));

    if (_camera)
    {
        _camera->Update(deltaTime);
    }
}

void Scene::Render()
{
    if (!_camera)
    {
        return;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (_skybox)
    {
        _skybox->Draw(*_camera);
    }

    for (const auto& entity : _entitties)
    {
        float distance = glm::length(entity->GetTransform().GetPos() - _camera->GetPosition());

        if (distance > 25.0f)
        {
            continue;
        }

        if (entity != _gem)
        {
            Entity::LODLevel lod = entity->GetLOD(distance);

            float explosion = 0.0f;

            if (entity->IsExplodingObject())
            {
                explosion = (sin(SDL_GetTicks() / 1000.0f +entity->GetExplosionOffset()) + 1.0f) * 0.175f;
            }

            entity->Draw(*_camera, explosion);
        }
    }

    _terrainMaterial->Bind();

    _terrainShader->SetUniformMat4("u_Model", glm::mat4(1.0f));
    _terrainShader->SetUniformMat4("u_View", _camera->GetView());
    _terrainShader->SetUniformMat4("u_Projection", _camera->GetProjection());

    _terrain->Draw();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    _gem->Draw(*_camera, 0.0f);

    glDisable(GL_BLEND);
}

void Scene::AddEntity(std::shared_ptr<Entity> entity)
{
	_entitties.push_back(entity);
}

const std::vector<std::shared_ptr<Entity>>& Scene::GetEntities() const
{
	return _entitties;
}

void Scene::SetCamera(std::shared_ptr<Camera> camera)
{
	_camera = camera;
}

std::shared_ptr<Camera> Scene::GetCamera() const
{
	return _camera;
}

void Scene::SetSkybox(std::shared_ptr<Skybox> skybox)
{
	_skybox = skybox;
}

void Scene::ProcessMouseMotion(int xRel, int yRel)
{
    if (_camera)
    {
        _camera->Rotate((float)xRel, (float)yRel);
    }
}

void Scene::ProcessMouseWheel(float delta)
{
    if (_camera)
    {
        _camera->Zoom(delta);
    }
}
