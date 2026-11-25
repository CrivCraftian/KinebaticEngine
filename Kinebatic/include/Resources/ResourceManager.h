#pragma once

#include <Macros.h>
#include <Core/Logger.h>

#include <Resources/Mesh.h>
#include <Resources/Shader.h>

#include <unordered_map>
#include <typeindex>
#include <memory>
#include <initializer_list>
#include <filesystem>

#include <Filesystem/VirtualFileSystem.h>

namespace KBT {
	class ResourceManager {
	public:
		explicit ResourceManager(VirtualFileSystem& vfs) : m_vfs(vfs) {};

		DISABLE_COPY_AND_MOVE(ResourceManager);

		void ToggleDebug() { m_debug = !m_debug; };

		template<typename T>
		void RegisterType(std::initializer_list<std::string> extensions, bool stripExtension = false) {
			for (auto& ext : extensions) {
				m_factories[ext] = [this, stripExtension](const std::string& path) { Add<T>(stripExtension 
					? std::filesystem::path(path).replace_extension().generic_string() 
					: path); };
			}
		}

		void ScanMounts() {
			m_vfs.ForEachFile([this](const std::string& path) {
				auto it = m_factories.find(std::filesystem::path(path).extension().string());
				if (it != m_factories.end()) { it->second(path); };
				if (m_debug) {
					KBT_INFO("Resource Manager: Scan registered " + path);
				}
				});
		}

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
			LoadPending();
			UnloadUneeded();
		}

		void Update() {
			LoadPending();
		}

	private:
		template<typename T>
		T& Cast(Resource& r, const std::string& path) {
			T* t = dynamic_cast<T*>(&r);
			if (!t) throw std::logic_error("Resource has a different tpye: " + path);
			return *t;
		}

		void LoadPending() {
			for (Resource* r : m_pending) {
				try {
					if (r->m_loaded) continue;
					r->Load(m_vfs);
					r->m_loaded = true;

					if (m_debug) {
						KBT_INFO("Resource Manager: Loaded " + r->path());
					}
				}
				catch (const std::exception& e) {
					KBT_ERROR("Resource Manager: failed to load " + r->path() + ": " + e.what());
				}
			}
			m_pending.clear();
		}

		void UnloadUneeded() {
			for (auto& [path, r] : m_resources) {
				if (r->m_needed || !r->m_loaded) continue;
				r->Unload();
				r->m_loaded = false;
				if (m_debug) {
					KBT_INFO("Resource Manager: Unloaded " + r->path());
				}
			}
		}

		std::string ReadTextFromFile(const std::string& path);


		const VirtualFileSystem& m_vfs;

		std::unordered_map<std::string, std::function<void(const std::string&)>> m_factories;

		std::unordered_map<std::string, std::unique_ptr<Resource>> m_resources;
		std::vector<Resource*> m_pending;

		bool m_debug = false;
	};
}