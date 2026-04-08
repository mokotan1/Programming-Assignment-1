PA1 — Sorting benchmark (Game Algorithms)

=== Git / Cursor 워크스페이스 ===
- Git 저장소 루트는 **이 파일이 있는 폴더**(예: D:\Programming Assignment 1)입니다. Cursor·VS Code에서는 이 폴더만 엽니다.
- 다른 프로젝트(예: gains_and_guide) 하위 폴더에서 `git init` / clone 하지 마세요. 과제 파일과 원격 `Programming-Assignment-1`은 이 루트에만 둡니다.

=== C++ 개발 환경 (Windows + Cursor/VS Code) ===

1) MSYS2 설치: https://www.msys2.org/
2) "MSYS2 UCRT64" 터미널을 열고 툴체인 설치:
   pacman -Syu
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
3) 빌드 (택 1)
   A) 과제 Makefile (UCRT64 터미널에서 프로젝트 폴더로 이동 후):
      make
      ./sort_benchmark.exe
   B) CMake (UCRT64 또는 PATH에 ucrt64\bin 이 잡힌 터미널):
      cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
      cmake --build build
      ./build/sort_benchmark.exe
4) Cursor에서
   - 추천 확장: C/C++, CMake Tools (프롬프트 시 설치)
   - 한 번 "CMake: configure" 태스크 실행 후, 기본 빌드는 Ctrl+Shift+B (CMake: build sort_benchmark)
   - 디버그: F5 — "Debug sort_benchmark (gdb)" (gdb 경로가 C:\msys64\ucrt64\bin\gdb.exe 가 아니면 .vscode\launch.json 수정)
5) PowerShell만 쓸 때 PATH에 UCRT64 넣기 (현재 창만):
   . .\tools\activate-msys2.ps1
   make

MSYS2가 C:\msys64 가 아니면 .vscode\launch.json 의 miDebuggerPath 와 tools\activate-msys2.ps1 경로를 본인 설치 위치에 맞게 수정하세요.

=== Build (요약) ===

Requirements: g++ with C++17. Use -O0 for timing (Makefile / CMake).

ZIP layout for submission: rename the root folder to YourStudentID_PA1 and include report.pdf at the top level per the assignment brief.

Notes:
- Radix digit count d is derived from the maximum value present in the input (equivalent to the number of decimal digits needed). Values are in [0, 99999] for the provided benchmark.
- Merge sort comparison count and heap sort swap count are printed in the diagnostics section for report questions.
