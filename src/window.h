#ifndef CGPROJECT_WINDOW_H
#define CGPROJECT_WINDOW_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <array>

class Window {
public:
    Window(int width, int height, const std::string& title);
    Window(const Window &) = delete;
    Window(Window &&) = delete;
    ~Window();

    Window &operator=(const Window &) = delete;
    Window &operator=(Window &&) = delete;

    [[nodiscard]]
    int getWidth() const;
    [[nodiscard]]
    int getHeight() const;
    [[nodiscard]]
    float getAspectRatio() const;
    [[nodiscard]]
    GLuint getGBuffer() const;
    [[nodiscard]]
    GLuint getAlbedoBuffer() const;
    [[nodiscard]]
    GLuint getOmrBuffer() const;
    [[nodiscard]]
    GLuint getNormalBuffer() const;
    [[nodiscard]]
    GLuint getNormalHistory() const;
    [[nodiscard]]
    GLuint getMotionField() const;
    [[nodiscard]]
    GLuint getDepthBuffer() const;
    [[nodiscard]]
    GLuint getDepthHistory() const;
    [[nodiscard]]
    GLuint getAoBuffer() const;
    [[nodiscard]]
    GLuint getAoHistory() const;
    [[nodiscard]]
    int getKeyState(int key) const;

    [[nodiscard]]
    bool shouldClose() const;

    void swapBuffers();

    void update();

    bool hasBeenResized{ false };
    bool hasBeenIconified{ false };
private:
    int width{}, height{};
    GLFWwindow* window{};
    GLuint gBuffer{};
    GLuint albedoBuffer{};
    GLuint omrBuffer{};
    GLuint motionField{};
    constexpr static int indexCount{ 2 };
    int currentIndex{ 0 };
    std::array<GLuint, indexCount> normalBuffers;
    std::array<GLuint, indexCount> depthBuffers;
    std::array<GLuint, indexCount> aoBuffers;

    [[nodiscard]]
    int getNextBufferIndex() const;

    void createWindow(const std::string& title);
    void updateContext();
    void setupGui();
    void createGBuffer();
    void createBuffers();
    void setBuffer(GLuint buffer, GLenum format);
    void setBuffer(GLuint buffer, GLenum format, GLenum attachment);
    void setBuffers(std::array<GLuint,indexCount>& buffers, GLenum storageFormat, GLenum clearFormat, float clearValue);

    void destroyGui();
    void destroyBuffers();
};

#endif //CGPROJECT_WINDOW_H