#ifndef CGPROJECT_SHADER_H
#define CGPROJECT_SHADER_H

#include <filesystem>
#include <glad/glad.h>

class Shader {
public:
    Shader(const std::filesystem::path& vertexShaderPath, const std::filesystem::path& fragmentShaderPath);
    Shader(const std::filesystem::path& computeShaderPath);
    Shader(const Shader&) = delete;
    Shader(Shader&&) = delete;
    ~Shader();

    Shader& operator=(const Shader&) = delete;
    Shader& operator=(Shader&&) = delete;

    [[nodiscard]]
    GLuint getProgram() const;

private:
    GLuint program;

    [[nodiscard]]
    GLuint createShader(const std::filesystem::path& path, GLenum type);

    void checkProgram();
};

#endif //CGPROJECT_SHADER_H