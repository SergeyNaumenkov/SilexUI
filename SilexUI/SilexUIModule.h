#pragma once

#include <map>
#include <vector>

enum class SilexUIRender
{
	DirectX11
};

class SilexUIModule
{
public:
	static SilexUIModule* Get()
	{
		static SilexUIModule* instance;
		if (!instance)
			instance = new SilexUIModule();

		return instance;
	}

	// Load Default modules
	void LoadDefaultModules();

	// Load Render
	void LoadRender(SilexUIRender type);

	// Unload all modules
	void Unload();

	// Get module
	//template<typename T>
	//T GetModule();
	template<typename T>
	T GetModule(const char* moduleVersion);

protected:
	SilexUIModule();
	~SilexUIModule();

	// Load library
	void* LoadLibrary(const char* path);

	// Get default factories from Core lib
	template<typename T>
	void* ExtractFactoryFromCore(void* lib,const char* exportName);

private:

	std::map<const char*, void*> mInterfaces;
	std::vector<void*> mLoadedLibs;
};

template<typename T>
inline T SilexUIModule::GetModule(const char* moduleVersion)
{
	return (T)mInterfaces[moduleVersion];
}