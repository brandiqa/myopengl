# Copilot Instructions for AI Coding Agents

## Project Overview
- This is a C++20 OpenGL project based on [Learn OpenGL](https://learnopengl.com/) and [ogldev.com](https://www.ogldev.org/index.html), targeting Windows 11 and MSYS2 UCRT64.
- Main executable: `myopengl.exe` (see `src/main.cc`).
- Uses GLEW and GLFW for OpenGL context and window management.
- Shaders are loaded from `src/shaders/` and copied to the build directory at build time.

## Architecture & Patterns
- Entry point: `src/main.cc` sets up OpenGL, loads shaders, and runs the render loop.
- Utility functions (e.g., file reading) are in `include/util.hpp`.
- Shader source files: `src/shaders/vertex_shader.glsl`, `src/shaders/fragment_shader.glsl`.
- All source files are discovered via CMake's `file(GLOB_RECURSE ...)`.
- Project structure is flat: no complex service boundaries; all logic is in `main.cc` and helpers.

## Build & Run Workflow
- **MSYS2 UCRT64** environment is required. All commands below assume this shell.
- Build system: CMake (with Ninja generator).
- Build presets are defined in `CMakePresets.json` (`debug`, `release`).
- Typical build steps:
  1. `cmake --preset debug` (generates build files)
  2. `cmake --build --preset debug` (compiles)
  3. `cd build/debug && ./myopengl.exe` (run)
- Shaders are automatically copied to `build/debug/shaders` before build (see CMakeLists.txt custom command).

## Debugging & VSCode Integration
- Debugging is set up via `.vscode/launch.json` and CMake Tools integration.
- Launch config uses GDB, with pretty-printing enabled.
- VSCode should be launched from MSYS2 UCRT64 for correct environment.
- Recommended extensions: `ms-vscode.cpptools`, `llvm-vs-code-extensions.vscode-clangd`, `slevesque.shader`.
- Clangd and clang-tidy are configured in `.clangd` and `.clang-tidy`.

## Conventions & Style
- C++20, with strict formatting via `.clang-format` (LLVM style, 2-space indent).
- EditorConfig enforces tabs for C++ files, spaces for others.
- All code is linted with clang-tidy (see CMakeLists.txt and config files).
- Line endings: LF for all text files (see `.gitattributes`).
- All shaders and source files must be present in their respective folders for builds to succeed.

## External Dependencies
- OpenGL, GLEW, GLFW (installed via MSYS2 pacman).
- No network or IPC; all communication is in-process.

## Key Files & Directories
- `src/main.cc`: main application logic
- `include/util.hpp`: utility functions
- `src/shaders/`: shader sources
- `.vscode/`: editor and debug config
- `.clangd`, `.clang-tidy`, `.clang-format`, `.editorconfig`, `.gitattributes`: style and tooling
- `CMakeLists.txt`, `CMakePresets.json`: build system

## Example: Adding a New Shader
1. Place new shader file in `src/shaders/`.
2. Update `main.cc` to load and use the shader.
3. Rebuild; CMake will copy the shader to the build directory.

## Troubleshooting
- If build fails, check MSYS2 environment and that all dependencies are installed.
- If shaders do not load, verify they exist in both `src/shaders/` and `build/debug/shaders/`.
- For clangd/clang-tidy issues, ensure config files are present and paths are correct.

---
For further details, see `README.md` and config files. Please ask for clarification if any workflow or convention is unclear.
