#pragma once

#include "StandardIncludes.h"

class Renderer;
class ToolsController;

class GameController : public Singleton<GameController>
{
public:
	GameController();
	virtual ~GameController();
	
	void Initialize(HINSTANCE _hInstance, int _showWnd);
	void Run();

private:

	float RndF(float _min, float _max);
	double GetTime();

	WindowController* m_windowC;
	Renderer* m_renderer;
	ToolsController* m_toolsC;
};

