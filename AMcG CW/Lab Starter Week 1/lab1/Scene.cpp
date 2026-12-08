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
#include <SDL/SDL.h>

// contains alll renderable objects and resources for the sceen

Scene::Scene()
{

}

Scene::~Scene()
{

}

void Scene::Init()
{
    _camera = std::make_shared<Camera>(10.0f, 1280.0f / 720.0f);
    auto pos = _camera->GetPosition();

    std::vector<std::string> faces =
    {
        "..\\Assets\\Textures\\right.png",
        "..\\Assets\\Textures\\left.png",
        "..\\Assets\\Textures\\top.png",
        "..\\Assets\\Textures\\bottom.png",
        "..\\Assets\\Textures\\front.png",
        "..\\Assets\\Textures\\back.png"
    };

    auto environment = std::make_shared<EnvironmentMap>(faces);

    _skybox = std::make_shared<Skybox>(environment);

    ResourceManager::LoadShader("Gem", "..\\Assets\\Shaders\\crystal_apple.vert", "..\\Assets\\Shaders\\crystal_apple.frag");
    ResourceManager::LoadShader("Cupcake", "..\\Assets\\Shaders\\cupcake.vert", "..\\Assets\\Shaders\\cupcake.frag", "..\\Assets\\Shaders\\cupcake.geom");
    ResourceManager::LoadShader("Kitty", "..\\Assets\\Shaders\\kitty.vert", "..\\Assets\\Shaders\\kitty.frag");
	ResourceManager::LoadShader("Terrain", "..\\Assets\\Shaders\\terrain.vert", "..\\Assets\\Shaders\\terrain.frag");
    ResourceManager::LoadShader("Pastel", "..\\Assets\\Shaders\\pastel_watercolour.vert", "..\\Assets\\Shaders\\pastel_watercolour.frag");
    ResourceManager::LoadShader(
        "Candy",
        "..\\Assets\\Shaders\\candy.vert",
        "..\\Assets\\Shaders\\candy.frag");

    ResourceManager::LoadTexture("GemTexture", "..\\Assets\\Textures\\GemTexture.png");
    ResourceManager::LoadTexture("CupcakeTexture", "..\\Assets\\Textures\\CupcakeTexture.png");
    ResourceManager::LoadTexture("KittyTexture", "..\\Assets\\Textures\\KittyTexture.png");
	ResourceManager::LoadTexture("TerrainTexture", "..\\Assets\\Textures\\TerrainFlowerTexture.jpg");
    ResourceManager::LoadTexture("TreeTexture", "..\\Assets\\Textures\\GrassTexture.jpg");
    ResourceManager::LoadTexture("RockTexture", "..\\Assets\\Textures\\RockTexture.jpg");
    ResourceManager::LoadTexture("FlowerTexture", "..\\Assets\\Textures\\FlowerTexture.jpg");
    ResourceManager::LoadTexture("GrassTexture", "..\\Assets\\Textures\\GrassTexture.jpg");
    ResourceManager::LoadTexture("LollypopTexture", "..\\Assets\\Textures\\LollypopTexture.png");
    ResourceManager::LoadTexture("CandyTexture", "..\\Assets\\Textures\\GemTexture.png");
    ResourceManager::LoadTexture("SprinklesTexture", "..\\Assets\\Textures\\SprinkleTexture.png");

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

    auto gemShader =  ResourceManager::GetShader("Gem");
    auto gemTexture = ResourceManager::GetTexture("GemTexture");
    auto gemModel = ResourceManager::GetModel("Gem");
    auto gemMaterial = std::make_shared<Material>(gemShader, gemTexture);
    ResourceManager::AddMaterial("gemMaterial", gemMaterial);

    gemMaterial->SetEnvironmentMap(environment->GetCubemap());

    _gem = std::make_shared<Entity>(gemModel, gemMaterial);
    _gem->GetTransform().SetPos(
        glm::vec3(0.0f, 5.0f, 1.0f));
    _gem->GetTransform().SetScale(
        glm::vec3(1.75f));
  
    AddEntity(_gem);

    _terrainShader =
        ResourceManager::GetShader("Terrain");

    _terrainMaterial =
        std::make_shared<Material>(
            _terrainShader,
            ResourceManager::GetTexture("TerrainTexture"));

    _terrain = std::make_shared<Terrain>(0, 0, 50.0f);
    _terrain->GenerateTerrain();

    cupcakeShader = ResourceManager::GetShader("Cupcake");
    auto cupcakeTexture = ResourceManager::GetTexture("CupcakeTexture");
    auto cupcakeModel = ResourceManager::GetModel("Cupcake");
    cupcakeMaterial = std::make_shared<Material>(cupcakeShader, cupcakeTexture);
    ResourceManager::AddMaterial("cupcakeMaterial", cupcakeMaterial);

    for (int i = 0; i < 8; i++)
    {
        auto cupcake =
            std::make_shared<Entity>(
                cupcakeModel,
                cupcakeMaterial);

        float x =
            ((rand() % 120) - 60) * 0.1f;

        float z =
            -6.0f -
            (rand() % 60) * 0.1f;

        float y =
            _terrain->GetHeight(x, z);

        cupcake->GetTransform().SetPos(
            glm::vec3(
                x,
                y + 0.3f,
                z));

        cupcake->GetTransform().SetScale(
            glm::vec3(
                1.0f +
                ((float)rand() / RAND_MAX)
                * 0.5f));

        cupcake->GetTransform().SetRot(
            glm::vec3(
                0.0f,
                rand() % 360,
                0.0f));

        AddEntity(cupcake);
    }

    kittyShader = ResourceManager::GetShader("Kitty");
    auto kittyTexture = ResourceManager::GetTexture("KittyTexture");
    auto kittyModel = ResourceManager::GetModel("Kitty");
    kittyMaterial = std::make_shared<Material>(kittyShader, kittyTexture);
    ResourceManager::AddMaterial("kittyMaterial", kittyMaterial);

    _kitty = std::make_shared<Entity>(kittyModel, kittyMaterial);
    _kitty->GetTransform().SetPos(
        glm::vec3(0.0f, 0.0f, -3.0f));
    _kitty->GetTransform().SetScale(
        glm::vec3(1.5f));
    _kitty->GetTransform().SetRot(glm::vec3(0.0f, 0.0f, 0.0f));

    AddEntity(_kitty);

    auto pastelShader =
        ResourceManager::GetShader("Pastel");

    auto terrainStyleShader =
        ResourceManager::GetShader("Pastel");
    auto treeMaterial = std::make_shared<Material>(terrainStyleShader, ResourceManager::GetTexture("TreeTexture"));
    auto rockMaterial = std::make_shared<Material>(terrainStyleShader, ResourceManager::GetTexture("RockTexture"));
    auto flowerMaterial = std::make_shared<Material>(terrainStyleShader, ResourceManager::GetTexture("FlowerTexture"));
    auto grassMaterial = std::make_shared<Material>(terrainStyleShader, ResourceManager::GetTexture("GrassTexture"));

    auto candyShader =
        ResourceManager::GetShader("Candy");
    auto candyMaterial =
        std::make_shared<Material>(
            candyShader,
            ResourceManager::GetTexture("CandyTexture"));

    auto sprinkleMaterial =
        std::make_shared<Material>(
            ResourceManager::GetShader("Candy"),
            ResourceManager::GetTexture("SprinklesTexture"));

    auto sprinkleModel =
        ResourceManager::GetModel("Sprinkles");

    for (int i = 0; i < 20; i++)
    {
        auto sprinkle =
            std::make_shared<Entity>(
                sprinkleModel,
                sprinkleMaterial);

        float x =
            ((rand() % 160) - 80) * 0.1f;

        float z =
            ((rand() % 160) - 80) * 0.1f;

        float y =
            _terrain->GetHeight(x, z);

        sprinkle->GetTransform().SetPos(
            glm::vec3(
                x,
                y + 0.25f,
                z));

        sprinkle->GetTransform().SetScale(
            glm::vec3(0.15f));

        AddEntity(sprinkle);
    }

    auto lollyMaterial =
        std::make_shared<Material>(
            candyShader,
            ResourceManager::GetTexture("LollypopTexture"));

    auto lollyModel =
        ResourceManager::GetModel("Lollypop");

    auto lollyLeft =
        std::make_shared<Entity>(
            lollyModel,
            lollyMaterial);

    float leftY =
        _terrain->GetHeight(-4.0f, -6.0f);

    lollyLeft->GetTransform().SetPos(
        glm::vec3(
            -4.0f,
            leftY + 0.35f,
            -6.0f));

    lollyLeft->GetTransform().SetScale(
        glm::vec3(0.35f));

    AddEntity(lollyLeft);

    auto lollyRight =
        std::make_shared<Entity>(
            lollyModel,
            lollyMaterial);

    float rightY =
        _terrain->GetHeight(4.0f, -6.0f);

    lollyRight->GetTransform().SetPos(
        glm::vec3(
            4.0f,
            rightY + 0.35f,
            -6.0f));

    lollyRight->GetTransform().SetScale(
        glm::vec3(0.35f));

    AddEntity(lollyRight);

    auto CreateRandomObject =
        [this](std::shared_ptr<Model> model,
            std::shared_ptr<Material> material,
            int count,
            float minScale,
            float maxScale)
        {
            for (int i = 0; i < count; i++)
            {
                auto entity =
                    std::make_shared<Entity>(
                        model,
                        material);

                float x;
                float z;

                do
                {
                    x = ((rand() % 200) - 100) * 0.15f;

                    z = ((rand() % 200) - 100) * 0.15f;

                } while (
                    glm::length(
                        glm::vec2(x, z)
                    ) < 10.0f);

                float scale =
                    minScale +
                    ((float)rand() / RAND_MAX)
                    * (maxScale - minScale);

                float y = 0.0f;

                if (_terrain)
                {
                    y = _terrain->GetHeight(x, z);
                    y += scale * 0.15f;
                }

                entity->GetTransform().SetPos(
                    glm::vec3(x, y, z));

                entity->GetTransform().SetScale(
                    glm::vec3(scale));

                entity->GetTransform().SetRot(
                    glm::vec3(
                        0.0f,
                        rand() % 360,
                        0.0f));

                AddEntity(entity);
            }
        };

    auto CreateCluster =
        [this](
            std::shared_ptr<Model> model,
            std::shared_ptr<Material> material,
            glm::vec2 centre,
            int count,
            float radius,
            float scale)
        {
            for (int i = 0; i < count; i++)
            {
                auto entity =
                    std::make_shared<Entity>(
                        model,
                        material);

                float angle =
                    ((float)rand() / RAND_MAX)
                    * 6.28318f;

                float distance =
                    ((float)rand() / RAND_MAX)
                    * radius;

                float x =
                    centre.x +
                    cos(angle) * distance;

                float z =
                    centre.y +
                    sin(angle) * distance;

                float y =
                    _terrain->GetHeight(x, z);

                entity->GetTransform().SetPos(
                    glm::vec3(
                        x,
                        y + scale * 0.15f,
                        z));

                entity->GetTransform().SetScale(
                    glm::vec3(scale));

                entity->GetTransform().SetRot(
                    glm::vec3(
                        0.0f,
                        rand() % 360,
                        0.0f));

                AddEntity(entity);
            }
        };

    CreateRandomObject(
        ResourceManager::GetModel("Tree"),
        treeMaterial,
        10,
        3.0f,
        5.0f);

    CreateRandomObject(
        ResourceManager::GetModel("Rock"),
        rockMaterial,
        12,
        0.5f,
        1.0f);

    CreateRandomObject(
        ResourceManager::GetModel("Flower"),
        flowerMaterial,
        40,
        0.25f,
        0.6f);

    CreateRandomObject(
        ResourceManager::GetModel("Grass"),
        grassMaterial,
        80,
        0.15f,
        0.4f);

    CreateCluster(
        ResourceManager::GetModel("Candy"),
        candyMaterial,
        glm::vec2(-6.0f, -6.0f),
        10,
        2.5f,
        0.35f);

    CreateCluster(
        sprinkleModel,
        sprinkleMaterial,
        glm::vec2(-8.0f, -10.0f),
        15,
        2.0f,
        0.15f);

    CreateCluster(
        sprinkleModel,
        sprinkleMaterial,
        glm::vec2(7.0f, -9.0f),
        18,
        2.5f,
        0.15f);

    CreateCluster(
        cupcakeModel,
        cupcakeMaterial,
        glm::vec2(0.0f, -8.0f),
        6,
        3.0f,
        1.0f);

    CreateCluster(
        ResourceManager::GetModel("Candy"),
        candyMaterial,
        glm::vec2(-6.0f, -6.0f),
        6,
        1.5f,
        0.25f);

    CreateCluster(
        ResourceManager::GetModel("Candy"),
        candyMaterial,
        glm::vec2(6.0f, -6.0f),
        6,
        1.5f,
        0.25f);

    CreateCluster(
        ResourceManager::GetModel("Candy"),
        candyMaterial,
        glm::vec2(0.0f, -8.0f),
        8,
        2.0f,
        0.25f);

    CreateCluster(
        lollyModel,
        lollyMaterial,
        glm::vec2(-10.0f, -6.0f),
        4,
        1.5f,
        0.2f);

    CreateCluster(
        lollyModel,
        lollyMaterial,
        glm::vec2(10.0f, -6.0f),
        4,
        1.5f,
        0.2f);

    auto giantCupcake =
        std::make_shared<Entity>(
            cupcakeModel,
            cupcakeMaterial);

    float giantY =
        _terrain->GetHeight(
            0.0f,
            -12.0f);

    giantCupcake->GetTransform().SetPos(
        glm::vec3(
            14.0f,
            giantY + 0.6f,
            12.0f));

    giantCupcake->GetTransform().SetScale(
        glm::vec3(2.5f));

    giantCupcake->GetTransform().SetRot(
        glm::vec3(
            0.0f,
            45.0f,
            0.0f));

    AddEntity(giantCupcake);

    CreateCluster(
        cupcakeModel,
        cupcakeMaterial,
        glm::vec2(14.0f, 12.0f),
        8,
        4.0f,
        0.8f);

    CreateCluster(
        cupcakeModel,
        cupcakeMaterial,
        glm::vec2(0.0f, -8.0f),
        6,
        3.0f,
        1.0f);

    CreateCluster(
        ResourceManager::GetModel("Candy"),
        candyMaterial,
        glm::vec2(14.0f, 12.0f),
        12,
        4.5f,
        0.25f);

    CreateCluster(
        sprinkleModel,
        sprinkleMaterial,
        glm::vec2(14.0f, 12.0f),
        20,
        5.0f,
        0.12f);

    CreateCluster(
        lollyModel,
        lollyMaterial,
        glm::vec2(18.0f, 12.0f),
        5,
        2.0f,
        0.2f);

    CreateCluster(
        lollyModel,
        lollyMaterial,
        glm::vec2(10.0f, 12.0f),
        5,
        2.0f,
        0.2f);


for(int i = 0; i < 12; i++)
{
    auto candy =
        std::make_shared<Entity>(
            ResourceManager::GetModel("Candy"),
            candyMaterial);

    float x =
        -3.0f + (rand() % 60) * 0.1f;

    float z =
        -11.0f + (rand() % 40) * 0.1f;

    float y =
        _terrain->GetHeight(x, z);

    candy->GetTransform().SetPos(
        glm::vec3(
            x,
            y + 0.2f,
            z));

    candy->GetTransform().SetScale(
        glm::vec3(0.8f));

    AddEntity(candy);
}
}

