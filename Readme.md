# 🐚 Custom Unix Shell in C++

A simple, lightweight Unix shell implementation written in C++ that demonstrates fundamental operating system concepts including process creation, execution, and management.

![C++](https://img.shields.io/badge/C++-11+-blue.svg)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS-lightgrey.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

## 📋 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [System Requirements](#-system-requirements)
- [Installation](#-installation)
- [Usage](#-usage)
- [Built-in Commands](#-built-in-commands)
- [How It Works](#-how-it-works)
- [Code Structure](#-code-structure)
- [Examples](#-examples)
- [Limitations](#-limitations)
- [Troubleshooting](#-troubleshooting)
- [Contributing](#-contributing)
- [Learning Resources](#-learning-resources)
- [License](#-license)

## 🔍 Overview

This is a custom implementation of a Unix shell (similar to bash, zsh, or sh) built from scratch in C++. It demonstrates core operating system concepts including:

- **Process Management**: Creating and managing child processes
- **System Calls**: Using `fork()`, `exec()`, `wait()`, and `chdir()`
- **Input Parsing**: Reading and tokenizing user input
- **Command Execution**: Launching programs and handling built-in commands

Perfect for learning operating systems, systems programming, and understanding how shells work under the hood!

## ✨ Features

### Core Functionality
- ✅ **Command Execution**: Run any system program or command
- ✅ **Built-in Commands**: `cd`, `help`, `exit`
- ✅ **Process Management**: Proper process creation with `fork()` and `execvp()`
- ✅ **Error Handling**: Graceful error handling for invalid commands
- ✅ **Dynamic Memory**: Automatic buffer resizing for long inputs
- ✅ **Command Arguments**: Support for multi-argument commands

### Technical Features
- 📝 **Dynamic Input Buffer**: Automatically expands for long commands
- 🔄 **Process Synchronization**: Parent waits for child process completion
- 💾 **Memory Management**: Proper allocation and deallocation
- 🛡️ **Error Reporting**: Clear error messages using `perror()`

## 🖥️ System Requirements

### Operating System
- **Linux** (Ubuntu, Fedora, Debian, etc.)
- **macOS** (10.x or higher)
- **Unix-like systems** with POSIX compliance

**Note**: This shell is **NOT compatible with Windows** (requires POSIX system calls)

### Compiler
- **g++** (GCC C++ compiler) version 4.8+
- **clang++** version 3.4+
- Any C++11 compatible compiler

### Dependencies
- Standard C++ library
- POSIX system libraries (`unistd.h`, `sys/wait.h`)

## 🔧 Installation

### 1. Clone or Download

```bash
# Clone repository
git clone https://github.com/yourusername/custom-shell.git
cd custom-shell

# Or download the shell.cpp file directly
```

### 2. Compile the Shell

#### Using g++
```bash
g++ -o myshell shell.cpp -std=c++11
```

#### Using clang++
```bash
clang++ -o myshell shell.cpp -std=c++11
```

#### With Warnings Enabled (Recommended)
```bash
g++ -o myshell shell.cpp -std=c++11 -Wall -Wextra
```

### 3. Make Executable (Optional)

```bash
chmod +x myshell
```

### 4. Run the Shell

```bash
./myshell
```

## 🚀 Usage

### Starting the Shell

```bash
./myshell
```

You'll see the prompt:
```
> 
```

### Running Commands

Type any command just like in a regular shell:

```bash
> ls
> pwd
> echo Hello World
> cat file.txt
> ps aux
> grep pattern file.txt
```

### Exiting the Shell

```bash
> exit
```

Or press `Ctrl+D` (EOF)

## 🛠️ Built-in Commands

### `cd` - Change Directory

Change the current working directory.

**Syntax:**
```bash
> cd <directory>
```

**Examples:**
```bash
> cd /home/user/Documents
> cd ..
> cd ~
> cd /usr/local/bin
```

**Error Handling:**
- If no argument provided: "Shell: expected argument to "cd""
- If directory doesn't exist: System error message via `perror()`

### `help` - Display Help

Shows information about the shell and its built-in commands.

**Syntax:**
```bash
> help
```

**Output:**
```
Satyam's SHELL
Type program names and arguments, and hit enter.
The following are built in:
cd
help
exit
Use the man command for information on other programs.
```

### `exit` - Exit Shell

Terminates the shell program.

**Syntax:**
```bash
> exit
```

## 🔬 How It Works

### Architecture Overview

```
┌─────────────────────────────────────────────┐
│         User Input (stdin)                  │
└─────────────────┬───────────────────────────┘
                  │
                  ▼
┌─────────────────────────────────────────────┐
│     shell_read_line()                       │
│     - Read input character by character     │
│     - Dynamic buffer expansion              │
└─────────────────┬───────────────────────────┘
                  │
                  ▼
┌─────────────────────────────────────────────┐
│     shell_split_line()                      │
│     - Tokenize input by delimiters          │
│     - Create array of argument strings      │
└─────────────────┬───────────────────────────┘
                  │
                  ▼
┌─────────────────────────────────────────────┐
│     shell_execute()                         │
│     - Check if built-in command             │
│     - Call built-in function OR             │
│     - Launch external program               │
└─────────────────┬───────────────────────────┘
                  │
        ┌─────────┴─────────┐
        ▼                   ▼
┌───────────────┐   ┌──────────────────┐
│  Built-in     │   │  shell_launch()  │
│  Functions    │   │  - fork()        │
│  - cd()       │   │  - execvp()      │
│  - help()     │   │  - wait()        │
│  - exit()     │   └──────────────────┘
└───────────────┘
```

### Key Functions Explained

#### 1. `shell_loop()`
The main REPL (Read-Eval-Print Loop):
```cpp
// Continuously:
// 1. Display prompt
// 2. Read user input
// 3. Parse input into tokens
// 4. Execute command
// 5. Repeat until exit
```

#### 2. `shell_read_line()`
Reads input from stdin:
- Reads character by character using `getchar()`
- Dynamically expands buffer when needed
- Returns on newline or EOF
- Initial buffer: 1024 bytes

#### 3. `shell_split_line()`
Tokenizes the input string:
- Uses `strtok()` to split by delimiters (space, tab, newline)
- Creates array of string tokens
- Returns NULL-terminated array

#### 4. `shell_execute()`
Executes the command:
```cpp
// 1. Check if empty command
// 2. Check if built-in command
// 3. If built-in: call appropriate function
// 4. If external: call shell_launch()
```

#### 5. `shell_launch()`
Launches external programs:
```cpp
// 1. fork() - Create child process
// 2. Child: execvp() - Replace process with program
// 3. Parent: waitpid() - Wait for child to finish
```

### Process Creation Flow

```
Parent Process (Shell)
        |
        | fork()
        |
        ├─────────────────┐
        │                 │
    Parent            Child
        │                 │
        │            execvp()
        │                 │
   waitpid()         [Program]
        │                 │
        │            Program runs
        │                 │
        │            exit()
        │                 │
        └─────────────────┘
        |
    Continue loop
```

## 📁 Code Structure

### File Organization

```
shell.cpp
├── main()                    // Entry point
├── shell_loop()              // Main REPL
├── shell_read_line()         // Input reading
├── shell_split_line()        // Input parsing
├── shell_execute()           // Command dispatcher
├── shell_launch()            // External program launcher
├── shell_cd()                // Built-in: change directory
├── shell_help()              // Built-in: help info
└── shell_exit()              // Built-in: exit shell
```

### Data Structures

```cpp
// Built-in command names
char *builtin_str[] = {"cd", "help", "exit"};

// Function pointers to built-in implementations
int (*builtin_func[]) (char **) = {
    shell_cd,
    shell_help,
    shell_exit
};
```

### Constants

```cpp
#define SHELL_RL_BUFSIZE 1024   // Initial read buffer size
#define SHELL_TOK_BUFSIZE 1024  // Initial token buffer size
#define SHELL_TOK_DELIM " \t\r\n\a"  // Token delimiters
```

## 💡 Examples

### Basic Commands

```bash
> ls
Documents  Downloads  Pictures  Videos

> pwd
/home/satyam

> echo Hello, Shell!
Hello, Shell!

> whoami
satyam
```

### Using cd Command

```bash
> pwd
/home/satyam

> cd Documents
> pwd
/home/satyam/Documents

> cd ..
> pwd
/home/satyam
```

### Commands with Multiple Arguments

```bash
> ls -la /home
total 12
drwxr-xr-x  3 root   root   4096 Jan 1 00:00 .
drwxr-xr-x 20 root   root   4096 Jan 1 00:00 ..
drwxr-xr-x 15 satyam satyam 4096 Jan 1 00:00 satyam

> grep "pattern" file.txt
Matching pattern line 1
Matching pattern line 2

> cat file1.txt file2.txt
Contents of file1
Contents of file2
```

### Error Handling

```bash
> cd nonexistent_directory
shell: No such file or directory

> invalid_command
Shell: No such file or directory

> cd
Shell: expected argument to "cd"
```

## ⚠️ Limitations

### Current Limitations

1. **No Piping**: Commands like `ls | grep pattern` don't work
2. **No Redirection**: Commands like `ls > file.txt` don't work
3. **No Background Jobs**: Cannot run commands with `&`
4. **No Environment Variables**: `$HOME`, `$PATH` not supported
5. **No Command History**: Cannot use arrow keys to recall previous commands
6. **No Tab Completion**: No auto-completion of commands/files
7. **No Wildcards**: Patterns like `*.txt` not expanded
8. **No Scripting**: Cannot execute shell scripts
9. **Limited Built-ins**: Only `cd`, `help`, `exit`

### Known Issues

- **Memory Management**: Uses C-style `realloc()` with C++ `new[]` (mixed paradigm)
- **No Signal Handling**: Cannot handle `Ctrl+C` gracefully
- **No Job Control**: Cannot suspend/resume processes

## 🐛 Troubleshooting

### Compilation Errors

**Problem**: `error: 'realloc' was not declared in this scope`

**Solution**: Ensure you include `<cstdlib>`:
```cpp
#include <cstdlib>
```

**Problem**: `error: ISO C++ forbids comparison between pointer and integer`

**Solution**: This is due to mixing `new[]` and `realloc()`. See the bug fixes section below.

### Runtime Errors

**Problem**: Shell crashes on long input

**Solution**: The buffer expansion logic should work, but if it crashes:
- Check if `realloc()` is returning valid pointer
- Verify buffer size calculations

**Problem**: Commands not found even though they exist

**Solution**: 
- Ensure `/usr/bin` and `/bin` are in your PATH
- Try using absolute paths: `/bin/ls` instead of `ls`

**Problem**: `cd` doesn't work

**Solution**:
- Verify directory exists: `ls /path/to/directory`
- Check permissions: `ls -ld /path/to/directory`

## 🔧 Bug Fixes & Improvements

### Critical Bug: Mixed Memory Allocation

**Current Issue**:
```cpp
char *buffer = new char[bufsize];  // C++ allocation
buffer = realloc(buffer, bufsize); // C reallocation - WRONG!
```

**Fixed Version**:
```cpp
char *buffer = (char*)malloc(bufsize);  // C allocation
buffer = (char*)realloc(buffer, bufsize); // C reallocation - CORRECT!
```

### Recommended Improvements

1. **Use C++ STL Containers**:
```cpp
#include <sstream>
#include <vector>

string shell_read_line() {
    string line;
    getline(cin, line);
    return line;
}

vector<string> shell_split_line(string line) {
    vector<string> tokens;
    istringstream iss(line);
    string token;
    while (iss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
```

2. **Add Signal Handling**:
```cpp
#include <signal.h>

void handle_sigint(int sig) {
    cout << "\nUse 'exit' to quit the shell\n> " << flush;
}

// In main():
signal(SIGINT, handle_sigint);
```

3. **Add More Built-in Commands**:
```cpp
// pwd - print working directory
int shell_pwd(char **args) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        cout << cwd << endl;
    } else {
        perror("shell");
    }
    return 1;
}
```

## 🤝 Contributing

Contributions are welcome! Here are some ideas:

### Easy Improvements
- [ ] Fix memory allocation mixing (`new[]` + `realloc()`)
- [ ] Add signal handling for `Ctrl+C`
- [ ] Add `pwd` built-in command
- [ ] Add command history (up/down arrows)
- [ ] Add color-coded prompt

### Medium Difficulty
- [ ] Implement piping (`|`)
- [ ] Implement I/O redirection (`>`, `<`, `>>`)
- [ ] Add environment variable support
- [ ] Implement wildcards (`*`, `?`)
- [ ] Add tab completion

### Advanced Features
- [ ] Implement background jobs (`&`)
- [ ] Add job control (`fg`, `bg`, `jobs`)
- [ ] Shell scripting support
- [ ] Implement aliases
- [ ] Add conditional execution (`&&`, `||`)

### How to Contribute

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Test your changes thoroughly
4. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
5. Push to the branch (`git push origin feature/AmazingFeature`)
6. Open a Pull Request

## 📚 Learning Resources

### Understanding System Calls

- **fork()**: [man 2 fork](https://man7.org/linux/man-pages/man2/fork.2.html)
- **exec()**: [man 3 exec](https://man7.org/linux/man-pages/man3/exec.3.html)
- **wait()**: [man 2 wait](https://man7.org/linux/man-pages/man2/wait.2.html)
- **chdir()**: [man 2 chdir](https://man7.org/linux/man-pages/man2/chdir.2.html)

### Recommended Reading

- **"The Linux Programming Interface"** by Michael Kerrisk
- **"Advanced Programming in the UNIX Environment"** by W. Richard Stevens
- **"Operating Systems: Three Easy Pieces"** (Free online)

### Online Tutorials

- [Write a Shell in C](https://brennan.io/2015/01/16/write-a-shell-in-c/) - The inspiration for this project
- [Building Your Own Shell](https://www.gnu.org/software/libc/manual/html_node/Implementing-a-Shell.html)
- [Unix System Calls](https://www.tutorialspoint.com/unix_system_calls/index.htm)

## 📝 License

This project is licensed under the MIT License - see below for details:

```
MIT License

Copyright (c) 2024 Satyam

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 🎓 Educational Purpose

This shell was created for educational purposes to demonstrate:

- ✅ Process creation and management
- ✅ System call usage in C++
- ✅ Basic shell architecture
- ✅ Input/output handling
- ✅ Command parsing and execution

**Perfect for:**
- Operating Systems courses
- Systems Programming assignments
- Learning Unix/Linux internals
- Understanding how shells work

## 👨‍💻 Author

**Satyam**

- Built as a learning project to understand operating systems
- Demonstrates fundamental concepts in systems programming
- Open for improvements and educational use

## 🙏 Acknowledgments

- Inspired by Stephen Brennan's ["Write a Shell in C" tutorial](https://brennan.io/2015/01/16/write-a-shell-in-c/)
- Unix/Linux system call documentation
- The open-source community