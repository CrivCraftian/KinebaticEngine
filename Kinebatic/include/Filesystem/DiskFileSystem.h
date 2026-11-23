#pragma once
#include <Filesystem/Filesystem.h>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace KBT {
	class DiskFileSystem : public FileSystem {
	public:
		explicit DiskFileSystem(std::filesystem::path root) : m_root(std::move(root)) {};

		bool Exists(const std::string& relativePath) const override {
			return std::filesystem::exists(m_root / relativePath);
		}

		std::vector<std::byte> ReadFile(const std::string& p) const override {
			std::ifstream f(m_root / p, std::ios::binary | std::ios::ate);
			if (!f) throw std::runtime_error("Could not open" + (m_root / p).string());
			auto size = static_cast<size_t>(f.tellg());
			std::vector<std::byte> data(size);
			f.seekg(0);
			f.read(reinterpret_cast<char*>(data.data()), size);
			return data;
		}

	private:
		std::filesystem::path m_root;
	};
}