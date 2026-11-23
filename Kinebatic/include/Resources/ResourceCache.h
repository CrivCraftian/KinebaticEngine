#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include <cstdint>

#include <Core/Logger.h>

template<typename T>
using Handle = uint32_t;

template<typename T>
class ResourceCache {
public:
	Handle<T> Add(const std::string& name, std::unique_ptr<T> res) {
		Handle<T> existing = Find(name);
		if (isValid(existing)) {
			KBT_WARN("ResourceCache: '{" + name + "}' already exists, returning the existing handle");
			return existing;
		}

		Handle<T> handle{ static_cast<uint32_t>(m_data.size()) };
		m_data.push_back(std::move(res));
		m_lookup.emplace(name, handle);
		return handle;
	}

	Handle<T> Find(const std::string& name) const {
		auto it = m_lookup.find(name);

		return it != m_lookup.end() ? it->second : UINT32_MAX;
	}

	const T& Get(Handle<T> handle) const {
		return *m_data[handle];
	}

private:
	inline bool isValid(Handle<T> handle) { return handle.index != UINT32_MAX; };

	std::vector<std::unique_ptr<T>> m_data;
	std::unordered_map<std::string, Handle<T>> m_lookup;
};