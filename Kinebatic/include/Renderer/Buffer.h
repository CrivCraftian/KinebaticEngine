#pragma once
#include <Renderer/GPUResource.h>

namespace KBT {
	class Buffer : public GPUResource {
	public:
		uint64_t Size{};
		uint64_t Allignment{};
	};
}