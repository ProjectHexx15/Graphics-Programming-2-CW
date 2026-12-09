#pragma once

#include <memory>

class Window;
class Scene;

// Responsible for intializing the engine, maingame loop, rendering, recieving inpuy and shuting down the application

class Application
{

private:
	std::unique_ptr<Window> _window;
	Scene* _scene =  nullptr;

	bool _isRunning;

	float _deltaTime = 0.0f;
	float _fps = 0.0f;

	float _lastFrameTime = 0.0f;


public:
	Application();
	~Application();


	void Init();
	void Run();
	void Shutdown();

	void Input();
	void Update();
	void Render();

	Window* GetWindow() const;

	bool IsRunning() const;
	void Stop();
};
