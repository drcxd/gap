#include <iostream>
#include <format>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Application.hh"

/**
 * Wrapper function that convert pointer returned by `glGetString` to
 * char const*, so that it works with `std::format` by default.
 */
auto GLGetString(GLenum e) -> char const* {
  return reinterpret_cast<char const*>(glGetString(e));
};

GLuint gVertexArrayObject = 0;

int main(int argc, char **argv) {
  if (glfwInit() != GLFW_TRUE) {
    std::cerr << "*** Failed to init GLFW!\n";
    return -1;
  }

  Application::Get().Initialize();

  // TODO: Research how to create window at specific location.
  GLFWwindow* window =
      glfwCreateWindow(500, 500, "My Window", nullptr, nullptr);
  if (window == nullptr) {
    std::cerr << "*** Failed to create GLFW window!\n";
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (gladLoaderLoadGL() == 0) {
    std::cerr << "*** Failed to load OpenGL functions!\n";
    return -1;
  }

  std::cout << "OpenGL information:\n"
            << std::format(
                   "VENDOR: {}\n"
                   "RENDERER: {}\n"
                   "VERSION: {}\n"
                   "GLSL VERSION: {}\n",
                   GLGetString(GL_VENDOR),
                   GLGetString(GL_RENDERER),
                   GLGetString(GL_VERSION),
                   GLGetString(GL_SHADING_LANGUAGE_VERSION));

  glGenVertexArrays(1, &gVertexArrayObject);
  glBindVertexArray(gVertexArrayObject);

  glfwSwapInterval(1);

  double last_tick = glfwGetTime();
  while (!glfwWindowShouldClose(window)) {
    int window_width = 0;
    int window_height = 0;
    glfwGetFramebufferSize(window, &window_width, &window_height);
    glViewport(0, 0, window_width, window_height);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glPointSize(5.0F);
    glBindVertexArray(gVertexArrayObject);

    glClearColor(0.5, 0.6, 0.7, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
            GL_STENCIL_BUFFER_BIT);
    Application::Get().Render(static_cast<float>(window_width) /
                              static_cast<float>(window_height));
    glfwSwapBuffers(window);
    glfwPollEvents();
    double this_tick = glfwGetTime();
    float delta = this_tick - last_tick;
    last_tick = this_tick;
    Application::Get().Update(delta);
  }

  glBindVertexArray(0);
  glDeleteVertexArrays(1, &gVertexArrayObject);
  gVertexArrayObject = 0;

  gladLoaderUnloadGL();

  glfwTerminate();

  Application::Get().Shutdown();

  return 0;
}
