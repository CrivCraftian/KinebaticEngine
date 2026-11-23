#pragma once

#include <Resources/ResourceCache.h>

#include <Resources/Mesh.h>
#include <Resources/Shader.h>

namespace KBT {
	class ResourceManager {
	public:
		Handle<Shader> LoadShader(const std::string& name, const std::string& vertPath, const std::string& fragPath);

	private:
		std::string ReadTextFromFile(const std::string& path);

		ResourceCache<Mesh> m_meshes;
		ResourceCache<Shader> m_shaders;
	};
}