#pragma once

#include "StandardIncludes.h"

class ToolsController : public Singleton<ToolsController>
{
public:
	ToolsController();
	virtual ~ToolsController();

	typedef void(__stdcall* ShowToolsForm)();
	typedef float(__stdcall* GetToolsYData)();
	typedef float(__stdcall* GetToolsUData)();
	typedef float(__stdcall* GetToolsVData)();
	typedef bool(__stdcall* GetToolsInvData)();

	void ShowForm() const { return m_showForm(); }
	float GetYData() const { return m_getYData(); }
	float GetUData() const { return m_getUData(); }
	float GetVData() const { return m_getVData(); }
	bool GetInvData() const { return m_getInvData(); }

	void LoadToolsLibrary();

private:
	HMODULE m_module;
	ShowToolsForm m_showForm;
	GetToolsYData m_getYData;
	GetToolsUData m_getUData;
	GetToolsVData m_getVData;
	GetToolsInvData m_getInvData;
};

