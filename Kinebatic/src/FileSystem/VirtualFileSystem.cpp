#include <Filesystem/VirtualFileSystem.h>

namespace KBT {
	void VirtualFileSystem::Mount(const std::string& name, std::unique_ptr<FileSystem> fs)
	{
		if (!fs) throw std::invalid_argument("No Filesystem " + name);
		if (!m_mounts.emplace(name, std::move(fs)).second) {
			throw std::invalid_argument("Mount already exists: " + name);
		}
	}
	bool VirtualFileSystem::Exists(const std::string& path) const
	{
		std::string rel;
		const FileSystem* fs = Resolve(path, rel);
		return fs && fs->Exists(rel);
	}
	std::vector<std::byte> VirtualFileSystem::ReadFile(const std::string& path) const
	{
		std::string rel;
		const FileSystem* fs = Resolve(path, rel);
		if (!fs) throw std::runtime_error("No mount for: " + path);
		return fs->ReadFile(rel);
	}
	std::string VirtualFileSystem::ReadText(const std::string& path) const
	{
		auto data = ReadFile(path);
		return std::string(reinterpret_cast<const char*>(data.data()), data.size());
	}
	const FileSystem* VirtualFileSystem::Resolve(const std::string& path, std::string& rel) const
	{
		auto slash = path.find('/');
		if (slash == std::string::npos) return nullptr;
		auto it = m_mounts.find(path.substr(0, slash));
		if (it == m_mounts.end()) return nullptr;
		rel = path.substr(slash + 1);
		return it->second.get();
	}

	void VirtualFileSystem::ForEachFile(const std::function<void(const std::string&)>& fn) const
	{
		for (auto& [name, fs] : m_mounts) {
			std::vector <std::string> files;
			fs->List(files);
			for (auto& f : files) {
				fn(name + "/" + f);
			}
		}
	}
}