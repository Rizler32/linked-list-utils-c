@echo off
setlocal enabledelayedexpansion

pushd "%~dp0" >nul 2>&1 || exit /b 1

set platform_specific_libs=
set compilerFlags=-lapp
set defines=-D_TRACE

if not "%1"=="--rls" (
    echo Building testbed in debug mode
    set defines=!defines! -D_DEBUG
) else (
    echo Building testbed in release mode
)

set includeDir=%~dp0include
set srcDir=%~dp0src
set bindir=%~dp0..\bin

set libIncludeDir=C:\Dev\C++\lib\atil-1.0.0\include
set libDir=C:\Dev\C++\lib\atil-1.0.0\bin

set appIncludeDir=%~dp0../app/include
set appLibDir=%~dp0../bin
set extraIncludeFlags=-I"%VULKAN_SDK%\Include"
set extraLibDirFlags=-L"%VULKAN_SDK%\Lib"
set extraLibFlags=-lvulkan-1

if not exist "%bindir%" mkdir "%bindir%"

echo Building testbed

REM ---------------------------------------------------------
REM 1. Raccogli tutti i .c da src/ e include/
REM ---------------------------------------------------------
set "sources="

for /r "%srcDir%" %%f in (*.c) do (
    set "sources=!sources! "%%f""
)

REM Aggiungi main.c dell'app se esiste
if exist "main.c" (
    set "sources=!sources! main.c"
) else (
    echo WARNING: main.c not found in app directory.
)

REM ---------------------------------------------------------
REM 2. Compila tutto in un colpo solo
REM ---------------------------------------------------------
gcc %sources% ^
    %defines% ^
    %compilerFlags% ^
    %platform_specific_libs% ^
    %vulkanInclude% ^
    -I"%includeDir%" %extraIncludeFlags% -I"%libIncludeDir%" %extraLibDirFlags% -I"%srcDir%" -I"%appIncludeDir%" ^
    -L"%appLibDir%" -L"%libDir%" ^
    %extraLibFlags% ^
    -o "%bindir%\testbed.exe"

if errorlevel 1 (
    echo ERROR: compilation failed.
    exit /b 1
)

popd >nul 2>&1

echo Build complete.
