#pragma once
#include <Filesystem/Filesystem.h>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace KBT {
	class DiskFileSystem : public FileSystem {
	public:
		// Input actual root
		explicit DiskFileSystem(std::filesystem::path root) : m_root(std::move(root)) {};

		// Checks if file exists from relative path
		bool Exists(const std::string& relativePath) const override {
			return std::filesystem::exists(m_root / relativePath);
		}

		// Opens file and 
		std::vector<std::byte> ReadFile(const std::string& p) const override {
			// Opens file, throws if unable
			std::ifstream f(m_root / p, std::ios::binary | std::ios::ate);
			if (!f) throw std::runtime_error("Could not open" + (m_root / p).string());
			
			// Returns size, initialises vector of bytes
			auto size = static_cast<size_t>(f.tellg());
			std::vector<std::byte> data(size);
			
			// Reads file
			f.seekg(0);
			f.read(reinterpret_cast<char*>(data.data()), size);
			
			return data;
		}

		// Recurses through filesystem, outputs a vector of strings of relative file paths
		void List(std::vector<std::string>& out) const override {
			for (auto& e : std::filesystem::recursive_directory_iterator(m_root)) {
				if (e.is_regular_file()) {
					out.push_back(std::filesystem::relative(e.path(), m_root).generic_string());
				}
			}
		}

	private:
		std::filesystem::path m_root;
	};
}