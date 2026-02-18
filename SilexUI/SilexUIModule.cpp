#include <Windows.h>

#include "include/Core/IResourceManager.h"
#include "SilexUIModule.h"

SilexUIModule::SilexUIModule()
{

}

SilexUIModule::~SilexUIModule()
{

}

// Load Default modules
void SilexUIModule::LoadDefaultModules()
{
	// Load core module
	auto lib = LoadLibrary("SilexUICore.dll");
	if (!lib)
		return;

	// Get Resource manager
	mInterfaces[IResourceManager_Version] = ExtractFactoryFromCore<IResourceManager*>(lib, "CreateResourceManager");
	mLoadedLibs.push_back(lib);
}

// Load Render
void SilexUIModule::LoadRender(SilexUIRender type)
{
	if (type == SilexUIRender::DirectX11)
	{
		// Load core module
		auto lib = LoadLibrary("SilexUID3D11.dll");
		if (!lib)
			return;

		mInterfaces[IRender_Version] = ExtractFactoryFromCore<IRender*>(lib, "CreateDirectX11Render");
	}
}

// Unload all modules
void SilexUIModule::Unload()
{
	for (auto& _in : mInterfaces)
	{
		auto i = _in.second;
		delete i;
		i = nullptr;
	}

	mInterfaces.clear();
	for (auto& lib : mLoadedLibs)
	{
		FreeLibrary((HMODULE)lib);
	}
	mLoadedLibs.clear();
}

// Load library
void* SilexUIModule::LoadLibrary(const char* path)
{
	auto lib = LoadLibraryA(path);
	if (!lib)
	{
		printf("Failed load: %s\n", path);
		return nullptr;
	}

	return lib;
}

// Get default factories from Core lib
template<typename T>
void* SilexUIModule::ExtractFactoryFromCore(void* lib, const char* exportName)
{
	// Get Resource Manager
	auto Render = (T(*)())GetProcAddress((HMODULE)lib, exportName);
	if (!Render)
		return nullptr;

	return Render();
}
