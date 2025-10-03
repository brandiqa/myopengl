#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <array>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "util.hpp"

// settings
const unsigned int SCREEN_WIDTH  = 800;
const unsigned int SCREEN_HEIGHT = 600;
const int          SCREEN_X_POS  = 0;
const int          SCREEN_Y_POS  = 0;

struct BufferObject {
  unsigned int VBO;
  unsigned int VAO;
};

// callback function declarations
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

static void render(const unsigned int& shaderProgram, unsigned int& VAO) {
  // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
  glClearColor(0.2F, 0.3F, 0.3F, 1.0F);
  glClear(GL_COLOR_BUFFER_BIT);

  // draw our first triangle
  glUseProgram(shaderProgram);

  // seeing as we only have a single VAO there's no need to bind it
  // every time, but we'll do so to keep things a bit more organized
  glBindVertexArray(VAO);
  glDrawArrays(GL_TRIANGLES, 0, 3);
  // glBindVertexArray(0); // no need to unbind it every time

  // uncomment this call to draw in wireframe polygons.
  //   glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
}

static void createVertexBuffer(BufferObject& buffObj) {
  // set up vertex data (and buffer(s)) and configure vertex attributes
  const unsigned int numVertices = 9;
  // NOLINTBEGIN(*-magic-numbers)
  std::array<float, numVertices> vertices = {
      -0.5F, -0.5F,
      0.0F, // left
      0.5F,  -0.5F,
      0.0F, // right
      0.0F,  0.5F,
      0.0F // top
           // NOLINTEND(*-magic-numbers)
  };

  // unsigned int VBO, VAO;
  glGenVertexArrays(1, &buffObj.VAO);
  glGenBuffers(1, &buffObj.VBO);
  // bind the Vertex Array Object first, then bind and set vertex buffer(s), and
  // then configure vertex attributes(s).
  glBindVertexArray(buffObj.VAO);

  glBindBuffer(GL_ARRAY_BUFFER, buffObj.VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) nullptr);
  glEnableVertexAttribArray(0);

  // note that this is allowed, the call to glVertexAttribPointer registered VBO
  // as the vertex attribute's bound vertex buffer object so afterwards we can
  // safely unbind
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // You can unbind the VAO afterwards so other VAO calls won't accidentally
  // modify this VAO, but this rarely happens. Modifying other VAOs requires a
  // call to glBindVertexArray anyways so we generally don't unbind VAOs (nor
  // VBOs) when it's not directly necessary.
  glBindVertexArray(0);
}

static auto addShader(const GLuint& shaderProgram, const char* pShaderText, GLenum ShaderType)
    -> void {
  GLuint shaderObj = glCreateShader(ShaderType);

  if (shaderObj == 0) {
    std::cerr << "Error creating shader type " << ShaderType << "\n";
    exit(EXIT_FAILURE);
  }

  const std::array<const GLchar*, 1> sourceCode{pShaderText};
  const std::array<GLint, 1>         lengths{(GLint) strlen(pShaderText)};

  glShaderSource(shaderObj, 1, sourceCode.data(), lengths.data());
  glCompileShader(shaderObj);

  GLint                        success{0};
  const int                    LOG_SIZE = 1024;
  std::array<GLchar, LOG_SIZE> InfoLog{};

  glCompileShader(shaderObj);

  // Check for compilation errors
  glGetShaderiv(shaderObj, GL_COMPILE_STATUS, &success);
  if (success == 0) {
    glGetShaderInfoLog(shaderObj, LOG_SIZE, nullptr, InfoLog.data());
    std::cerr << "Error compiling shader type " << ShaderType << InfoLog.data() << "\n";
    exit(EXIT_FAILURE);
  }

  // Attach compiled shader to program
  glAttachShader(shaderProgram, shaderObj);

  // Delete shader as it's now linked into our program
  glDeleteShader(shaderObj);
}

static void compileShaders(const unsigned int& shaderProgram) {
  const char* vertShadFile = "shaders/vertex_shader.glsl";
  const char* fragShadFile = "shaders/fragment_shader.glsl";

  try {
    const std::string vertShadSrc = util::file_to_string(vertShadFile);
    addShader(shaderProgram, vertShadSrc.c_str(), GL_VERTEX_SHADER);
  } catch (...) {
    std::cerr << "Unable to read: " << vertShadFile << "\n";
    exit(EXIT_FAILURE);
  }

  try {
    const std::string fragShadSrc = util::file_to_string(fragShadFile);
    addShader(shaderProgram, fragShadSrc.c_str(), GL_FRAGMENT_SHADER);
  } catch (...) {
    std::cerr << "Unable to read: " << fragShadFile << "\n";
    exit(EXIT_FAILURE);
  }

  GLint                        success{0};
  const int                    LOG_SIZE = 1024;
  std::array<GLchar, LOG_SIZE> infoLog{};

  glLinkProgram(shaderProgram);
  // check for linking errors
  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
  if (success == 0) {
    glGetProgramInfoLog(shaderProgram, LOG_SIZE, nullptr, infoLog.data());
    std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog.data() << '\n';
  }

  // Validate program
  glValidateProgram(shaderProgram);
  glGetProgramiv(shaderProgram, GL_VALIDATE_STATUS, &success);
  if (success == 0) {
    glGetProgramInfoLog(shaderProgram, LOG_SIZE, nullptr, infoLog.data());
    std::cerr << "ERROR::SHADER::PROGRAM::VALIDATION_FAILED\n" << infoLog.data() << '\n';
  }
}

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
  glewExperimental = GL_TRUE; // Needed for core profile
  std::cout << "Status: Using GLEW " << glewGetString(GLEW_VERSION) << "\n";
  std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";

  // Set OpenGL rendering window size
  glViewport(SCREEN_Y_POS, SCREEN_Y_POS, SCREEN_WIDTH, SCREEN_HEIGHT);

  const int shaderProgram = glCreateProgram();

  // build and compile our shader program
  compileShaders(shaderProgram);

  // Create vertex data and copy to GPU memory
  BufferObject buffObj{.VBO = 0, .VAO = 0};
  createVertexBuffer(buffObj);

  // render loop
  while (glfwWindowShouldClose(window) == 0) {
    processInput(window);

    render(shaderProgram, buffObj.VAO);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved)
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // optional: de-allocate all resources once they've outlived their purpose:
  glDeleteVertexArrays(1, &buffObj.VAO);
  glDeleteBuffers(1, &buffObj.VBO);
  glDeleteProgram(shaderProgram);

  // glfw: terminate, clearing all previously allocated GLFW resources.
  glfwTerminate();

  return EXIT_SUCCESS;
}

// process all input: query GLFW for keys pressed/released and react accordingly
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
