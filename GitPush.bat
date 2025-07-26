@echo off

setlocal enabledelayedexpansion

:: ¼ì²éÊÇ·ñÔÚ Git ²Ö¿âÖĞ
git rev-parse --is-inside-work-tree >nul 2>&1
if errorlevel 1 (
    echo ´íÎó£ºµ±Ç°Ä¿Â¼²»ÊÇ Git ²Ö¿â£¡
    pause
    exit /b
)

:: ÉèÖÃÑÕÉ«
set RED=[91m
set GREEN=[92m
set RESET=[0m

:: ¼ì²é Git ÓÃ»§ĞÅÏ¢
git config --get user.name >nul || (
    echo %RED%Î´ÅäÖÃ Git ÓÃ»§Ãû£¡%RESET%
    set /p "gitname=ÇëÊäÈë Git ÓÃ»§Ãû: "
    git config --global user.name "!gitname!"
)

git config --get user.email >nul || (
    echo %RED%Î´ÅäÖÃ Git ÓÊÏä£¡%RESET%
    set /p "gitemail=ÇëÊäÈë Git ÓÊÏä: "
    git config --global user.email "!gitemail!"
)

:: ÏÔÊ¾±ä¸üÎÄ¼ş
echo %GREEN%=== ±ä¸üÎÄ¼şÁĞ±í ===%RESET%
git status -s

:: ÊäÈëÌá½»ĞÅÏ¢
set /p "commit_msg=ÇëÊäÈëÌá½»ĞÅÏ¢: "
if "!commit_msg!"=="" (
    echo %RED%´íÎó£ºÌá½»ĞÅÏ¢²»ÄÜÎª¿Õ£¡%RESET%
    pause
    exit /b
)

:: ×Ô¶¯Ìí¼Ó .gitignore Èç¹û²»´æÔÚ
if not exist ".gitignore" (
    echo %GREEN%´´½¨ .gitignore ÎÄ¼ş...%RESET%
    (
        echo # Visual Studio ÁÙÊ±ÎÄ¼ş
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
    ) > .gitignore
    git add .gitignore
)

:: Ö´ĞĞ Git ²Ù×÷
echo %GREEN%=== ÕıÔÚÌá½»´úÂë... ===%RESET%
git add .
git commit -m "!commit_msg!"
if errorlevel 1 (
    echo %RED%Ìá½»Ê§°Ü£¡%RESET%
    pause
    exit /b
)

:: ÍÆËÍµ½Ô¶³Ì
echo %GREEN%=== ÍÆËÍ´úÂëµ½ GitHub... ===%RESET%
git push origin main
if errorlevel 1 (
    echo %RED%ÍÆËÍÊ§°Ü£¡ÊÇ·ñÉĞÎ´ÉèÖÃÔ¶³Ì²Ö¿â£¿%RESET%
    set /p "remote_url=ÇëÊäÈëÔ¶³Ì²Ö¿âURL (Èç https://github.com/ÓÃ»§Ãû/²Ö¿âÃû.git): "
    git remote add origin "!remote_url!"
    git push -u origin main
)

echo %GREEN%=== ²Ù×÷Íê³É£¡ ===%RESET%
pause