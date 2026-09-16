#include "GameController.h"
#include "ToolsController.h"

int WINAPI main(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPSTR lpCmdLine, int nShowCmd)
{
	ToolsController* tc = &ToolsController::GetInstance();
	tc->LoadToolsLibrary();
	
}
