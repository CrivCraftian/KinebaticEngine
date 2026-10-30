#pragma once
#include <Renderer/Buffer.h>
#include <functional>

namespace KBT
{
    struct RendererConfig
    {
        int screenWidth = 1920;
        int screenHeight = 1080;
        bool vsync = true;
        bool fullscreen = false;
        float screenDepth = 200.0f;
        float screenNear = 0.1f;
    };

    class GraphicsContext
    {
    public:
        GraphicsContext() {
            Context = this;
        }

        virtual ~GraphicsContext() = default;

        virtual bool Initialise(const RendererConfig& config) = 0;

        virtual void BeginFrame(float r, float g, float b, float a) = 0;
        virtual void EndFrame() = 0;

        virtual void SetViewport(int width, int height) = 0;

        static void CreateBuffer(Buffer* dest, off_t offset, size_t size, void* src) { return Context->CreateBuffer(dest, offset, size, src); };
        static void CreateBuffer(Buffer* dest, off_t offset, size_t size, std::function<void(void*)> WriterFunct) { return Context->CreateBuffer(dest, offset, size, WriterFunct); };

        static inline GraphicsContext* Context = nullptr;

    protected:
        virtual void CreateBufferImpl(Buffer* dest, off_t offset, size_t size, void* src) = 0;
        virtual void CreateBufferImpl(Buffer* dest, off_t offset, size_t size, std::function<void(void*)> WriterFunct) = 0;
    };
}