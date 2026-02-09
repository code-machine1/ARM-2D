@echo off
REM AT32工程清理脚本 - 安全版
REM 保护启动文件、源文件和工程文件

echo ========================================
echo    AT32 MCU工程清理工具 v1.2
echo    安全模式 - 保留关键文件
echo ========================================

echo.
echo 正在分析当前目录...

REM 首先备份Keil工程文件（如果存在）
if exist "*.uvprojx" (
    echo 备份Keil工程文件...
    copy "*.uvprojx" "*.uvprojx.clean_backup" >nul 2>&1
)
if exist "*.uvoptx" (
    copy "*.uvoptx" "*.uvoptx.clean_backup" >nul 2>&1
)

REM ============ 1. 只删除构建输出文件 ============
echo.
echo [1/4] 删除构建输出文件...
del /s /q *.axf *.hex *.bin 2>nul
del /s /q *.map *.lst *.htm *.crf 2>nul
echo 已删除：*.axf, *.hex, *.bin, *.map

REM ============ 2. 只删除编译中间文件 ============
echo.
echo [2/4] 删除编译中间文件...
REM 注意：不删除根目录的.s文件（启动文件可能在此）
for /r %%i in (*.o *.obj *.d *.i *.su) do (
    REM 检查文件是否在Obj或Debug等构建目录中
    echo "%%~pi" | findstr /i "\\obj\\ \\debug\\ \\release\\ \\output\\" >nul
    if not errorlevel 1 (
        echo 删除中间文件: %%~nxi
        del "%%i" 2>nul
    )
)

REM ============ 3. 清理构建目录内容（但不删除目录） ============
echo.
echo [3/4] 清理构建目录内容...
if exist ".\objects" (
    echo 清理objects目录...
    del /q ".\objects\*.*" 2>nul
    echo 保留objects目录结构
)

if exist ".\output" (
    echo 清理output目录...
    del /q ".\output\*.*" 2>nul
)

REM ============ 4. 删除临时文件（保护源文件） ============
echo.
echo [4/4] 删除临时文件...
REM 删除Keil临时文件
del /s /q uvguix.* *.plg 2>nul

REM 删除编译日志
del /s /q build_log.txt JLinkLog.txt 2>nul

REM ============ 保护关键文件 ============
echo.
echo ========================================
echo 保护以下关键文件（不会被删除）：
echo.

REM 保护汇编启动文件（AT32特有的启动文件模式）
for %%f in (startup_*.s) do (
    if exist "%%f" (
        echo  保留: %%f - AT32启动文件
    )
)

REM 保护所有.c/.h源文件（只列出数量）
set count=0
for /r %%f in (*.c) do set /a count+=1
if %count% gtr 0 echo  保留: %count%个C源文件(*.c)

set count=0
for /r %%f in (*.h) do set /a count+=1
if %count% gtr 0 echo  保留: %count%个头文件(*.h)

REM 保护链接脚本
for %%f in (*.ld *.sct *.icf) do (
    if exist "%%f" (
        echo  保留: %%f - 链接脚本
    )
)

REM 保护Keil/IAR工程文件
if exist "*.uvprojx" echo  保留: *.uvprojx - Keil工程文件
if exist "*.uvoptx" echo  保留: *.uvoptx - Keil配置
if exist "*.eww" echo  保留: *.eww - IAR工作空间
if exist "*.ewp" echo  保留: *.ewp - IAR工程

echo ========================================
echo 清理完成！现在可以重新编译项目。
echo.
echo 如果编译仍有问题，请检查：
echo 1. startup_at32f403a_407.s 是否存在
echo 2. 重新选择目标设备
echo 3. 清理后重新编译
echo ========================================
pause