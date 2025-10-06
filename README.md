# OpenGL Coursework Project

The code in this repo is a study based on the book [Learn OpenGL](https://learnopengl.com/) and video tuturials from [ogldev.com](https://www.ogldev.org/index.html). The project was developed on Windows 11 23H2 and built to run wuthin a [msys2](msys2.org) environment. Please note this is a C++20 proeject and requires the most recent GCC compiler.

## Setup

After installing msys2 in your computer (`C:\msys64`), you'll need to launch a `MSYS2 UCRT64` terminal and install the following development tools using `pacman`:

- gcc
- g++
- ninja
- gdb
- cmake
- clang-tools-extra
- git

Use the command `pacman Ss` to search for the above packages and install the latest `UCRT64` versions. You will also need to install the following library dependencies using `pacman`.

- glew
- glfw

Next, locate your `.bashrc` file within your `MSYS2` home directory and copy the following environment variables:

```bash
export CMAKE_C_COMPILER=gcc
export CMAKE_CXX_COMPILER=g++
export CMAKE_MAKE_PROGRAM=ninja
export CMAKE_GENERATOR=Ninja
```

Restart the terminal for changes to take effect. You can now build and run the project using the following commands:

```bash
# Generate configuration(Ninja) build files
cmake --preset debug

# Compile the project
cmake --build --preset debug

# Run executable
cd build/debug
./myopengl.exe
```

## VSCode Setup

Download [VScode](https://code.visualstudio.com/) as a zip file and extract it to the following location: `C:\msys64\opt\vscode`. Add the following line in `.bashrc`:

```bash
export PATH=/opt/vscode/bin:$PATH
```

Restart the terminal, navigate to any project folder and launch vscode with the command `code .`. This will give vscode access to `MSYS2`'s system libraries and binaries via the environment variables. The following extensions are recommended:

- ms-vscode.cpptools
- llvm-vs-code-extensions.vscode-clangd
- slevesque.shader (optional)

While installing the `clangd` extension, you will be prompted to download a binary file. Ignore this and configure your settings as follows:

```json
{
   // Git settings
    "git.path": "C:\\msys64\\usr\\bin\\git.exe",
   // C++ settings
    "C_Cpp.intelliSenseEngine": "disabled",
    "C_Cpp.clang_format_path": "C:\\msys64\\ucrt64\\bin\\clang-format.exe",
    "C_Cpp.codeAnalysis.clangTidy.path": "C:\\msys64\\ucrt64\\bin\\clang-tidy.exe",
    "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
    // CMake settings
    "cmake.generator": "Ninja",
    "cmake.buildDirectory": "${workspaceFolder}/build/${buildType}",
    "cmake.options.statusBarVisibility": "visible",
    "cmake.debugConfig": {
        "name": "CMake Debug",
        "type": "cppdbg",
        "request": "launch",
        "program": "${command:cmake.launchTargetPath}",
        "args": [],
        "stopAtEntry": false,
        "cwd": "${command:cmake.launchTargetDirectory}",
        "environment": [
            {
                "name": "PATH",
                "value": "${env:PATH}:${command:cmake.getLaunchTargetDirectory}"
            },
        ],
        "externalConsole": true,
        "MIMode": "gdb",
        "miDebuggerPath": "C:\\msys64\\ucrt64\\bin\\gdb.exe",
        "setupCommands": [
            {
                "description": "Enable pretty-printing for gdb",
                "text": "-enable-pretty-printing",
                "ignoreFailures": true
            }
        ],
        "preLaunchTask": "CMake: build"
    },
    // Clang settings
    "clangd.path": "C:\\msys64\\ucrt64\\bin\\clangd.exe",
    "clangd.arguments": [
        "--log=verbose",
        "--pretty",
        "--background-index",
        "--clang-tidy",
        "--header-insertion=iwyu",
        "--compile-commands-dir=${workspaceFolder}/build/debug/",
        "--enable-config"
    ],
    "editor.defaultFormatter": "llvm-vs-code-extensions.vscode-clangd",
     // Terminal Settings
    "terminal.integrated.profiles.windows": {
        "PowerShell": {
            "source": "PowerShell",
            "icon": "terminal-powershell"
        },
        "Command Prompt": {
            "path": [
                "${env:windir}\\Sysnative\\cmd.exe",
                "${env:windir}\\System32\\cmd.exe"
            ],
            "args": [],
            "icon": "terminal-cmd"
        },
        "Git Bash": {
            "source": "Git Bash"
        },
        "MSYS2 UCRT": {
            "path": "cmd.exe",
            "args": [
                "/c",
                "C:\\msys64\\msys2_shell.cmd -defterm -here -no-start -ucrt64"
            ],
            "env": {
                "CHERE_INVOKING": "1",
                "MSYSTEM": "UCRT64",
            }
        }
    },
    "terminal.integrated.defaultProfile.windows": "MSYS2 UCRT",
}
```

You may need to run `clangd: Restart Language Server` command to resolve any syntax issue you may come across.

After completing the setup, you can now configure, build and run the project using buttons located on the bottom status bar. You can also run debug via the CMake toolbar or using the shortcut `Ctrl + Shift + D`.


## License

Copyright © 2025 Michael Wanyoike

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

