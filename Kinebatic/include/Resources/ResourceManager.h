#pragma once

#include <Macros.h>
#include <Core/Logger.h>

#include <Resources/Mesh.h>
#include <Resources/Shader.h>

#include <unordered_map>
#include <typeindex>
#include <memory>

#include <Filesystem/VirtualFileSystem.h>

namespace KBT {
	class ResourceManager {
	public:
		explicit ResourceManager(VirtualFileSystem& vfs) : m_vfs(vfs) {};

		DISABLE_COPY_AND_MOVE(ResourceManager);

		template<typename T>
		T& Add(const std::string path) {
			auto& slot = m_resources[path];
			if (!slot) slot = std::make_unique<T>(path);
			return Cast<T>(*slot, path);
		}

		template<typename T>
		T& Request(const std::string& path) {
			if (!m_resources.contains(path)) {
				KBT_ERROR("Request for unkown resource: " + path);
			}

			T& r = Add<T>(path);
			r.m_needed = true;
			if (!r.m_loaded) m_pending.push_back(&r);
			return r;
		};

		void BeginScene() {
			for (auto& [p, r] : m_resources) {
				r->m_needed = false;
			}
		}

		void EndScene() {
			for (Resource* r : m_pending) {
				if (!r->m_loaded) {
					r->Load(m_vfs);
					r->m_loaded = true;
				}
			}
			m_pending.clear();
			for (auto& [p, r] : m_resources) {
				if (!r->m_needed && r->IsLoaded()) {
					r->Unload();
					r->m_loaded = false;
				}
			}
		}

		void Update() {
			for (Resource* r : m_pending) {
				if (!r->m_loaded) {
					r->Load(m_vfs);
					r->m_loaded = true;
				}
			}
			m_pending.clear();
		}

	private:
		template<typename T>
		T& Cast(Resource& r, const std::string& path) {
			T* t = dynamic_cast<T*>(&r);
			if (!t) throw std::logic_error("Resource has a different tpye: " + path);
			return *t;
		}

		std::string ReadTextFromFile(const std::string& path);

		const VirtualFileSystem& m_vfs;
		std::unordered_map<std::string, std::unique_ptr<Resource>> m_resources;
		std::vector<Resource*> m_pending;
	};
}