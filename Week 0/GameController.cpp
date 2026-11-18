#include "GameController.h"
#include "ToolsController.h"
#include "Renderer.h"
#include "Unit.h"
#include "ShaderPhong.h"
#include "ShaderColor.h"

GameController::GameController()
{
	m_windowC = nullptr;
	m_renderer = nullptr;
	m_camera = nullptr;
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
	m_camera = new Camera(m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight());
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

	Unit* light = new Unit();
	light->Initialize("..\\Assets\\Models\\Teapot.obj", &shaderColor);
	light->SetPosition(XMFLOAT3(0.5f, 0.5f, -2.0f));
	light->SetScale(XMFLOAT3(0.01f, 0.01f, 0.01f));
	units.push_back(light);

	ShaderPhong shaderPhong = ShaderPhong();
	shaderPhong.Initialize();
	Unit* unit = new Unit();
	unit->Initialize("..\\Assets\\Models\\Teapot.obj", &shaderPhong);
	unit->SetPosition({ 0.0f, 0.0f, 0.35f });
	unit->SetScale({ 0.04f, 0.04f, 0.04f });
	units.push_back(unit);

	unit = new Unit();
	unit->Initialize("..\\Assets\\Models\\Plane.obj", &shaderPhong);
	unit->SetPosition({ 0.0f, 0.0f, 1.0f });
	unit->SetRotation({ 0.0f, 135.0f, 0.0f });
	unit->SetScale({ 0.3f, 0.3f, 0.3f });
	units.push_back(unit);

	unit = new Unit();
	unit->Initialize("..\\Assets\\Models\\Window.obj", &shaderPhong);
	unit->SetPosition({ 0.0f, 0.5f, -0.1f });
	unit->SetRotation({ 0.0f, 135.0f, 0.0f });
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
		
		Unit* unit = static_cast<Unit*>(units[1]);
		auto pos = unit->GetPosition();
		auto rot = unit->GetRotation();
		auto scl = unit->GetScale();
		// Detect keys and move around accordingly
		if (m_windowC->GetKeyStates()[VK_RIGHT]) pos.x += 0.01f;
		if (m_windowC->GetKeyStates()[VK_LEFT])  pos.x -= 0.01f;
		if (m_windowC->GetKeyStates()[VK_UP])    pos.y += 0.01f;
		if (m_windowC->GetKeyStates()[VK_DOWN])  pos.y -= 0.01f;
		if (m_windowC->GetKeyStates()['Q'])   rot.y += 0.01f;
		if (m_windowC->GetKeyStates()['W'])   rot.y -= 0.01f;
		if (m_windowC->GetKeyStates()['A'])   scl.x -= 0.01f;
		if (m_windowC->GetKeyStates()['S'])   scl.x += 0.01f;

		unit->SetPosition(XMFLOAT3(pos.x, pos.y, pos.z));
		unit->SetRotation(XMFLOAT3(rot.x, rot.y, rot.z));
		unit->SetScale(XMFLOAT3(scl.x, scl.y, scl.z));
		
		
		shaderColor.ResetCurrentObjectIndex();
		shaderPhong.ResetCurrentObjectIndex();
		m_renderer->Render(units, m_camera->GetViewProjection());
	}

	for (auto u : units)
	{
		delete u;
	}
	units.clear();
}