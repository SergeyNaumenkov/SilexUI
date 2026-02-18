#pragma once


class LoadingScreen
{
public:
	LoadingScreen();
	~LoadingScreen();

	void Initialize();

	bool IsLoaded();

	void Render(float time);

private:
	bool mIsLoaded;
};