#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <iostream>

// settings
const unsigned int SCREEN_WIDTH  = 800;
const unsigned int SCREEN_HEIGHT = 600;
const int          SCREEN_X_POS  = 0;
const int          SCREEN_Y_POS  = 0;

// callback function declarations
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

auto main() -> int {
  // glfw: initialize and configure
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // glfw window creation
  GLFWwindow* window =
      glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Glew + GLFW OpenGL", nullptr, nullptr);
  if (window == nullptr) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return EXIT_FAILURE;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // Initialize glew - OpenGL function pointers
  GLenum err = glewInit();
  if (GLEW_OK != err) {
    /* Problem: glewInit failed, something is seriously wrong. */
    std::cerr << "Error: " << glewGetErrorString(err) << "\n";
    return EXIT_FAILURE;
  }
  std::cout << "Status: Using GLEW " << glewGetString(GLEW_VERSION) << "\n";
  std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";

  // Set OpenGL rendering window size
  glViewport(SCREEN_Y_POS, SCREEN_Y_POS, SCREEN_WIDTH, SCREEN_HEIGHT);

  const float RED   = 0.2F;
  const float GREEN = 0.3F;
  const float BLUE  = 0.3F;

  // render loop
  while (glfwWindowShouldClose(window) == 0) {
    // input
    processInput(window);

    // Render
    glClearColor(RED, GREEN, BLUE, 1.0F);
    glClear(GL_COLOR_BUFFER_BIT);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  return EXIT_SUCCESS;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react
// accordingly
void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, 1);
  }
}

// glfw: resize opengl window whenever glfw window resizes
void framebuffer_size_callback(GLFWwindow* window, int newWidth, int newHeight) {
  // make sure the viewport matches the new window dimensions; note that width and
  // height will be significantly larger than specified on retina displays.
  glViewport(SCREEN_Y_POS, SCREEN_Y_POS, newWidth, newHeight);
}
