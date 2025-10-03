call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsMSBuildCmd.bat"
cd SCE-UNIVERSE
mkdir bin
msbuild /p:OutputPath=.\bin\ /p:AssemblyName=SupportCardEvaluator /p:Platform=x64 /p:AdditionalIncludeDirectories=".\vcpkg\installed\x64-windows\include\"
if %errorlevel% NEQ 0 (
    exit /b 1
)
robocopy /mir .\x64\Debug\ .\bin\
xcopy /Y .\lib\* .\bin\
rem //powershell --command "./bin/SupportCardEvaluator.exe"