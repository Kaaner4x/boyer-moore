# Boyer-Moore File Search Application 🔍

A clean, modern, and robust C console application to search for patterns in files using the Boyer-Moore-Horspool algorithm. Designed with line number tracking, memory safety, dynamic file loading, and flexible input handling.

## 📺 Demo

Here is a short demonstration of the application in action:

<!-- Option 1: Animated GIF (Recommended for GitHub READMEs) -->
<img src="video/showcase.gif" width="100%" alt="Boyer-Moore Search Demo">

<!-- Option 2: Direct MP4 Video upload (Supported by GitHub Markdown) -->
<!-- <video src="https://github.com/Kaaner4x/boyer-moore/raw/main/video/showcase.mp4" controls width="100%" muted autoplay loop></video> -->

## 📖 What is this Boyer-Moore File Search Application?

This application is a command-line tool that allows you to search for specific text patterns (substrings) inside a target file using the Boyer-Moore-Horspool algorithm. Key characteristics of the implementation include:
- Efficient string search using a preprocessed bad character heuristic jump table (\(O(n/m)\) average/best-case complexity).
- Precise match locations displaying both **character index** and **1-based line number**.
- Robust input handling supporting command-line arguments, interactive console prompts, and automated file-path quote stripping.

It provides a performant alternative to basic search tools, particularly when searching for patterns in large text files.

## 🎯 Key Features

1. **Boyer-Moore-Horspool Algorithm**: Leverages the bad character heuristic to skip sections of text during matching, offering sub-linear search time in the best/average cases.
2. **Dynamic File Loading**: Reads entire file content dynamically using binary reading (`rb`) mode, supporting various encoding types and ensuring buffer sizes match file size.
3. **Line and Offset Tracking**: Computes the exact 1-based line number for each matched pattern, making it highly practical for source code or document searching.
4. **Flexible Running Modes**:
   - **Full Command-Line**: Run with both file path and pattern directly: `main.exe <file_path> <pattern>`.
   - **Semi-Command-Line**: Provide the file path in command line, and prompt interactively for the search pattern: `main.exe <file_path>`.
   - **Fully Interactive**: Launch without arguments and get guided prompts for both parameters.
5. **Path Cleaning Utility**: Automatically parses and cleans drag-and-dropped file paths by stripping surrounding double (`"`) or single (`'`) quotes.

## 🚀 How to Run

Follow these steps to compile and run the application on your local machine:

### Prerequisites
- A C compiler (e.g., [GCC / MinGW](https://www.mingw-w64.org/) or MSVC Clang) must be installed on your system.

### Steps
1. **Clone the repository** (or download the source code):
   ```bash
   git clone https://github.com/Kaaner4x/boyer-moore.git
   ```
2. **Navigate to the project directory**:
   ```bash
   cd boyer-moore
   ```
3. **Build the application**:
   - On Windows/Linux using GCC:
     ```bash
     gcc -o main.exe main.c
     ```
4. **Run the application**:
   - **Option A (Full command line)**:
     ```bash
     ./main.exe sample.txt Alice
     ```
   - **Option B (Semi-command line)**:
     ```bash
     ./main.exe sample.txt
     ```
   - **Option C (Interactive mode)**:
     ```bash
     ./main.exe
     ```
5. **Usage Output**:
   - When run, the program will process the search and display matching indexes and line numbers:
     ```plaintext
     Reading file: sample.txt...
     Searching for pattern: 'Alice'
     ----------------------------------------
     Pattern found at index 70 (Line 4).
     Pattern found at index 322 (Line 7).
     Pattern found at index 620 (Line 13).

     Total 3 match(es) found.
     ----------------------------------------
     ```

## 📄 License

This project is licensed under the [MIT License](LICENSE.txt). See the `LICENSE.txt` file for details.
