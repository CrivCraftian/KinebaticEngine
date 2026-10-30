#include <Renderer/Buffer.h>

namespace KBT {
	BufferLayout::BufferLayout(std::initializer_list<BufferElement> elements)
		: m_Elements(elements)
	{
		CalculateOffsetsAndStride();
	}

	const std::vector<BufferElement>& BufferLayout::GetElements() const
	{
		return m_Elements;
	}

	uint32_t BufferLayout::GetStride() const
	{
		return m_Stride;
	}

	void BufferLayout::CalculateOffsetsAndStride()
	{
		uint32_t offset = 0;

		for (auto& element : m_Elements) {
			element.Offset = offset;
			offset += element.Size;
		}

		m_Stride = offset;
	}
}