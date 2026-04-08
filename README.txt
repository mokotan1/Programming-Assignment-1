PA1 — Sorting benchmark (Game Algorithms)

=== Git 저장소 위치 ===
- 이 저장소의 루트는 이 파일이 있는 폴더입니다.
- 다른 프로젝트 하위에서 `git init` / clone 하지 말고, 과제 전용 폴더만 사용하세요.

=== C++ 개발 환경 (Windows) ===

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
4) PowerShell만 쓸 때 PATH에 UCRT64 넣기 (현재 창만):
   . .\tools\activate-msys2.ps1
   make

MSYS2가 C:\msys64 가 아니면 tools\activate-msys2.ps1 안의 경로를 본인 설치 위치에 맞게 수정하세요.

=== Build (요약) ===

Requirements: g++ with C++17. Use -O0 for timing (Makefile / CMake).

ZIP layout for submission: rename the root folder to YourStudentID_PA1 and include report.pdf at the top level per the assignment brief.

Notes:
- Radix digit count d is derived from the maximum value present in the input (equivalent to the number of decimal digits needed). Values are in [0, 99999] for the provided benchmark.
- Merge sort comparison count and heap sort swap count are printed in the diagnostics section for report questions.
