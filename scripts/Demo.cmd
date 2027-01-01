@echo off
setlocal
cd /d "%~dp0.."
if not exist "win\PP6-Diagnostic.exe" (
 echo Build the private Windows preview first. See START_HERE.md.
 pause
 exit /b 1
)
set "PP6_END=2440"
set "PP6_INPUT="
set /p PP6_INPUT=<"kit\exhibition.txt"
set "PP6_HEADLESS="
set "PP6_CAPTURE="
if not exist "private" mkdir "private"
set "log=private\preview-%RANDOM%-%RANDOM%.log"
echo Select your Game 6 image. The test will play automatically.
"win\PP6-Diagnostic.exe" >"%log%" 2>&1
set "result=%ERRORLEVEL%"
echo Preview exited with code %result%. Log saved to %log%.
pause
exit /b %result%
