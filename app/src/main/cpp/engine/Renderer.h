#pragma once

#include <GLES2/gl2.h>
#include "MathUtils.h"
#include <vector>

namespace Engine {

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool init(int screenWidth, int screenHeight);
    void shutdown();
    void resize(int screenWidth, int screenHeight);

    void beginFrame();
    void endFrame();

    void beginScreenSpace();
    void endScreenSpace();

    void setCamera(float x, float y, float zoom);
    void getCamera(float& outX, float& outY, float& outZoom) const {
        outX = mCameraX;
        outY = mCameraY;
        outZoom = mCameraZoom;
    }

    Vec2 screenToWorld(const Vec2& screenPos) const;
    Vec2 worldToScreen(const Vec2& worldPos) const;

    void drawRect(float x, float y, float w, float h, float r, float g, float b, float a);
    void drawCircle(float cx, float cy, float radius, float r, float g, float b, float a, int segments = 16);
    void drawLine(float x1, float y1, float x2, float y2, float r, float g, float b, float a, float width = 2.0f);

    void drawText(const std::string& text, float x, float y, float size,
                  float r, float g, float b, float a = 1.0f, bool centerX = false);
    void drawTextWithShadow(const std::string& text, float x, float y, float size,
                            float r, float g, float b, float a = 1.0f,
                            bool centerX = false, float shadowOffset = 2.0f);
    float getTextWidth(const std::string& text, float size) const;
    float getTextHeight(float size) const;

    int getScreenWidth() const { return mScreenWidth; }
    int getScreenHeight() const { return mScreenHeight; }

private:
    GLuint loadShader(GLenum type, const char* shaderSrc);
    void updateWorldMatrix();
    void updateScreenMatrix();
    void applyMatrix(const float* mat);

    int mScreenWidth = 1920;
    int mScreenHeight = 1080;

    float mCameraX = 0.0f;
    float mCameraY = 0.0f;
    float mCameraZoom = 1.0f;

    bool mInScreenSpace = false;
    bool mInitialized = false;

    GLuint mProgram = 0;
    GLint mPositionAttribLocation = -1;
    GLint mProjectionUniformLocation = -1;
    GLint mColorUniformLocation = -1;

    float mWorldMatrix[16];
    float mScreenMatrix[16];

    // Reusable vertex buffer for dynamic draw calls
    std::vector<float> mDynamicVertices;
};

} // namespace Engine
