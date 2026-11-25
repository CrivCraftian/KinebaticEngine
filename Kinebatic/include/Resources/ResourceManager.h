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

		// Primarly used on application init
		// Registers the types the resource manager will manage
		// Strip exstension allows certain files (shader .vert .frag) to exist without extensions for special functionality.
		// For example, one resource needing multiple files
		template<typename T>
		void RegisterType(std::initializer_list<std::string> extensions, bool stripExtension = false) {
			for (auto& ext : extensions) {
				m_factories[ext] = [this, stripExtension](const std::string& path) { Add<T>(stripExtension 
					? std::filesystem::path(path).replace_extension().generic_string() 
					: path); };
			}
		}

		// Used on project initialisiation to scan through all resources and load them into memory
		// Not to be confused with loading of their data
		// This is applied to all files in the Resource folder
		// Only those with a registered exstension are added
		void ScanMounts() {
			m_vfs.ForEachFile([this](const std::string& path) {
				auto it = m_factories.find(std::filesystem::path(path).extension().string());
				if (it != m_factories.end()) { it->second(path); };
				if (m_debug) {
					KBT_INFO("Resource Manager: Scan registered " + path);
				}
				});
		}

		// Adds resource to storage
		// Doesn't load resource, essentially just creates the data holder
		template<typename T>
		T& Add(const std::string path) {
			auto& slot = m_resources[path];
			if (!slot) slot = std::make_unique<T>(path);
			return Cast<T>(*slot, path);
		}

		// Used to activate data loading
		// Used at the beginning of scenes to load the resources data to memory
		// Can be used mid scene (don't tho)
		// Returns reference to the requested resource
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

		// Clears resources to not needed so they can by cycled if not requested again
		void BeginScene() {
			for (auto& [p, r] : m_resources) {
				r->m_needed = false;
			}
		}

		// Ran at the end of scene init
		// Loads all requested data
		// Unloads the no longer needed
		void EndScene() {
			LoadPending();
			UnloadUneeded();
		}

		// Loads any data that is requested during mid scene
		void Update() {
			LoadPending();
		}

	private:
		// Casts resource to the generic type
		template<typename T>
		T& Cast(Resource& r, const std::string& path) {
			T* t = dynamic_cast<T*>(&r);
			if (!t) throw std::logic_error("Resource has a different tpye: " + path);
			return *t;
		}

		// Loads all resources requested still standing in queue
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

		// Unloads no longer requested data
		// Only called once per scene
		// May make alterations later depending on how dynamic I need resource loading
		// Will aim to have only used resources per scene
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