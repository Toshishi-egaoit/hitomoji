@echo off
setlocal
cd /d "%~dp0"

:: --- 管理者権限チェック ---
openfiles >nul 2>&1
if %errorlevel% neq 0 (
    echo 実行には管理者権限が必要です。
    echo 管理者権限のあるコマンドプロンプトで再実行してください。
    exit /b
)

set CONFIG_DIR=%appdata%\Hitomoji

set SYSTEM_DIR=%SystemRoot%\System32
set TARGET_DIR=%SYSTEM_DIR%\hitomoji
set TARGET_DLL=%TARGET_DIR%\Hitomoji.dll

set SYSTEM_DIR32=%SystemRoot%\SysWOW64
set TARGET_DIR32=%SYSTEM_DIR32%\hitomoji
set TARGET_DLL32=%TARGET_DIR32%\Hitomoji.dll


REM オプション解析
set FORCE=0
if /i "%1"=="/f" set FORCE=1

:: 2. フォルダがなければ作成
if not exist "%CONFIG_DIR%" (
    mkdir "%CONFIG_DIR%"
)

if not exist "%TARGET_DIR%" (
    mkdir "%TARGET_DIR%"
)

if not exist "%TARGET_DIR32%" (
    mkdir "%TARGET_DIR32%"
)

:: 3. 使用中の現行版を .old に退避
if exist "%TARGET_DLL%" (
    move /y "%TARGET_DLL%" "%TARGET_DLL%.old" >nul 2>&1
)
if exist "%TARGET_DLL32%" (
    move /y "%TARGET_DLL32%" "%TARGET_DLL32%.old" >nul 2>&1
)

echo 管理者権限で実行中...

echo 64ビット版DLLのコピーと登録
copy /y "x64\hitomoji.dll" "%TARGET_DIR%"
"%SYSTEM_DIR%\regsvr32.exe" /s "%TARGET_DIR%\hitomoji.dll"

echo 32ビット版DLLのコピーと登録
copy /y "x86\hitomoji.dll" "%TARGET_DIR32%"
"%SYSTEM_DIR32%\regsvr32.exe" /s "%TARGET_DIR32%\hitomoji.dll"

echo プロファイル登録
copy /y "x64\regHitomoji.exe" "%TARGET_DIR%"
"%TARGET_DIR%\regHitomoji.exe"
copy /y "x86\regHitomoji.exe" "%TARGET_DIR32%"
"%TARGET_DIR32%\regHitomoji.exe"

echo 設定ファイルのコピー
REM ユーザー設定は通常更新で保持する。/f を指定した場合のみ上書きする。
for %%F in (hitomoji.ini my.ini) do (
    if not exist "%CONFIG_DIR%\%%F" (
        copy /y "%%F" "%CONFIG_DIR%\"
    ) else if "%FORCE%"=="1" (
        copy /y "%%F" "%CONFIG_DIR%\"
    ) else (
        echo    %%F は既存の設定を保持します。
    )
)
REM 参照用ファイルは既存のユーザー設定に関係なく最新版へ更新する。
copy /y "hitomoji.sample.ini" "%CONFIG_DIR%\"
copy /y "hikanji.ini" "%CONFIG_DIR%\"

REM echo コピー結果は以下の通り
REM dir "%CONFIG_DIR%"

:: 前回のゴミがあれば掃除（リブート後なら消せる）
if exist "%TARGET_DLL%.old" (
    del /q "%TARGET_DLL%.old" >nul 2>&1
)
if exist "%TARGET_DLL32%.old" (
    del /q "%TARGET_DLL32%.old" >nul 2>&1
)

echo インストールが完了しました。このディレクトリは削除しても問題ありません。
if exist "%~dp0Update.md" (
    echo.
    type "%~dp0Update.md"
    echo.
)
cd
pause
