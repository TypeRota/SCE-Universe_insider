call "E:\vs\IDE\Common7\Tools\VsMSBuildCmd.bat"
cd SCE-UNIVERSE
mkdir bin
msbuild /p:OutputPath=.\bin\ /p:AssemblyName=SupportCardEvaluator
if %errorlevel% NEQ 0 (
    exit /b 1
)
robocopy /mir .\Debug\ .\bin\
rem //powershell --command "./bin/SupportCardEvaluator.exe"