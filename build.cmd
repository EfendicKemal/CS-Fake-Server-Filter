@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set "VS=%%i"
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul || exit /b 1
cl /nologo /O2 /W3 /MT /LD src\cleanservers.c /Fo"%TEMP%\cleanservers.obj" /Fe"package\cstrike\addons\cleanservers\CleanServers.asi" /link /NOIMPLIB /NOEXP
