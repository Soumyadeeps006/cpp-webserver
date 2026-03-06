# C++ High-Performance Web Server

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue?logo=c%2B%2B)](https://isocpp.org/)
[![CMake](https://img.shields.io/badge/CMake-005288?logo=cmake&logoColor=white)](https://cmake.org/)
[![Platform](https://img.shields.io/badge/Platform-Linux%2FWSL-lightgrey)]()
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A lightweight, multi-threaded web server written in modern C++ (C++17). This project is designed to run on Windows using the Windows Subsystem for Linux (WSL) to leverage POSIX networking sockets.

---

## 🚀 Features

- **Modern C++17**: Utilizes `std::filesystem`, `std::thread`, and smart pointers.
- **Multi-threaded**: Includes a custom ThreadPool for handling concurrent requests.
- **HTTP/1.1 Support**: Parses GET/POST requests and serves static content.
- **MIME Type Detection**: Automatically determines content types for static files.
- **Logging**: Thread-safe logging utility for debugging and monitoring.
- **Cross-Platform Build**: Configured via CMake for easy compilation on Linux/WSL.

---

## 📋 Prerequisites

You **must** be running this on Windows with WSL enabled. Native Windows MSVC compilation is not supported due to POSIX socket dependencies.

1. **Windows 10/11**
2. **WSL 2** (Ubuntu recommended)
3. **Build Tools**: `build-essential`, `cmake`, `git`

---

## 🛠️ Installation & Setup

### Phase 1: Environment Setup
1. **Enable WSL**:
   Open PowerShell as Administrator and run:
   ```powershell
        wsl --install
   ```
   Restart your computer after installation.

2. **Initialize Ubuntu**:
    Open the "Ubuntu" app from the Start Menu to complete the Linux user setup.

3. **Install Dependencies**:
    Inside the Ubuntu terminal, run:
    ```bash
        sudo apt update && sudo apt install build-essential cmake git -y
    ```

### Phase 2: Project Configuration

1. **Clone/Download**:
    Ensure the project is located in a WSL-accessible path (e.g., /mnt/c/Users/...).

2. **IDE Setup (VS Code / Trae)**:
    * Install the "C/C++" extension.
    * Ensure the IDE is configured to use the WSL Toolchain.
    * The .vscode/c_cpp_properties.json is included to resolve include paths automatically.

---

## 🏗️ Build Instructions

1. Open Ubuntu Terminal.
2. Navigate to the project root:
```bash
    cd /mnt/c/Users/Administrator/Downloads/cpp-webserver
```
3. Create Build Directory:
```bash
    mkdir build && cd build
```
4. Configure with CMake:
```bash
    cmake ..
```
5. Compile:
```bash
    make
```

---

## ▶️ Running the Server
1. Start the Server:
    From the build directory:
    ```bash
        ./webserver
    ```
    Default port is 8080.

2. Verify:
    Open your Windows browser (Chrome, Edge, etc.) and navigate to:
    ```bash
        http://localhost:8080
    ```

3. Stop the Server:
    Press Ctrl + C in the Ubuntu terminal.

---

## 📂 Project Structure

```text
    cpp-webserver/
    ├── include/            # Header files
    │   ├── http/           # HTTP Protocol logic (Request, Response, Parser)
    │   ├── network/        # Socket & Server handling
    │   ├── threadpool/     # Concurrent task execution
    │   └── utils/          # Logging & MIME types
    ├── src/                # Source implementations
    ├── public/             # Static web content (html, css, images)
    ├── CMakeLists.txt      # Build configuration
    └── README.md           # Documentation
```

---

## ⚙️ Configuration
* **Port**: Defined in src/main.cpp (Default: 8080).
* **Thread Count**: Defined in src/main.cpp when initializing the ThreadPool.
* **Static Root**: The server serves files from the public/ directory by default.

---

## 🐛 Troubleshooting

| Issue | Solution |
| :--- | :--- |
| `bash: cmake: command not found` | Run `sudo apt install cmake` in Ubuntu. |
| `error: filesystem: No such file` | Ensure you are using C++17 (`set(CMAKE_CXX_STANDARD 17)`). |
| `Permission denied` when running | Ensure you are in the `build` directory and run `chmod +x webserver`. |
| Browser cannot connect | Check Windows Firewall; ensure port 8080 is allowed for WSL. |

---

## 📄 License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## 🤝 Contributing
* Fork the repository.
* Create a feature branch (git checkout -b feature/AmazingFeature).
* Commit your changes (git commit -m 'Add some AmazingFeature').
* Push to the branch (git push origin feature/AmazingFeature).
* Open a Pull Request.