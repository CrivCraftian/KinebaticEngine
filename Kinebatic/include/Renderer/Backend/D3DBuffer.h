#pragma once

#include <Renderer/Buffer.h>
#include <Core.h>

#include <Renderer/Backend/D3D.h>

namespace KBT::D3D {
	class D3DBuffer : public KBT::Buffer {
	public:
		DISABLE_COPY_AND_MOVE(D3DBuffer);

		explicit D3DBuffer(const BufferDesc& desc);

		void SetData(const void* sourceData, uint64_t size) override;
		void SetData(std::function<void(void*)> WriterFunct, uint64_t size) override;

		ID3D11Buffer* GetBuffer() const {
			return m_Buffer.Get();
		}
	private:
		Microsoft::WRL::ComPtr<ID3D11Buffer> m_Buffer;
	};
}