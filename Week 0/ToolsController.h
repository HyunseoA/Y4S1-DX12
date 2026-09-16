#pragma once

#include "StandardIncludes.h"

class ToolsController : public Singleton<ToolsController>
{
public:
	ToolsController();
	virtual ~ToolsController();

	typedef void(__stdcall* ShowToolsForm)();
	typedef bool(__stdcall* GetToolsRedData)();
	typedef bool(__stdcall* GetToolsGreenData)();
	typedef bool(__stdcall* GetToolsBlueData)();

	void ShowForm() const { return m_showForm(); }
	int GetRedData() const { return m_getRedData(); }
	int GetGreenData() const { return m_getGreenData(); }
	int GetBlueData() const { return m_getBlueData(); }

	void LoadToolsLibrary();

private:
	HMODULE m_module;
	ShowToolsForm m_showForm;
	GetToolsRedData m_getRedData;
	GetToolsGreenData m_getGreenData;
	GetToolsBlueData m_getBlueData;
};

