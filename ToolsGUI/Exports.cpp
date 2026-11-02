#include "ToolsForm.h"

using namespace ToolsGUI;

extern "C" __declspec(dllexport)
void __stdcall ShowToolsForm()
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	ToolsForm^ form = gcnew ToolsForm();
	form->Show();
}

extern "C" __declspec(dllexport)
int __stdcall GetToolsRedData()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->trackBarR->Value;
}

extern "C" __declspec(dllexport)
int __stdcall GetToolsGreenData()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->trackBarG->Value;
}

extern "C" __declspec(dllexport)
int __stdcall GetToolsBlueData()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->trackBarB->Value;
}

extern "C" __declspec(dllexport)
int __stdcall GetSpecularStrength()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->trackBarSpecularStrength->Value;
}

extern "C" __declspec(dllexport)
int __stdcall GetSelection()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->selection;
}

extern "C" __declspec(dllexport)
int __stdcall GetLightReset()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->resetLight;
}

extern "C" __declspec(dllexport)
int __stdcall GetCubeReset()
{
	ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
	return form->resetCube;
}