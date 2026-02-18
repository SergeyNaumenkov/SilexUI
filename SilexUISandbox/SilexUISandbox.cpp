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

#include "../SilexUICore/IResourceManager.h"

// Widgets
#include "SilexUIModule.h"
#include "Panel.h"
#include "Button.h"
#include "Image.h"
#include "Text.h"
#include "Slider.h"
#include "Divider.h"
#include "ProgressBar.h"
#include "TextEntry.h"

// Input
#include "Input.h"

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

class FpsCounter {
private:
	LARGE_INTEGER m_frequency;
	LARGE_INTEGER m_lastTime;
	int m_frameCount;
	float m_fps;
	float m_timeElapsed;

public:
	FpsCounter() : m_frameCount(0), m_fps(0.0f), m_timeElapsed(0.0f) {
		QueryPerformanceFrequency(&m_frequency);
		QueryPerformanceCounter(&m_lastTime);
	}

	void Update() {
		m_frameCount++;

		LARGE_INTEGER currentTime;
		QueryPerformanceCounter(&currentTime);

		float deltaTime = (float)(currentTime.QuadPart - m_lastTime.QuadPart) / m_frequency.QuadPart;
		m_timeElapsed += deltaTime;

		if (m_timeElapsed >= 1.0f) { // Прошла секунда
			m_fps = m_frameCount / m_timeElapsed;
			m_frameCount = 0;
			m_timeElapsed = 0.0f;

			// Выводим в консоль
			printf("FPS: %.1f\n", m_fps);
		}

		m_lastTime = currentTime;
	}

	float GetFPS() const { return m_fps; }
};

int windowWidth = 1280;
int windowHeight = 720;
void* gWndPtr = nullptr;
int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
{
	// Console
	AllocateNewConsoleWin32();

	// Create window
	gWndPtr = _CreateWindow(windowWidth, windowHeight, hInst);

	if (!gWndPtr)
	{
		printf("Failed create window\n");
		return 1;
	}

	// Load all default systems
	SilexUIModule::Get()->LoadDefaultModules();

	// load render based on d3d11
	SilexUIModule::Get()->LoadRender(SilexUIRender::DirectX11);

	IRender* render = SilexUIModule::Get()->GetModule<IRender*>(IRender_Version);
	if (!render->Initialize(gWndPtr, (float)windowWidth, (float)windowHeight))
		return 1;

	// Initialize interface for SilexUI 
	InitializeRenderer(render);

	printf("All systems is initialized!\n");

	// Get Resource manager
	auto rs = SilexUIModule::Get()->GetModule<IResourceManager*>(IResourceManager_Version);
	rs->SetCurrentRender(render);
	auto font = rs->LoadFontFromFile("ConsolaFont", "consola.ttf", 20.0f);
	auto test = rs->LoadImageFromFile("test", "test.png");
	auto screen = rs->LoadImageFromFile("screen", "screen.png");

	Panel* main = new Panel();
	main->SetSize(Vector2Size(300, 300));

	Button* click = new Button(main);
	//click->SetPosition(Vector2Pos(20, 20));
	click->GetTextContent()->SetFont(font);
	click->GetTextContent()->SetText("Button 0");
	click->SetEnable(true);

	TextEntry* input = new TextEntry(main);
	input->SetPosition(Vector2Pos(10, 250));


	Input::GetInstance()->RegisterWidget(main);

	bool isRunning = true;
	FpsCounter fps = {};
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
		// Update our time
		static float t = 0.0f;
		static DWORD dwTimeStart = 0;
		DWORD dwTimeCur = GetTickCount();
		if (dwTimeStart == 0)
			dwTimeStart = dwTimeCur;
		t = (dwTimeCur - dwTimeStart) / 1000.0f;

		fps.Update();

		POINT pp = {};
		GetCursorPos(&pp);

		/*char fpsBuffer[128];
		sprintf_s(fpsBuffer, 128, "fps: %f\n", fps.GetFPS());
		printf(fpsBuffer);*/

		render->StartRender();
		Input::GetInstance()->ProcessInputEvents();

		/*		// Получаем глобальные координаты мыши
				POINT globalPt;
				GetCursorPos(&globalPt);

				// Получаем координаты окна на экране
				RECT windowRect;
				GetWindowRect((HWND)gWndPtr, &windowRect);

				// Проверяем, внутри ли окна мышь
				if (globalPt.x < windowRect.left ||
					globalPt.x > windowRect.right ||
					globalPt.y < windowRect.top ||
					globalPt.y > windowRect.bottom)
				{
					// Мышь за пределами окна!
					Input::GetInstance()->ForceReleaseAllEvents();
				}*/

		//main->Draw();
		render->AddFilledRect(12, 12, 50, 50, Color(255, 255, 255, 255).ToLong());
		render->EndRender();
	}

	render->~IRender();
	SilexUIModule::Get()->Unload();

	return 0;
}

// Own event system for window
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

	switch (msg) {
	case WM_SIZE: {
		break;
	}

	case WM_MOUSEMOVE: {
		{


			InputEvent e = {  };
			e.mMouseX = LOWORD(lParam);
			e.mMouseY = HIWORD(lParam);
			e.mIsLeftMouseDown = true;
			e.type = InputEventType::MouseMove;



			Input::GetInstance()->AddEvent(e);
			break;
		}
		break;
	}

	case WM_LBUTTONDOWN: {
		{
			InputEvent e = {  };
			e.mMouseX = LOWORD(lParam);
			e.mMouseY = HIWORD(lParam);
			e.mIsLeftMouseDown = true;
			e.type = InputEventType::MouseLeftButtonDown;

			Input::GetInstance()->AddEvent(e);
			break;
		}
	}

	case WM_LBUTTONUP: {
		{
			InputEvent e = {  };
			e.mMouseX = LOWORD(lParam);
			e.mMouseY = HIWORD(lParam);
			e.mIsLeftMouseDown = true;
			e.type = InputEventType::MouseLeftButtonUp;

			Input::GetInstance()->AddEvent(e);
			break;
		}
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