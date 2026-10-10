#include "GameController.h"
#include "Unit.h"
using namespace std;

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
	m_camera = new Camera(m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight());
	m_toolsC = &ToolsController::GetInstance();
	m_toolsC->LoadToolsLibrary();
}

void GameController::Run()
{
	m_toolsC->ShowForm();

	Shader shader = Shader();
	shader.Initialize(L"shader.hlsl", m_renderer->GetDevice().Get());
	Unit unit = Unit();
	unit.Initialize(m_renderer->GetDevice().Get(), &shader);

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

		unit.refresh(m_renderer->GetDevice().Get());
		unit.setY(m_toolsC->GetYData() / 100);
		unit.setU(m_toolsC->GetUData() / 100);
		unit.setV(m_toolsC->GetVData() / 100);
		unit.setInv(m_toolsC->GetInvData());


		auto pos = unit.GetPosition();
		auto rot = unit.GetRotation();
		auto scl = unit.GetScale();
		// Detect keys and move around accordingly
		if (m_windowC->GetKeyStates()[VK_RIGHT]) pos.x += 0.01f;
		if (m_windowC->GetKeyStates()[VK_LEFT])  pos.x -= 0.01f;
		if (m_windowC->GetKeyStates()[VK_UP])    pos.y += 0.01f;
		if (m_windowC->GetKeyStates()[VK_DOWN])  pos.y -= 0.01f;
		if (m_windowC->GetKeyStates()['Q'])   rot.y += 0.01f;
		if (m_windowC->GetKeyStates()['W'])   rot.y -= 0.01f;
		if (m_windowC->GetKeyStates()['A'])   scl.x -= 0.01f;
		if (m_windowC->GetKeyStates()['S'])   scl.x += 0.01f;

		unit.SetPosition(XMFLOAT3(pos.x, pos.y, pos.z));
		unit.SetRotation(XMFLOAT3(rot.x, rot.y, rot.z));
		unit.SetScale(XMFLOAT3(scl.x, scl.y, scl.z));
		m_renderer->Render(&unit, m_camera->GetViewProjection());
		
	}
}