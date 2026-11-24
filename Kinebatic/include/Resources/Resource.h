#pragma once
#include <string>

#include <Filesystem/VirtualFileSystem.h>

namespace KBT {
	class Resource {
	public:
		virtual ~Resource() = default;
		virtual bool IsLoaded() const { return m_loaded; };
		const std::string& path() const { return m_path; };

	protected:
		explicit Resource(std::string path) : m_path(std::move(path)) {};
		virtual void Load(const VirtualFileSystem& vfs) = 0;
		virtual void Unload() = 0;

	private:
		friend class ResourceManager;
		std::string m_path;
		bool m_loaded = false;
		bool m_needed = false;
	};
}