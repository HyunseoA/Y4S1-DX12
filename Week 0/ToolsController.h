#pragma once

#include "StandardIncludes.h"

class ToolsController : public Singleton<ToolsController>
{
public:
	ToolsController();
	virtual ~ToolsController();

	typedef void(__stdcall* ShowToolsForm)();
	typedef int(__stdcall* GetToolsRedData)();
	typedef int(__stdcall* GetToolsGreenData)();
	typedef int(__stdcall* GetToolsBlueData)();

	typedef int(__stdcall* GetSpecularStrength)();
	typedef int(__stdcall* GetSelection)();
	typedef int(__stdcall* GetLightReset)();
	typedef int(__stdcall* GetCubeReset)();

	void ShowForm() const { return m_showForm(); }
	int GetRedData() const { return m_getRedData(); }
	int GetGreenData() const { return m_getGreenData(); }
	int GetBlueData() const { return m_getBlueData(); }

	int GetSpecStr() const { return m_specStr(); }
	int GetSel() const { return m_sel(); }
	int GetLR() const { return m_lr(); }
	int GetCR() const { return m_cr(); }

	void LoadToolsLibrary();

private:
	HMODULE m_module;
	ShowToolsForm m_showForm;
	GetToolsRedData m_getRedData;
	GetToolsGreenData m_getGreenData;
	GetToolsBlueData m_getBlueData;

	GetSpecularStrength m_specStr;
	GetSelection m_sel;
	GetLightReset m_lr;
	GetCubeReset m_cr;
};

