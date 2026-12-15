#include <glad/gl.h>
#include <GLFW/glfw3.h>

int main(int argc, char **argv) {
  glfwInit();


  // TODO: Research how to create window at specific location.
  GLFWwindow* window =
      glfwCreateWindow(500, 500, "My Window", nullptr, nullptr);

  glfwMakeContextCurrent(window);

  gladLoaderLoadGL();

  while (!glfwWindowShouldClose(window)) {
    glClearColor(1.0, 1.0, 0.5, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  gladLoaderUnloadGL();

  return 0;
}
