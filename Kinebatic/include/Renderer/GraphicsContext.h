#pragma once
#include <functional>

#include <Resources/Mesh.h>
#include <Resources/Shader.h>
#include <glm/glm.hpp>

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
        virtual ~GraphicsContext() = default;

        virtual bool Initialise(const RendererConfig& config) = 0;

        virtual void BeginFrame(float r, float g, float b, float a) = 0;
        virtual void EndFrame() = 0;
        
        virtual float GetAspect() const = 0;
        virtual void SetViewport(int width, int height) = 0;

        virtual void Draw(const Mesh& mesh, const Shader& shader, const glm::mat4& mvp) = 0;

    protected:
    };
}