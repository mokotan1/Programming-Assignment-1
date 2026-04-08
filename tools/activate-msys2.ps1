# One-session PATH helper: use g++/make from MSYS2 UCRT64 in PowerShell.
# Usage:  . .\tools\activate-msys2.ps1

$ucrt = "C:\msys64\ucrt64\bin"
$usr = "C:\msys64\usr\bin"

if (-not (Test-Path $ucrt)) {
    Write-Warning "MSYS2 UCRT64 not found at $ucrt — install from https://www.msys2.org/ then run: pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make"
    return
}

$env:Path = "$ucrt;$usr;$env:Path"
Write-Host "PATH updated: g++ and mingw32-make should be available in this window."
