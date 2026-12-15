#include <GLFW/glfw3.h>

int main(int argc, char **argv) {
  glfwInit();

  GLFWwindow* window =
      glfwCreateWindow(500, 500, "My Window", nullptr, nullptr);

  while (!glfwWindowShouldClose(window)) {
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  return 0;
}
