#include "GameController.h"
#include "ToolsController.h"
#include "Renderer.h"
#include "Unit.h"
#include "ShaderPhong.h"
#include "ShaderColor.h"
#include "ShaderSkybox.h"

GameController::GameController()
{
	m_windowC = nullptr;
	m_renderer = nullptr;
	m_toolsC = nullptr;
}

GameController::~GameController()
{
}

void GameController::Initialize(HINSTANCE _hInstance, int _showWnd)
{
	m_windowC = &WindowController::GetInstance();
	m_windowC->Create(_hInstance, _showWnd, WindowMode::WINDOWED);
	m_renderer = &Renderer::GetInstance();
	m_renderer->ConfigurePipeline(true, m_windowC->GetHWND(), m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight());
	FontController::GetInstance().Initialize(m_renderer->GetDevice().Get(), m_renderer->GetCommands(),
											 m_renderer->GetRenderTargets(), Renderer::GetFrameCount());
	Camera::SetCurrent(new Camera(m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight()));
	m_toolsC = &ToolsController::GetInstance();
	m_toolsC->LoadToolsLibrary();
	srand(0);
}

float GameController::RndF(float _min, float _max)
{
	static std::random_device rd;
	static std::mt19937 engine(rd());
	static std::uniform_real_distribution<float> distribution(_min, _max);

	return distribution(engine);
}
void GameController::Run()
{
	m_toolsC->ShowForm();

	vector<IRenderable*> units;

	ShaderColor shaderColor = ShaderColor();
	shaderColor.Initialize();
	ShaderPhong shaderPhong = ShaderPhong();
	shaderPhong.Initialize();
	ShaderSkybox shaderSkybox = ShaderSkybox();
	shaderSkybox.Initialize();

	Unit* light = new Unit();
	light->Initialize("..\\Assets\\Models\\Teapot.obj", &shaderColor);
	light->SetPosition(XMFLOAT3(0.0f, 0.5f, -2.5f));
	light->SetScale(XMFLOAT3(0.005f, 0.005f, 0.005f));
	units.push_back(light);

	Unit* unit = new Unit();
	unit->Initialize("..\\Assets\\Models\\Wall.obj", &shaderPhong);
	unit->SetPosition({ 0.0f,0.25f,-1.9f });
	unit->SetRotation({ 0.0f,134.8f,0.0f });
	unit->SetScale({ 0.125f, 0.125f, 0.125f });
	units.push_back(unit);


	MSG msg = {};
	bool running = true;
	while(running)
	{
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) running = false;
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (!running) break;

		m_renderer->GetBGColor()[0] = (float)m_toolsC->GetRedData();
		m_renderer->GetBGColor()[1] = (float)m_toolsC->GetGreenData();
		m_renderer->GetBGColor()[2] = (float)m_toolsC->GetBlueData();
		
		
		shaderColor.ResetCurrentObjectIndex();
		shaderPhong.ResetCurrentObjectIndex();
		shaderSkybox.ResetCurrentObjectIndex();
		m_renderer->Render(units, Camera::Current()->GetViewProjection());
	}

	for (auto u : units)
	{
		delete u;
	}
	units.clear();
	delete Camera::Current();
	Camera::SetCurrent(nullptr);
}