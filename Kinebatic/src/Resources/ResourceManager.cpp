#include <Resources/ResourceManager.h>

namespace KBT {
	Handle<Shader> ResourceManager::LoadShader(const std::string& name, const std::string& vertPath, const std::string& fragPath)
	{
		return Handle<Shader>();
	}
	std::string ResourceManager::ReadTextFromFile(const std::string& path)
	{
		return std::string();
	}
}