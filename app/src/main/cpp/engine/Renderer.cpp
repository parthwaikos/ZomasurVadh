#include "Renderer.h"
#include "Log.h"
#include "FontData.h"
#include <cstring>
#include <cmath>

namespace Engine {

static const char* VERTEX_SHADER_SRC =
    "attribute vec2 aPosition;\n"
    "uniform mat4 uProjection;\n"
    "void main() {\n"
    "    gl_Position = uProjection * vec4(aPosition, 0.0, 1.0);\n"
    "}\n";

static const char* FRAGMENT_SHADER_SRC =
    "precision mediump float;\n"
    "uniform vec4 uColor;\n"
    "void main() {\n"
    "    gl_FragColor = uColor;\n"
    "}\n";

Renderer::Renderer() {
    std::memset(mWorldMatrix, 0, sizeof(mWorldMatrix));
    std::memset(mScreenMatrix, 0, sizeof(mScreenMatrix));
}

Renderer::~Renderer() {
    shutdown();
}

GLuint Renderer::loadShader(GLenum type, const char* shaderSrc) {
    GLuint shader = glCreateShader(type);
    if (!shader) {
        LOGE("glCreateShader failed for type %u", type);
        return 0;
    }

    glShaderSource(shader, 1, &shaderSrc, nullptr);
    glCompileShader(shader);

    GLint compiled = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        GLint infoLen = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLen);
        if (infoLen > 1) {
            std::vector<char> infoLog(infoLen);
            glGetShaderInfoLog(shader, infoLen, nullptr, infoLog.data());
            LOGE("Error compiling shader:\n%s", infoLog.data());
        }
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

bool Renderer::init(int screenWidth, int screenHeight) {
    mScreenWidth = screenWidth;
    mScreenHeight = screenHeight;

    GLuint vertexShader = loadShader(GL_VERTEX_SHADER, VERTEX_SHADER_SRC);
    if (!vertexShader) return false;

    GLuint fragmentShader = loadShader(GL_FRAGMENT_SHADER, FRAGMENT_SHADER_SRC);
    if (!fragmentShader) {
        glDeleteShader(vertexShader);
        return false;
    }

    mProgram = glCreateProgram();
    if (!mProgram) {
        LOGE("glCreateProgram failed");
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }

    glAttachShader(mProgram, vertexShader);
    glAttachShader(mProgram, fragmentShader);
    glLinkProgram(mProgram);

    GLint linked = 0;
    glGetProgramiv(mProgram, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint infoLen = 0;
        glGetProgramiv(mProgram, GL_INFO_LOG_LENGTH, &infoLen);
        if (infoLen > 1) {
            std::vector<char> infoLog(infoLen);
            glGetProgramInfoLog(mProgram, infoLen, nullptr, infoLog.data());
            LOGE("Error linking shader program:\n%s", infoLog.data());
        }
        glDeleteProgram(mProgram);
        mProgram = 0;
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    mPositionAttribLocation = glGetAttribLocation(mProgram, "aPosition");
    mProjectionUniformLocation = glGetUniformLocation(mProgram, "uProjection");
    mColorUniformLocation = glGetUniformLocation(mProgram, "uColor");

    resize(screenWidth, screenHeight);

    mInitialized = true;
    LOGI("Renderer initialized successfully (%dx%d)", mScreenWidth, mScreenHeight);
    return true;
}

void Renderer::shutdown() {
    if (mProgram) {
        glDeleteProgram(mProgram);
        mProgram = 0;
    }
    mInitialized = false;
    LOGI("Renderer shut down");
}

void Renderer::resize(int screenWidth, int screenHeight) {
    mScreenWidth = screenWidth;
    mScreenHeight = screenHeight;
    glViewport(0, 0, mScreenWidth, mScreenHeight);
    updateScreenMatrix();
    updateWorldMatrix();
}

void Renderer::updateScreenMatrix() {
    float w = static_cast<float>(mScreenWidth);
    float h = static_cast<float>(mScreenHeight);

    std::memset(mScreenMatrix, 0, sizeof(mScreenMatrix));
    if (w > 0.0f && h > 0.0f) {
        mScreenMatrix[0] = 2.0f / w;
        mScreenMatrix[5] = -2.0f / h;
        mScreenMatrix[10] = -1.0f;
        mScreenMatrix[12] = -1.0f;
        mScreenMatrix[13] = 1.0f;
        mScreenMatrix[15] = 1.0f;
    }
}

void Renderer::updateWorldMatrix() {
    float w = static_cast<float>(mScreenWidth);
    float h = static_cast<float>(mScreenHeight);

    std::memset(mWorldMatrix, 0, sizeof(mWorldMatrix));
    if (w > 0.0f && h > 0.0f) {
        mWorldMatrix[0] = (2.0f * mCameraZoom) / w;
        mWorldMatrix[5] = (-2.0f * mCameraZoom) / h;
        mWorldMatrix[10] = -1.0f;
        mWorldMatrix[12] = -(2.0f * mCameraX * mCameraZoom) / w;
        mWorldMatrix[13] = (2.0f * mCameraY * mCameraZoom) / h;
        mWorldMatrix[15] = 1.0f;
    }
}

void Renderer::setCamera(float x, float y, float zoom) {
    mCameraX = x;
    mCameraY = y;
    mCameraZoom = (zoom > 0.01f) ? zoom : 0.01f;
    updateWorldMatrix();
    if (!mInScreenSpace && mInitialized) {
        applyMatrix(mWorldMatrix);
    }
}

Vec2 Renderer::screenToWorld(const Vec2& screenPos) const {
    float w = static_cast<float>(mScreenWidth);
    float h = static_cast<float>(mScreenHeight);
    float wx = (screenPos.x - w * 0.5f) / mCameraZoom + mCameraX;
    float wy = (screenPos.y - h * 0.5f) / mCameraZoom + mCameraY;
    return Vec2(wx, wy);
}

Vec2 Renderer::worldToScreen(const Vec2& worldPos) const {
    float w = static_cast<float>(mScreenWidth);
    float h = static_cast<float>(mScreenHeight);
    float sx = (worldPos.x - mCameraX) * mCameraZoom + w * 0.5f;
    float sy = (worldPos.y - mCameraY) * mCameraZoom + h * 0.5f;
    return Vec2(sx, sy);
}

void Renderer::applyMatrix(const float* mat) {
    if (mProjectionUniformLocation >= 0) {
        glUniformMatrix4fv(mProjectionUniformLocation, 1, GL_FALSE, mat);
    }
}

void Renderer::beginFrame() {
    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(mProgram);
    glEnableVertexAttribArray(mPositionAttribLocation);

    mInScreenSpace = false;
    applyMatrix(mWorldMatrix);
}

void Renderer::endFrame() {
    glDisableVertexAttribArray(mPositionAttribLocation);
}

void Renderer::beginScreenSpace() {
    mInScreenSpace = true;
    applyMatrix(mScreenMatrix);
}

void Renderer::endScreenSpace() {
    mInScreenSpace = false;
    applyMatrix(mWorldMatrix);
}

void Renderer::drawRect(float x, float y, float w, float h, float r, float g, float b, float a) {
    glUniform4f(mColorUniformLocation, r, g, b, a);

    float vertices[8] = {
        x,     y,
        x + w, y,
        x,     y + h,
        x + w, y + h
    };

    glVertexAttribPointer(mPositionAttribLocation, 2, GL_FLOAT, GL_FALSE, 0, vertices);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void Renderer::drawCircle(float cx, float cy, float radius, float r, float g, float b, float a, int segments) {
    if (segments < 3) segments = 3;
    glUniform4f(mColorUniformLocation, r, g, b, a);

    // Dynamic vertices: center + segments + 1
    size_t vertexCount = static_cast<size_t>(segments + 2);
    mDynamicVertices.resize(vertexCount * 2);

    // Center vertex
    mDynamicVertices[0] = cx;
    mDynamicVertices[1] = cy;

    float angleStep = TWO_PI / static_cast<float>(segments);
    for (int i = 0; i <= segments; ++i) {
        float angle = static_cast<float>(i) * angleStep;
        mDynamicVertices[(i + 1) * 2 + 0] = cx + radius * std::cos(angle);
        mDynamicVertices[(i + 1) * 2 + 1] = cy + radius * std::sin(angle);
    }

    glVertexAttribPointer(mPositionAttribLocation, 2, GL_FLOAT, GL_FALSE, 0, mDynamicVertices.data());
    glDrawArrays(GL_TRIANGLE_FAN, 0, static_cast<GLsizei>(vertexCount));
}

void Renderer::drawLine(float x1, float y1, float x2, float y2, float r, float g, float b, float a, float width) {
    glUniform4f(mColorUniformLocation, r, g, b, a);

    Vec2 p1(x1, y1);
    Vec2 p2(x2, y2);
    Vec2 dir = p2 - p1;
    float len = dir.length();

    if (len < 1e-4f) {
        drawCircle(x1, y1, width * 0.5f, r, g, b, a, 8);
        return;
    }

    Vec2 norm(-dir.y / len, dir.x / len);
    Vec2 offset = norm * (width * 0.5f);

    float vertices[8] = {
        p1.x + offset.x, p1.y + offset.y,
        p1.x - offset.x, p1.y - offset.y,
        p2.x + offset.x, p2.y + offset.y,
        p2.x - offset.x, p2.y - offset.y
    };

    glVertexAttribPointer(mPositionAttribLocation, 2, GL_FLOAT, GL_FALSE, 0, vertices);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

float Renderer::getTextWidth(const std::string& text, float size) const {
    if (text.empty() || size <= 0.0f) return 0.0f;
    float charW = size * 5.0f;
    float spacing = size * 1.5f;
    return static_cast<float>(text.length()) * (charW + spacing) - spacing;
}

float Renderer::getTextHeight(float size) const {
    return size * 7.0f;
}

void Renderer::drawText(const std::string& text, float x, float y, float size,
                        float r, float g, float b, float a, bool centerX) {
    if (text.empty() || size <= 0.0f) return;

    float charW = size * 5.0f;
    float spacing = size * 1.5f;
    float totalW = getTextWidth(text, size);
    float curX = centerX ? (x - totalW * 0.5f) : x;
    float curY = y;

    mDynamicVertices.clear();

    for (char ch : text) {
        if (ch == ' ') {
            curX += charW + spacing;
            continue;
        }

        const uint8_t* glyph = FontGlyphs::getGlyph(ch);
        if (glyph) {
            for (int row = 0; row < 7; ++row) {
                uint8_t rowBits = glyph[row];
                int col = 0;
                while (col < 5) {
                    if (rowBits & (1 << (4 - col))) {
                        int runStart = col;
                        while (col < 5 && (rowBits & (1 << (4 - col)))) {
                            col++;
                        }
                        int runLen = col - runStart;

                        float rx = curX + static_cast<float>(runStart) * size;
                        float ry = curY + static_cast<float>(row) * size;
                        float rw = static_cast<float>(runLen) * size;
                        float rh = size;

                        mDynamicVertices.push_back(rx);      mDynamicVertices.push_back(ry);
                        mDynamicVertices.push_back(rx + rw); mDynamicVertices.push_back(ry);
                        mDynamicVertices.push_back(rx);      mDynamicVertices.push_back(ry + rh);

                        mDynamicVertices.push_back(rx + rw); mDynamicVertices.push_back(ry);
                        mDynamicVertices.push_back(rx + rw); mDynamicVertices.push_back(ry + rh);
                        mDynamicVertices.push_back(rx);      mDynamicVertices.push_back(ry + rh);
                    } else {
                        col++;
                    }
                }
            }
        }
        curX += charW + spacing;
    }

    if (!mDynamicVertices.empty()) {
        glUniform4f(mColorUniformLocation, r, g, b, a);
        glVertexAttribPointer(mPositionAttribLocation, 2, GL_FLOAT, GL_FALSE, 0, mDynamicVertices.data());
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(mDynamicVertices.size() / 2));
    }
}

void Renderer::drawTextWithShadow(const std::string& text, float x, float y, float size,
                                  float r, float g, float b, float a,
                                  bool centerX, float shadowOffset) {
    if (text.empty() || size <= 0.0f) return;
    drawText(text, x + shadowOffset, y + shadowOffset, size, 0.0f, 0.0f, 0.0f, a * 0.85f, centerX);
    drawText(text, x, y, size, r, g, b, a, centerX);
}

} // namespace Engine