void Scene::Update(float deltaTime)
{
    float time =
        SDL_GetTicks() / 1000.0f;

    _explosionAmount =
        (sin(time * 1.5f) + 1.0f)
        * 0.175f;

	_gem->GetTransform().SetRot(glm::vec3(0.0f, time * 50.0f, 0.0f));
    _gem->GetTransform().SetPos(
        glm::vec3(
            0.0f,
            4.5f + sin(time * 2.0f) * 0.15f,
            0.0f));

	if (_camera)
	{
		_camera->Update(deltaTime);
	}
}

void Scene::Render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (_skybox)
    {
        _skybox->Draw(*_camera);
    }

    for (const auto& entity : _entitties)
    {
        float distance =
            glm::length(
                entity->GetTransform().GetPos()
                - _camera->GetPosition());

        if (distance > 25.0f)
        {
            continue;
        }

        if (entity != _gem)
        {
            entity->Draw(
                *_camera,
                _explosionAmount);
        }
    }

    _terrainMaterial->Bind();

    _terrainShader->SetUniformMat4(
        "u_Model",
        glm::mat4(1.0f));

    _terrainShader->SetUniformMat4(
        "u_View",
        _camera->GetView());

    _terrainShader->SetUniformMat4(
        "u_Projection",
        _camera->GetProjection());

    _terrain->Draw();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    _gem->Draw(*_camera, _explosionAmount);

    glDisable(GL_BLEND);

    if (!_camera)
    {
        return;
    }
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

void Scene::ToggleExplosion()
{
    _explode = !_explode;
}