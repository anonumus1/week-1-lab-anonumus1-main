# CSI2372 --- Week 1 Lab Handout

**Topic:** CMake, RAII, and Sanitizers\
**Course:** Advanced Programming Concepts with C++ (Fall 2025)\

------------------------------------------------------------------------
## Learning Objectives  

By the end of this lab, you should be able to:  

- Set up and verify the development environment.  
- Clone and build a starter project using **GitHub Classroom**.  
- Configure and build projects with **CMake** in Debug and Release modes.  
- Use sanitizers (**ASan**, **UBSan**) to detect memory and runtime errors.  
- Understand how **RAII (Resource Acquisition Is Initialization)** works in C++.  
- Submit work via GitHub Classroom. 

---

## Pre-Lab Checklist  

Install and verify the following tools before the lab:  

- **GCC ≥ 13** 
- **CMake ≥ 3.24**  
- **Git**   
- IDE: **VS Code** (with CMake Tools), **CLion**, or **Visual Studio**  

Check installation:  
```bash
g++ --version
cmake --version
git --version
```
##  Step 1 Accept & Clone the Lab Assignment
Accept the Week 1 Lab link on Brightspace. GitHub will create a private repository for you (week1-USERNAME). Next, clone your repository onto your computer.

## Step 2 — Configure and Initial Build  

First, configure and build the project in **Debug** mode:  
```bash
cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
```  
At this point, you will notice that some tests **fail**.  
This is expected, because the code in Step 3 is not yet completed.  
Keep these failing results and you will fix them in next steps.  

---

## Step 3 — Complete the TODOs in the Starter Code  

Inside some files, you will find **TODO comments** with ready-made code provided.  
### Tasks:  
1. Open the files (`src/utils.cpp`, `app/main.cpp`, `tests/tests.cpp`).  
2. Follow the TODO instructions: remove the comments and activate the given code.  
3. Rebuild and re-run the tests:  
   ```bash
   cmake --build build/debug
   ctest --test-dir build/debug --output-on-failure
   ```  
4. This time, all tests should **pass**.  
5. also try building in **Release** mode:  
```bash
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
```  
Compare **binary sizes** and **execution times** between Debug and Release builds.  

---

## Step 4 — Use Sanitizers (Debug Mode)  

In Debug mode, enable runtime error detection by adding the following to your `CMakeLists.txt`:  

```cmake
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()
```  

Rebuild in Debug mode.  
Introduce a small bug (for example, access `v[1000000]` in a vector of size 3) and observe how sanitizers report the error.  

---
## Step 5 — RAII (Resource Management)  

The repository already includes a simple **RAII demo** (`raii_demo`) and a test (`raii_tests`).  

- Build and run them to see how resources are automatically released when objects go out of scope.  
- Observe how this prevents resource leaks without needing manual cleanup.  

Run with:  
```bash
./build/debug/raii_demo
ctest --test-dir build/debug --output-on-failure
```  

Add a short note in your report about what you observed.  

---

##  Step 6 — Submission  

1. Create a short **report file** (e.g., `REPORT.md` or `REPORT.pdf`) in your repository.  
   - Summarize your observations from each step with screenshots:  
     - Differences between Debug and Release builds (size, speed).  
     - What you saw when running with sanitizers (error messages).  
     - How RAII automatically released resources in the demo.  
     - Results of the tests you ran (before/after uncommenting TODO code).  
   - Keep it brief but clear (1–2 pages).  

2. Commit and push both your code and your report:  
```bash
git add -A
git commit -m "Week1: completed lab tasks with report"
git push
```