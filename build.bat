@echo off
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
C:\Qt\6.10.0\msvc2022_64\bin\qmake.exe StudentMsgMgr.pro -spec win32-msvc "CONFIG+=release"
nmake
