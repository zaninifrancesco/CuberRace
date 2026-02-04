// Cross-platform OpenGL includes
#ifndef GL_INCLUDES_H
#define GL_INCLUDES_H

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <GL/gl.h>
#include <GL/glu.h>
#include <windows.h>
#elif __APPLE__
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif

#include <GLFW/glfw3.h>

#endif // GL_INCLUDES_H
