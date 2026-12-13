#pragma once
#if defined(__ANDROID__)
#include <GLES3/gl3.h>
#else
#define GL_GLEXT_PROTOTYPES 1
#include <SDL3/SDL_opengl.h>
#endif

#if defined(_WIN32)
#include <SDL3/SDL_video.h>

namespace thkkd {
#define THKKD_GL(X) \
    X(glAttachShader) X(glBindBuffer) X(glBindVertexArray) X(glBlendEquation) \
    X(glBufferData) X(glCompileShader) X(glCreateProgram) X(glCreateShader) \
    X(glDeleteBuffers) X(glDeleteProgram) X(glDeleteShader) X(glDeleteVertexArrays) \
    X(glDrawArraysInstanced) X(glEnableVertexAttribArray) X(glGenBuffers) X(glGenVertexArrays) \
    X(glGetProgramiv) X(glGetShaderiv) X(glGetUniformLocation) X(glLinkProgram) \
    X(glShaderSource) X(glUniform1f) X(glUniform2f) X(glUseProgram) \
    X(glVertexAttribDivisor) X(glVertexAttribIPointer) X(glVertexAttribPointer)

#define THKKD_DECLARE(name) inline decltype(&::name) name;
THKKD_GL(THKKD_DECLARE)
#undef THKKD_DECLARE

inline bool load_gl() {
#define THKKD_LOAD(name) name = reinterpret_cast<decltype(name)>(SDL_GL_GetProcAddress(#name)); if (!name) return false;
    THKKD_GL(THKKD_LOAD)
#undef THKKD_LOAD
    return true;
}
#undef THKKD_GL
}
#endif
