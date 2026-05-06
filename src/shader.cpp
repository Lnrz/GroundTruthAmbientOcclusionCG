#include "shader.h"

#include <fstream>
#include <iostream>

Shader::Shader(const std::filesystem::path& vertexShaderPath, const std::filesystem::path& fragmentShaderPath) {
    const auto vertexShader{ createShader(vertexShaderPath, GL_VERTEX_SHADER) };
    const auto fragmentShader{ createShader(fragmentShaderPath, GL_FRAGMENT_SHADER) };

    program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    checkProgram();

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::Shader(const std::filesystem::path& computeShaderPath) {
    const auto computeShader{ createShader(computeShaderPath, GL_COMPUTE_SHADER) };

    program = glCreateProgram();
    glAttachShader(program, computeShader);
    glLinkProgram(program);
    checkProgram();

    glDeleteShader(computeShader);
}

Shader::~Shader() {
    glDeleteProgram(program);
}

GLuint Shader::getProgram() const { return program; }

GLuint Shader::createShader(const std::filesystem::path& path, const GLenum type) {
    std::ifstream shaderFile{ path };
    if (!shaderFile.is_open()) {
        std::cerr << "Failed to open shader file: " << path << std::endl;
        exit(-1);
    }

    std::stringstream stringStream;
    stringStream << shaderFile.rdbuf();
    const auto source{ stringStream.str() };
    auto sourcePtr{ source.c_str() };
    const GLuint shader{ glCreateShader(type) };
    glShaderSource(shader, 1, &sourcePtr, nullptr);
    glCompileShader(shader);

    GLint result;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &result);
    if (!result) {
        char log[512];
        glGetShaderInfoLog(shader, 512, nullptr, log);
        std::cerr << "Failed to compile shader " << path << std::endl;
        std::cerr << log << std::endl;
        exit(-1);
    }

    return shader;
}

void Shader::checkProgram() {
    GLint result;
    glGetProgramiv(program, GL_LINK_STATUS, &result);
    if (!result) {
        char log[512];
        glGetProgramInfoLog(program, 512, nullptr, log);
        std::cerr << "Failed to link shader program" << std::endl;
        std::cerr << log << std::endl;
        exit(-1);
    }
}
