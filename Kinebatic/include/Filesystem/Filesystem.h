#pragma once

#include <string>
#include <vector>
#include <cstddef>

namespace KBT {
	class FileSystem {
	public:
		virtual ~FileSystem() = default;
		virtual bool Exists(const std::string& relativePath) const = 0;
		virtual std::vector<std::byte> ReadFile(const std::string& relativePath) const = 0;
		virtual void List(std::vector<std::string>& out) const = 0;
	};
}