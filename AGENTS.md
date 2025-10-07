# Project Agents

This document outlines the agents and their roles in this OpenGL project.

## Main Agent: OpenGL Application

### Description
The main agent is a C++ OpenGL application that creates a window and renders a simple triangle using GLFW, GLEW, and OpenGL.

### Key Components
- **Window Management**: Uses GLFW for window creation and input handling
- **OpenGL Context**: Initializes OpenGL 3.3 Core Profile context with GLEW
- **Rendering Pipeline**: 
  - Vertex buffer setup for triangle geometry
  - Shader compilation and linking (vertex and fragment shaders)
  - Main render loop with double buffering
- **Resource Management**: Proper cleanup of OpenGL resources

### Files
- `src/main.cc`: Main application entry point
- Shader files (not shown in this code but referenced in compileShaders function)

### Technologies Used
- C++20
- GLFW for windowing and input
- GLEW for OpenGL function loading
- OpenGL 3.3 Core Profile
- Modern OpenGL practices

## Development Agent: Code Structure

### Description
The agent responsible for maintaining the code structure and ensuring clean, maintainable C++ code.

### Responsibilities
- Organize code into logical functions
- Maintain proper resource management
- Follow modern C++ practices
- Handle error conditions gracefully
- Ensure cross-platform compatibility (with Apple support)

## Rendering Agent: Graphics Pipeline

### Description
The agent responsible for the graphics rendering pipeline.

### Responsibilities
- Vertex data setup and buffer management
- Shader program compilation and linking
- Render loop execution
- Viewport management
- Input handling and window resizing

## Resource Management Agent

### Description
The agent responsible for proper resource cleanup and memory management.

### Responsibilities
- Clean up vertex arrays and buffers
- Delete shader programs
- Properly terminate GLFW
- Ensure no memory leaks occur

## Input Handling Agent

### Description
The agent responsible for processing user input.

### Responsibilities
- Handle keyboard input (ESC key to close window)
- Process mouse events
- Update window state on resize
