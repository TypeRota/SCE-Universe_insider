@echo off
:: ==============================================
:: Git 智能上传脚本 (Visual Studio 优化版)
:: 修复版：移除ANSI颜色代码
:: ==============================================

:: 初始化设置
setlocal enabledelayedexpansion

:: 检查是否在 Git 仓库
call :check_git_repo || exit /b

:: 主菜单
echo Git 自动化工具
echo 1. 提交并推送所有变更
echo 2. 仅推送现有提交
echo 3. 生成.gitignore
set /p "choice=请选择操作 (1-3): "

if "!choice!"=="1" (
    call :commit_and_push
) else if "!choice!"=="2" (
    call :push_existing
) else if "!choice!"=="3" (
    call :generate_gitignore
) else (
    echo 无效输入！
    pause
    exit /b
)

exit /b

:: ========== 函数定义 ==========

:check_git_repo
git rev-parse --is-inside-work-tree >nul 2>&1
if errorlevel 1 (
    echo 错误：当前目录不是 Git 仓库！
    pause
    exit /b 1
)
git config --get user.name >nul || (
    echo 未配置 Git 用户名
    set /p "username=请输入用户名: "
    git config --global user.name "!username!"
)
git config --get user.email >nul || (
    echo 未配置 Git 邮箱
    set /p "email=请输入邮箱: "
    git config --global user.email "!email!"
)
exit /b 0

:commit_and_push
echo === 检测文件变更 ===
git status -s

set "has_changes=0"
git diff --quiet --exit-code || set "has_changes=1"
git diff --cached --quiet --exit-code || set "has_changes=1"

if !has_changes!==0 (
    echo 没有检测到文件变更
    goto push_only
)

call :check_gitignore

set /p "commit_msg=请输入提交信息: "
if "!commit_msg!"=="" (
    echo 提交信息不能为空！
    pause
    exit /b
)

echo === 正在提交变更 ===
git add .
git commit -m "!commit_msg!"
if errorlevel 1 (
    echo 提交失败！
    pause
    exit /b
)

:push_only
echo === 同步远程仓库 ===
git pull --rebase origin main
git push origin main
if errorlevel 1 (
    echo 推送失败！
    call :handle_push_error
)
echo 操作完成！
pause
exit /b

:check_gitignore
if not exist ".gitignore" (
    echo 生成 .gitignore 文件...
    (
        echo # Visual Studio
        echo .vs/
        echo x64/
        echo Debug/
        echo Release/
        echo *.suo
        echo *.user
        echo *.vcxproj.user
        echo *.db
        echo *.ipch
        echo *.log
        echo bin/
        echo obj/
    ) > .gitignore
    git add .gitignore
)
exit /b

:handle_push_error
set /p "remote_url=请输入远程仓库URL (留空使用默认): "
if not "!remote_url!"=="" (
    git remote set-url origin "!remote_url!"
    git push -u origin main
)
exit /b

:push_existing
echo === 推送现有提交 ===
git log origin/main..main --oneline
if errorlevel 1 (
    echo 没有待推送的提交
) else (
    git push origin main
)
pause
exit /b

:generate_gitignore
call :check_gitignore
echo .gitignore 已生成
pause
exit /b