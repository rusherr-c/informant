@echo off
setlocal

@chcp 65001
@msbuild .\clientmod\CMemul1.vcxproj /t:Rebuild /p:Configuration=STATIC_LIB /p:Platform=Win32 /clp:UTF8Output >nul

if %errorlevel% neq 0 (
echo CMemul1.vcxproj : error COMPILE0: unknown error has happened during the compilation.
)

copy .\clientmod\STATIC_LIB\CM3Emul.lib .\clientmod-lib\CM3Emul.lib