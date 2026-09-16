#include "StandardIncludes.h"
#include "WindowController.h"
#include "Renderer.h"

#include <iostream>

int WINAPI main(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
				LPSTR lpCmdLine, int nShowCmd)
{
	WindowController* wc = &WindowController::GetInstance();
	wc->Create(hInstance, nShowCmd, WindowMode::WINDOWED);
	Renderer* r = &Renderer::GetInstance();
	r->ConfigurePipeline(false, wc->GetHWND(), wc->GetWindowWidth(), wc->GetWindowHeight());
	const char* byte_addr = reinterpret_cast<const char*>(r->GetDevice().Get());
	MSG msg = {};
	while (GetMessage(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	r->Destroy();
}
