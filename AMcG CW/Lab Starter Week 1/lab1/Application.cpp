#include "Application.h"

#include "Window.h"
#include "Scene.h"

Application::Application()
{
	_window = std::make_unique<Window>(1280, 720, "Amie's Coursework Scene");
}

Application::~Application()
{
	Shutdown();
}


void Application::Init()
{
	std::string title = "Amie's Coursework Scene";

	SDL_SetWindowTitle(GetWindow()->GetWindow(), title.c_str());

	_scene = new Scene();
	_scene->Init();
	_lastFrameTime = SDL_GetTicks() / 1000.0f;

	_isRunning = true;
}

void Application::Run()
{
	Init();

	while (_isRunning)
	{
		float currentTime = SDL_GetTicks() / 1000.0f;

		_deltaTime = currentTime - _lastFrameTime;
		_lastFrameTime = currentTime;

		_fps = 1.0f / (_deltaTime > 0.0001f ? _deltaTime: 0.0001f);

		std::string title = "Amie's Coursework Scene | FPS: " + std::to_string(static_cast<int>(_fps));

		SDL_SetWindowTitle(GetWindow()->GetWindow(), title.c_str());

		Input();
		Update();
		Render();
	}

	Shutdown();
}

void Application::Input()
{
	_window->PollEvents();

	_scene->ProcessMouseMotion(_window->GetMouseDeltaX(), _window->GetMouseDeltaY());

	_scene->ProcessMouseWheel(_window->GetMouseWheel());

	if (_window->ShouldClose())
	{
		_isRunning = false;
	}
}

void Application::Update()
{
	_scene->Update(_deltaTime);
}

void Application::Render()
{
	_scene->Render();
	_window->SwapBuffers();
}


void Application::Shutdown()
{
	_isRunning = false;

	delete _scene;
	_scene = nullptr;

	_window.reset();
}

Window* Application::GetWindow() const
{
	return _window.get();
}

bool Application::IsRunning() const
{
	return _isRunning;
}

void Application::Stop()
{
	_isRunning = false;
}


