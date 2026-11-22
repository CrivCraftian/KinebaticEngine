#pragma once
#include <Renderer/GPUResource.h>

#include <functional>

namespace KBT {
	enum class ShaderDataType {
		Float = 4,
		Float2 = 8,
		Float3 = 12,
		Float4 = 16
	};

	enum class VertexSemantic {
		POSITION,
		NORMAL,
		COLOUR,
		TEXCOORD
	};

	struct BufferElement {
		VertexSemantic Semantic;
		ShaderDataType Type;

		uint32_t Size;
		uint32_t Offset;

		BufferElement(VertexSemantic semantic, ShaderDataType type) :
			Semantic(semantic), 
			Type(type),
			Size(static_cast<uint32_t>(Type)),
			Offset(0) { }
	};

	class BufferLayout {
	public:
		BufferLayout(std::initializer_list<BufferElement> elements);

		const std::vector<BufferElement>& GetElements() const;
		uint32_t GetStride() const;

	private:
		void CalculateOffsetsAndStride();

		std::vector<BufferElement> m_Elements;
		uint32_t m_Stride = 0;
	};

	enum class BufferType {
		VERTEX,
		INDEX,
		CONSTANT
	};

	struct BufferDesc {
		uint64_t Size = 0;
		uint64_t Offset = 0;
		BufferType Type = BufferType::VERTEX;

		BufferLayout layout;
	};

	class Buffer : public GPUResource {
	public:
		uint64_t Size {};
		uint64_t Alignment {};

		virtual void SetData(const void* sourceData, uint64_t size) = 0;
		virtual void SetData(std::function<void(void*)> WriterFunct, uint64_t size) = 0;

		const BufferLayout& GetLayout() const {
			return m_Layout;
		}

	protected:
		Buffer(const BufferDesc& desc)
			: Size(desc.Size), m_Layout(desc.layout) {

		}

	private:
		BufferLayout m_Layout;
	};
}