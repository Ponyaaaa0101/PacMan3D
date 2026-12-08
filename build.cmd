@echo off
setlocal
set "configuration=Release"
if /I "%~1"=="Debug" set "configuration=Debug"
if /I "%~1"=="Release" goto find_msbuild
if "%~1"=="" goto find_msbuild
if /I "%~1"=="Debug" goto find_msbuild
echo Usage: build.cmd [Release^|Debug]
exit /b 2

:find_msbuild
set "vswhere=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "msbuild="
if exist "%vswhere%" (
    pushd "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
    for /f "delims=" %%I in ('vswhere.exe -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find MSBuild\Current\Bin\amd64\MSBuild.exe') do set "msbuild=%%I"
    popd
)
if not defined msbuild (
    echo Install Visual Studio 2022 or 2026 or Build Tools with Desktop development with C++ and Windows SDK.
    echo See README.md for setup instructions.
    exit /b 1
)

"%msbuild%" "%~dp0Source\CourseWork_PacMan3D.vcxproj" /m /nologo /v:minimal "/p:Configuration=%configuration%" /p:Platform=x64
if errorlevel 1 exit /b 1
echo Built: "%~dp0out\x64\%configuration%\CourseWork_PacMan3D.exe"
