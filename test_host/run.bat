@echo off
REM Purpose: Build + run the PC host tests of the C ports against the Python reference: boat time, monitoring-host
REM   watch, night-watch remote, engine alerts, tank fill, hot water, boat mode, cold-box question, watchkeeper
REM   check-in, and the stub anchor watch (the contract an implementation must keep).
REM Version: v1 (2026-12-15) - public edition of the private run.bat (the watch scenario test is not published).
REM Scope: STANDALONE UTILITY - test tooling.
REM Architecture: regenerates vectors from reference\ (tools\make_c_vectors.py, make_hostwatch_vectors.py), compiles
REM   with zig cc (pip package ziglang in reference\.venv), runs the exes. No ESP-IDF needed.
REM Invocation: python -m venv reference\.venv ^&^& reference\.venv\Scripts\python -m pip install -r reference\requirements.txt
REM   then test_host\run.bat from the repo root. Exit code 0 = all pass.
setlocal
cd /d "%~dp0.."
set PY=reference\.venv\Scripts\python.exe
set CC=%PY% -m ziglang cc -std=c11 -O1 -Wall -Wextra -ffp-contract=off
%PY% tools\make_c_vectors.py || exit /b 1
%PY% tools\make_hostwatch_vectors.py || exit /b 1
%CC% -o test_host\test_boattime.exe test_host\test_boattime.c main\boattime.c || exit /b 1
%CC% -o test_host\test_stub.exe test_host\test_stub.c main\anchorwatch.c || exit /b 1
%CC% -o test_host\test_hostwatch.exe test_host\test_hostwatch.c main\hostwatch.c || exit /b 1
%CC% -o test_host\test_nightwatch.exe test_host\test_nightwatch.c main\nightwatch.c || exit /b 1
%CC% -o test_host\test_alerts.exe test_host\test_alerts.c main\alerts.c || exit /b 1
%CC% -o test_host\test_fill.exe test_host\test_fill.c main\fill.c || exit /b 1
%CC% -o test_host\test_hotwater.exe test_host\test_hotwater.c main\hotwater.c || exit /b 1
%CC% -o test_host\test_boatmode.exe test_host\test_boatmode.c main\boatmode.c || exit /b 1
%CC% -o test_host\test_restock.exe test_host\test_restock.c main\restock.c || exit /b 1
%CC% -o test_host\test_wkeep.exe test_host\test_wkeep.c main\wkeep.c || exit /b 1
test_host\test_boattime.exe || exit /b 1
test_host\test_stub.exe || exit /b 1
test_host\test_hostwatch.exe || exit /b 1
test_host\test_nightwatch.exe || exit /b 1
test_host\test_alerts.exe || exit /b 1
test_host\test_fill.exe || exit /b 1
test_host\test_hotwater.exe || exit /b 1
test_host\test_boatmode.exe || exit /b 1
test_host\test_restock.exe || exit /b 1
test_host\test_wkeep.exe
