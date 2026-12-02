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
											 m_renderer->GetRenderTargets(), Renderer::GetSwapChainCount());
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

double GameController::GetTime()
{
	static LARGE_INTEGER freq;
	static BOOL useHightRes = QueryPerformanceFrequency(&freq);

	LARGE_INTEGER currentTime;
	QueryPerformanceCounter(&currentTime);
	return (double)(currentTime.QuadPart) / (double)freq.QuadPart;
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
	unit->Initialize("..\\Assets\\Models\\Teapot.obj", &shaderPhong);
	unit->SetPosition({ 1.0f,0.0f,0.0f });
	unit->SetScale({ 0.025f,0.025f,0.025f });
	units.push_back(unit);
	
	unit = new Unit();
	vector<InstanceData> instances;
	for (int count = 0; count < 2000; count++)
	{
		InstanceData instanceData;
		XMMATRIX worldMatrix = XMMatrixScaling(0.005f, 0.005f, 0.005f) *
			XMMatrixTranslation(RndF(-0.5f, 0.5f), RndF(-0.5f, 0.5f), RndF(-0.5f, 0.5f));
		XMStoreFloat4x4(&instanceData.world, XMMatrixTranspose(worldMatrix));

		XMVECTOR det;
		XMMATRIX invWorld = XMMatrixInverse(&det, worldMatrix);
		XMStoreFloat4x4(&instanceData.invWorld, invWorld);

		instances.push_back(instanceData);
	}

	unit->Initialize("..\\Assets\\Models\\Teapot.obj", &shaderPhong, &instances);
	unit->SetPosition({ 0.0f,0.0f,0.0f });
	unit->SetScale({ 1.0f,1.0f,1.0f });
	units.push_back(unit);


	MSG msg = {};
	bool running = true;

	double lastTime = GetTime();
	int fps = 0;
	wstring fpsS = L"0";

	while(running)
	{
		double currentTime = GetTime();
		fps++;
		if (currentTime - lastTime >= 1)
		{
			fpsS = L"FPS: " + to_wstring(fps);
			fps = 0;
			lastTime = currentTime;
		}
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
		
		FontController::GetInstance().Write(fpsS, L"Arial 20", D2D1_RECT_F(20, 80, 800, 120), D2D1::ColorF::Yellow);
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