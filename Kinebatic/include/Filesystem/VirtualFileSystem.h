#pragma once
#include <Filesystem/Filesystem.h>
#include <memory>
#include <unordered_map>
#include <stdexcept>
#include <functional>

namespace KBT {
	class VirtualFileSystem {
	public:
		void Mount(const std::string& name, std::unique_ptr<FileSystem> fs);
		bool Exists(const std::string& path) const;
		std::vector<std::byte> ReadFile(const std::string& path) const;
		std::string ReadText(const std::string& path) const;
		void ForEachFile(const std::function<void(const std::string&)>& fn) const;

	private:
		const FileSystem* Resolve(const std::string& path, std::string& rel) const;

		std::unordered_map<std::string, std::unique_ptr<FileSystem>> m_mounts;
	};
}