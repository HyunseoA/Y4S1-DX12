#pragma once

#include "StandardIncludes.h"
#include "ToolsController.h"
#include "WindowController.h"
#include "Renderer.h"

class GameController : public Singleton<GameController>
{
public:
	GameController();
	virtual ~GameController();
	
	void Initialize(HINSTANCE _hInstance, int _showWnd);
	void Run();

private:
	WindowController* m_windowC;
	Renderer* m_renderer;
	Camera* m_camera;
	ToolsController* m_toolsC;
};

