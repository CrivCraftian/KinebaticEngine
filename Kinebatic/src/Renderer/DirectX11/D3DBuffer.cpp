#include <Renderer/Backend/D3DBuffer.h>
#include <Renderer/Backend/D3DGraphicsContext.h>

#include <exception>

namespace KBT::D3D {
	void D3DBuffer::SetData(const void* sourceData, uint64_t size)
	{
		if (!sourceData || size == 0 || size > Size)
			throw std::runtime_error("Invalid buffer data.");

		D3D11_MAPPED_SUBRESOURCE mapped{};

		HRESULT result = gD3DContext->GetDeviceContext()->Map(
			m_Buffer.Get(),
			0,
			D3D11_MAP_WRITE_DISCARD,
			0,
			&mapped
		);

		if (FAILED(result)) {
			throw std::exception("Failed to map D3D11 buffer");
		}

		memcpy(mapped.pData, sourceData, static_cast<size_t>(size));
		gD3DContext->GetDeviceContext()->Unmap(m_Buffer.Get(), 0);
	}

	void D3DBuffer::SetData(std::function<void(void*)> WriterFunct, uint64_t size)
	{
		if (!WriterFunct || size == 0 || size > Size)
			throw std::runtime_error("Invalid buffer data.");

		D3D11_MAPPED_SUBRESOURCE mapped{};

		HRESULT result = gD3DContext->GetDeviceContext()->Map(
			m_Buffer.Get(),
			0,
			D3D11_MAP_WRITE_DISCARD,
			0,
			&mapped
		);

		if (FAILED(result)) {
			throw std::exception("Failed to map D3D11 buffer");
		}

		WriterFunct(mapped.pData);
		gD3DContext->GetDeviceContext()->Unmap(m_Buffer.Get(), 0);
	}

	D3DBuffer::D3DBuffer(const BufferDesc& desc)
		: Buffer(desc)
	{
		D3D11_BUFFER_DESC bufferDesc{};
		bufferDesc.ByteWidth = static_cast<UINT>(desc.Size);
		bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		bufferDesc.BindFlags = 0;

		switch (desc.Type) {
		case BufferType::VERTEX:
			bufferDesc.BindFlags |= D3D11_BIND_VERTEX_BUFFER;
			break;
		case BufferType::INDEX:
			bufferDesc.BindFlags |= D3D11_BIND_INDEX_BUFFER;
			break;
		case BufferType::CONSTANT:
			bufferDesc.BindFlags |= D3D11_BIND_CONSTANT_BUFFER;
			break;
		default:
			break;
		}

		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		bufferDesc.MiscFlags = 0;
		bufferDesc.StructureByteStride = 0;

		HRESULT result = gD3DContext->GetDevice()->CreateBuffer(
			&bufferDesc,
			nullptr,
			m_Buffer.GetAddressOf()
		);

		if (FAILED(result)) {
			throw std::runtime_error("Failed to create D3D11 buffer");
		}
	}
}