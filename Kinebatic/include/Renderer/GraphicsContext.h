#pragma once
#include <functional>

#include <Resources/Mesh.h>
#include <Resources/Material.h>
#include <glm/glm.hpp>

#include <KBTSettings.h>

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

    /// <summary>
    /// Frame data sent to graphics context
    /// </summary>
    struct FrameData {
        glm::mat4 viewProj{ 1.f };
        glm::vec3 lightDir{ -0.4f, -1.f, -0.3f };
        glm::vec3 lightColour{ 1.f };
        glm::vec3 ambient{ 0.15f };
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

        virtual void SetFrame(const FrameData& f) = 0;
        virtual void DrawMesh(const Mesh& mesh, const Material& mat, const glm::mat4& model) = 0;

        virtual void ApplySettings(const WindowSettings& window) = 0;
    };
}