/*

	Copyright 2026 Sergey Naumenkov

	File: SilexUISandbox.cpp
	Description: Test area for SilexUI
	Note: *null*

	Date: 08/02/2026

*/

#include <iostream>

#ifdef _Windows_
#include <Windows.h>
#endif

// Allow uses D3D11 renderer
//#define USE_D3D11_RENDERER
#include "RenderD3D11.h"

// Widgets
#include "include/Panel.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

#ifdef _Windows_

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void* _CreateWindow(int width, int height, HINSTANCE instance)
{
	// Register class for this window
	WNDCLASSEX wc = {};
	wc.cbSize = sizeof(WNDCLASSEXA);
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = instance;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.lpszClassName = L"SilexUISandbox";

	if (!RegisterClassEx(&wc))
		return nullptr;

	// Create window
	auto wnd = CreateWindowEx(0, wc.lpszClassName, L"SilexUI Sandbox",
		WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		width, height, 0, 0, instance, 0);

	if (!wnd)
		return nullptr;

	// Show window
	ShowWindow(wnd, SW_SHOW);

	return wnd;
}

void AllocateNewConsoleWin32()
{
	// 1. Allocate new console
	AllocConsole();

	// 2. Redirect all text in our new console
	FILE* fDummy;
	freopen_s(&fDummy, "CONIN$", "r", stdin);
	freopen_s(&fDummy, "CONOUT$", "w", stderr);
	freopen_s(&fDummy, "CONOUT$", "w", stdout);

	// 3. Change console title
	SetConsoleTitle(L"SilexUI Debug Console");
}

int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
{
	// Console
	AllocateNewConsoleWin32();

	// Create window
	int windowWidth = 1280;
	int windowHeight = 720;
	auto wndPtr = _CreateWindow(windowWidth, windowHeight, hInst);

	if (!wndPtr)
	{
		printf("Failed create window\n");
		return 1;
	}

	RenderD3D11* d3d11Render = new RenderD3D11();

	// Initialize renderer
	if (!d3d11Render->Initialize(wndPtr, (float)windowWidth, (float)windowHeight))
	{
		printf("Failed initialize DirectX 11!\n");
		return 1;
	}

	// Initialize interface for SilexUI 
	SilexUIRenderer::InitializeRenderer(d3d11Render);

	printf("All systems is initialized!\n");

	// Create test panel
	Panel* p = new Panel();
	p->SetPosition(Vector2Pos(200,200));
	p->SetSize(Vector2Size(200, 200));
	p->SetColor(Color(255, 255, 255, 255));

	bool isRunning = true;
	MSG msg = {};
	while (isRunning)
	{
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) 
		{
			if (msg.message == WM_QUIT)
			{
				isRunning = false;
				break;
			}

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		d3d11Render->StartRender();

		// Render Panel from Silex UI
		p->Render();

		d3d11Render->EndRender();
	}

	delete d3d11Render;
	d3d11Render = nullptr;

	return 0;
}

// Own event system for window
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

	switch (msg) {
	case WM_SIZE: {
		break;
	}

	case WM_MOUSEMOVE: {
		break;
	}

	case WM_LBUTTONDOWN: {
		break;
	}

	case WM_LBUTTONUP: {

		break;
	}

	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hwnd, msg, wParam, lParam);
}

#else
int main()
{
	return 0;
}
#endif