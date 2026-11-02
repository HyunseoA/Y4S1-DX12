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
	m_camera = new Camera(m_windowC->GetWindowWidth(), m_windowC->GetWindowHeight());
	m_toolsC = &ToolsController::GetInstance();
	m_toolsC->LoadToolsLibrary();
}

void GameController::Run()
{
	m_toolsC->ShowForm();
	m_renderer->GetBGColor()[0] = 0;
	m_renderer->GetBGColor()[1] = 0;
	m_renderer->GetBGColor()[2] = 0;
	
	int sel = m_toolsC->GetSel();
	int lr = m_toolsC->GetLR();
	int cr = m_toolsC->GetCR();
	bool change = true;

	vector<IRenderable*> units;
	ShaderColor shaderColor = ShaderColor();
	shaderColor.Initialize();

	Unit light = Unit();
	light.Initialize(&shaderColor);

	ShaderPhong shaderPhong = ShaderPhong();
	shaderPhong.Initialize();

	Unit unit = Unit();
	unit.Initialize(&shaderPhong);

	ShaderPhong sp = ShaderPhong();
	sp.Initialize();
	Unit unit0 = Unit();
	unit0.Initialize1(&sp);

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

		if (change)
		{
			if (m_toolsC->GetSel() == 0)
			{
				units = {};

				light.SetPosition(XMFLOAT3(0.5f, 0.5f, -2.0f));
				light.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));
				units.push_back(&light);

				unit.SetPosition(XMFLOAT3(0.0f, 0.0f, 0.0f));
				unit.SetScale(XMFLOAT3(1, 1, 1));
				units.push_back(&unit);
				change = false;
			}

			if (m_toolsC->GetSel() == 1)
			{
				units = {};
				unit0.SetPosition(XMFLOAT3(0.0f, 0.0f, 0.0f));
				units.push_back(&unit0);
				change = false;
			}

			if (m_toolsC->GetSel() == 2)
			{
				units = {};

				unit0.SetPosition(XMFLOAT3(0.0f, 0.0f, 2.0f));
				unit0.SetScale(XMFLOAT3(1, 1, 1));
				units.push_back(&unit0);

				unit.SetPosition(XMFLOAT3(0.0f, 0.0f, 1.0f));
				unit.SetScale(XMFLOAT3(1, 1, 1));
				units.push_back(&unit);

				light.SetPosition(XMFLOAT3(0.5f, 0.5f, -2.0f));
				light.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));
				units.push_back(&light);

				change = false;
			}
		}

		if (m_toolsC->GetSel() == 0)
		{
			auto pos = light.GetPosition();
			if (m_windowC->GetKeyStates()[VK_RIGHT]) pos.x += 0.01f;
			if (m_windowC->GetKeyStates()[VK_LEFT])  pos.x -= 0.01f;
			if (m_windowC->GetKeyStates()[VK_UP])    pos.y += 0.01f;
			if (m_windowC->GetKeyStates()[VK_DOWN])  pos.y -= 0.01f;
			if (m_windowC->GetKeyStates()['Z'])   pos.z += 0.01f;
			if (m_windowC->GetKeyStates()['X'])   pos.z -= 0.01f;
			light.SetPosition(XMFLOAT3(pos.x, pos.y, pos.z));

			auto lightPos = XMFLOAT4{ pos.x, pos.y, pos.z, 0.0f };
			auto str = ((float)m_toolsC->GetSpecStr()) - 1;
			auto sColor = XMFLOAT4{ (float)m_toolsC->GetRedData()/100,
			(float)m_toolsC->GetGreenData()/100,
			(float)m_toolsC->GetBlueData()/100, 0.0f};

			if (lr != m_toolsC->GetLR())
			{
				lr = m_toolsC->GetLR();
				change = true;
			}
			
			shaderPhong.SetVariables(lightPos, str, sColor);
		}
		if (m_toolsC->GetSel() == 1)
		{
			auto pos = unit0.GetPosition();
			if (m_windowC->GetKeyStates()[VK_RIGHT]) pos.x += 0.01f;
			if (m_windowC->GetKeyStates()[VK_LEFT])  pos.x -= 0.01f;
			if (m_windowC->GetKeyStates()[VK_UP])    pos.y += 0.01f;
			if (m_windowC->GetKeyStates()[VK_DOWN])  pos.y -= 0.01f;
			if (m_windowC->GetKeyStates()['Z'])   pos.z += 0.01f;
			if (m_windowC->GetKeyStates()['X'])   pos.z -= 0.01f;
			unit0.SetPosition(XMFLOAT3(pos.x, pos.y, pos.z));
			if (pos.x < 0) pos.x = -pos.x;
			if (pos.y < 0) pos.y = -pos.y;
			if (pos.z < 0) pos.z = -pos.z;
			auto lightPos = XMFLOAT4{ 0.5f, 0.5f, -2.0f, 0.0f };
			auto str = 100;
			auto sColor = XMFLOAT4{ pos.x/2 + 0.4f,
			pos.y/2 + 0.4f,
			pos.z/2 + 0.4f, 0.0f };

			sp.SetVariables(lightPos, str, sColor);
			sp.SetColor(sColor);

			if (cr != m_toolsC->GetCR())
			{
				cr = m_toolsC->GetCR();
				change = true;
			}
		}
		if (m_toolsC->GetSel() == 2)
		{
			auto pos = unit0.GetPosition();
			// Detect keys and move around accordingly
			if (m_windowC->GetKeyStates()[VK_RIGHT]) pos.x += 0.01f;
			if (m_windowC->GetKeyStates()[VK_LEFT])  pos.x -= 0.01f;
			if (m_windowC->GetKeyStates()[VK_UP])    pos.y += 0.01f;
			if (m_windowC->GetKeyStates()[VK_DOWN])  pos.y -= 0.01f;
			if (m_windowC->GetKeyStates()['Z'])   pos.z += 0.01f;
			if (m_windowC->GetKeyStates()['X'])   pos.z -= 0.01f;
			unit0.SetPosition(XMFLOAT3(pos.x, pos.y, pos.z));
			

			if (lr != m_toolsC->GetLR() || cr != m_toolsC->GetCR())
			{
				lr = m_toolsC->GetLR();
				cr = m_toolsC->GetCR();
				change = true;
			}
			auto pos0 = light.GetPosition();
			auto posDiffX = pos.x - pos0.x;
			auto posDiffY = pos.y - pos0.y;
			auto posDiffZ = pos.z - pos0.z;
			float v = (float)sqrt(posDiffX * posDiffX + posDiffY * posDiffY + posDiffZ * posDiffZ);
			pos0.x += 0.01 * (posDiffX / v);
			pos0.y += 0.01 * (posDiffY / v);
			pos0.z += 0.01 * (posDiffZ / v);

			
			light.SetPosition(XMFLOAT3(pos0.x, pos0.y, pos0.z));
			if (v < 0.3f) light.SetPosition(XMFLOAT3(0.5f, 0.5f, -2.0f));

			auto lightPos0 = XMFLOAT4{ pos0.x, pos0.y, pos0.z, 0.0f };
			auto str0 = ((float)m_toolsC->GetSpecStr()) - 1;
			auto sColor0 = XMFLOAT4{ (float)m_toolsC->GetRedData() / 100,
			(float)m_toolsC->GetGreenData() / 100,
			(float)m_toolsC->GetBlueData() / 100, 0.0f };
			shaderPhong.SetVariables(lightPos0, str0, sColor0);


			if (pos.x < 0) pos.x = -pos.x;
			if (pos.y < 0) pos.y = -pos.y;
			if (pos.z < 0) pos.z = -pos.z;
			auto lightPos = XMFLOAT4{ 0.5f, 0.5f, -2.0f, 0.0f };
			auto str = 100;
			auto sColor = XMFLOAT4{ pos.x + 0.4f,
			pos.y + 0.4f,
			pos.z + 0.4f, 0.0f };

			sp.SetVariables(lightPos, str, sColor);
			sp.SetColor(sColor);
		}

		if (sel != m_toolsC->GetSel())
		{
			sel = m_toolsC->GetSel();
			change = true;
		}
		m_renderer->Render(units, m_camera->GetViewProjection());
		
	}
}