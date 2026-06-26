#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check OS
OS_TYPE=$(uname)
echo -e "${YELLOW}Detected OS: $OS_TYPE${NC}"

# Function to check if command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Install dependencies based on OS
install_dependencies() {
    if [ "$OS_TYPE" = "Linux" ]; then
        echo -e "${YELLOW}Installing dependencies for Linux...${NC}"
        
        # Check which package manager is available
        if command_exists apt-get; then
            echo "Using apt package manager..."
            sudo apt-get update
            sudo apt-get install -y build-essential libraylib-dev
        elif command_exists yum; then
            echo "Using yum package manager..."
            sudo yum install -y gcc gcc-c++ raylib-devel
        elif command_exists pacman; then
            echo "Using pacman package manager..."
            sudo pacman -S base-devel raylib
        else
            echo -e "${RED}Unsupported package manager. Please install raylib manually.${NC}"
            return 1
        fi
    elif [ "$OS_TYPE" = "Darwin" ]; then
        echo -e "${YELLOW}Installing dependencies for macOS...${NC}"
        
        if command_exists brew; then
            echo "Using Homebrew..."
            brew install raylib
        else
            echo -e "${RED}Homebrew not found. Please install from https://brew.sh${NC}"
            return 1
        fi
    else
        echo -e "${RED}Unsupported OS${NC}"
        return 1
    fi
    
    echo -e "${GREEN}Dependencies installed successfully!${NC}"
}

# Build with CMake (preferred method)
build_with_cmake() {
    echo -e "${YELLOW}Building with CMake...${NC}"
    
    if ! command_exists cmake; then
        echo -e "${RED}CMake not found. Installing...${NC}"
        if [ "$OS_TYPE" = "Linux" ]; then
            sudo apt-get install -y cmake
        elif [ "$OS_TYPE" = "Darwin" ]; then
            brew install cmake
        fi
    fi
    
    # Create build directory
    mkdir -p build
    cd build
    
    # Run CMake
    cmake -DCMAKE_BUILD_TYPE=Release ..
    
    if [ $? -ne 0 ]; then
        echo -e "${RED}CMake configuration failed!${NC}"
        cd ..
        return 1
    fi
    
    # Build
    cmake --build . --config Release
    
    if [ $? -ne 0 ]; then
        echo -e "${RED}Build failed!${NC}"
        cd ..
        return 1
    fi
    
    cd ..
    echo -e "${GREEN}Build successful!${NC}"
}

# Build with g++ (fallback)
build_with_gcc() {
    echo -e "${YELLOW}Building with g++...${NC}"
    
    if ! command_exists g++; then
        echo -e "${RED}g++ not found. Please install gcc.${NC}"
        return 1
    fi
    
    if [ "$OS_TYPE" = "Linux" ]; then
        g++ -std=c++17 -O2 -o snake_game snake_game.cpp -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
    elif [ "$OS_TYPE" = "Darwin" ]; then
        g++ -std=c++17 -O2 -o snake_game snake_game.cpp -lraylib -framework CoreVideo -framework IOKit -framework Cocoa -framework GLFW -framework OpenGL
    fi
    
    if [ $? -ne 0 ]; then
        echo -e "${RED}Compilation failed!${NC}"
        return 1
    fi
    
    echo -e "${GREEN}Build successful!${NC}"
}

# Run the game
run_game() {
    echo -e "${YELLOW}Starting Snake Game...${NC}"
    
    if [ -f "build/bin/snake_game" ]; then
        ./build/bin/snake_game
    elif [ -f "snake_game" ]; then
        ./snake_game
    else
        echo -e "${RED}Executable not found!${NC}"
        return 1
    fi
}

# Main script logic
echo -e "${GREEN}"
echo "╔════════════════════════════════════════╗"
echo "║   Snake Game - C++ with Raylib        ║"
echo "║   Build & Run Script                  ║"
echo "╚════════════════════════════════════════╝"
echo -e "${NC}"

# Check if we should skip dependency installation
if [ "$1" != "--no-deps" ]; then
    echo ""
    read -p "Install/update dependencies? (y/n) " -n 1 -r
    echo ""
    
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        install_dependencies
        if [ $? -ne 0 ]; then
            echo -e "${YELLOW}Proceeding without dependency installation...${NC}"
        fi
    fi
fi

echo ""

# Try CMake first, fallback to g++
if build_with_cmake; then
    run_game
else
    echo -e "${YELLOW}CMake build failed. Trying with g++...${NC}"
    if build_with_gcc; then
        run_game
    else
        echo -e "${RED}All build methods failed!${NC}"
        echo -e "${YELLOW}Please ensure:${NC}"
        echo "  1. g++ or clang is installed"
        echo "  2. Raylib development files are installed"
        echo "  3. You have read/write permissions in current directory"
        exit 1
    fi
fi
