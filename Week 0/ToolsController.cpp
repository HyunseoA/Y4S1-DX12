#include "ToolsController.h"

ToolsController::ToolsController()
{
	m_module = nullptr;
	m_showForm = nullptr;
	m_getRedData = nullptr;
	m_getGreenData = nullptr;
	m_getBlueData = nullptr;

	m_specStr = nullptr;
	m_sel = nullptr;
	m_lr = nullptr;
	m_cr = nullptr;
}

ToolsController::~ToolsController()
{
}

void ToolsController::LoadToolsLibrary()
{
	m_module = LoadLibraryW(L"ToolsGUI.dll");
	M_ASSERT(m_module != nullptr, "Failed to load tools GUI.");
	
	FARPROC address = GetProcAddress(m_module, "ShowToolsForm");
	m_showForm = reinterpret_cast<ShowToolsForm>(address);

	address = GetProcAddress(m_module, "GetToolsRedData");
	m_getRedData = reinterpret_cast<GetToolsRedData>(address);

	address = GetProcAddress(m_module, "GetToolsGreenData");
	m_getGreenData = reinterpret_cast<GetToolsGreenData>(address);

	address = GetProcAddress(m_module, "GetToolsBlueData");
	m_getBlueData = reinterpret_cast<GetToolsBlueData>(address);

	address = GetProcAddress(m_module, "GetSpecularStrength");
	m_specStr = reinterpret_cast<GetSpecularStrength>(address);

	address = GetProcAddress(m_module, "GetSelection");
	m_sel = reinterpret_cast<GetSelection>(address);

	address = GetProcAddress(m_module, "GetLightReset");
	m_lr = reinterpret_cast<GetLightReset>(address);

	address = GetProcAddress(m_module, "GetCubeReset");
	m_cr = reinterpret_cast<GetCubeReset>(address);
}