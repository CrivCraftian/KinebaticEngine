#include <Filesystem/VirtualFileSystem.h>

namespace KBT {
	// Mounts a new file system
	void VirtualFileSystem::Mount(const std::string& name, std::unique_ptr<FileSystem> fs)
	{
		if (!fs) throw std::invalid_argument("No Filesystem " + name);
		if (!m_mounts.emplace(name, std::move(fs)).second) {
			throw std::invalid_argument("Mount already exists: " + name);
		}
	}

	// Checks path against filesystem to return if it exists
	bool VirtualFileSystem::Exists(const std::string& path) const
	{
		std::string rel;
		const FileSystem* fs = Resolve(path, rel);
		return fs && fs->Exists(rel);
	}

	// Resolves the filesystem and then requests the file to be read
	std::vector<std::byte> VirtualFileSystem::ReadFile(const std::string& path) const
	{
		std::string rel;
		const FileSystem* fs = Resolve(path, rel);
		if (!fs) throw std::runtime_error("No mount for: " + path);
		return fs->ReadFile(rel);
	}

	// Converts file data (Bytes) to a string
	std::string VirtualFileSystem::ReadText(const std::string& path) const
	{
		auto data = ReadFile(path);
		return std::string(reinterpret_cast<const char*>(data.data()), data.size());
	}

	// Checks path against mounts to correctly return the correct filesystem
	const FileSystem* VirtualFileSystem::Resolve(const std::string& path, std::string& rel) const
	{
		// Returns if path is invalid (Not a real path)
		auto slash = path.find('/');
		if (slash == std::string::npos) return nullptr;

		// Returns if mount is not found
		auto it = m_mounts.find(path.substr(0, slash));
		if (it == m_mounts.end()) return nullptr;

		// Parameter output the relative path
		rel = path.substr(slash + 1);

		// Returns correct filesystem
		return it->second.get();
	}

	// Applies input function to each file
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