@echo off
:clonevpn
set http_proxy=http://127.0.0.1:7897 
set https_proxy=http://127.0.0.1:7897
git clone https://github.com/microsoft/vcpkg -v 
if %errorlevel% NEQ 0 goto clone
if %errorlevel% EQU 0 goto install
:clone
git clone https://github.com/microsoft/vcpkg -v 
if %errorlevel% NEQ 0 goto clonevpn
if %errorlevel% EQU 0 goto install
:install
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg install fmt:x64-windows
.\vcpkg integrate install