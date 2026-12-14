#pragma once
#include <Resources/Resource.h>
#include <Resources/Loaders.h>

#include <SDL3/SDL.h>
#include <glad/glad.h>

namespace KBT {
	class Texture : public Resource {
	public:
		explicit Texture(std::string path) : Resource(std::move(path)) {}
		~Texture() override { if (IsLoaded()) Unload(); };

		void Bind(GLuint uint) const { glActiveTexture(GL_TEXTURE0 + uint); glBindTexture(GL_TEXTURE_2D, m_id); };

		void Load(const VirtualFileSystem& vfs);
		void Unload() { glDeleteTextures(1, &m_id); m_id = 0; };
	private:
		GLuint m_id = 0;
	};
}