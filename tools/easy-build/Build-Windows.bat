@echo off
rem Soulcalibur II NX: builds soulcalibur2.nro from your own Default.xbe (USA Xbox disc).
rem Put this file in a folder with your Default.xbe, start Docker Desktop, and double-click it.
setlocal
title Soulcalibur II NX builder
cd /d "%~dp0"
set IMAGE=devkitpro/devkita64@sha256:1fc388c3a0d34bd2045a6dadcb1020e069d5f876a187fd705de14b4440c00282
set REPOSITORY=https://github.com/Tac24/soulcalibur2-nx.git
set VERSION=all-fixes

where docker >nul 2>nul
if errorlevel 1 (
    echo Docker is not installed. Get Docker Desktop at https://www.docker.com/products/docker-desktop/
    goto end
)
docker info >nul 2>nul
if errorlevel 1 (
    echo Docker is not running. Start Docker Desktop, wait until it says it is running, and try again.
    goto end
)
if not exist "Default.xbe" (
    echo Put your own Default.xbe in this folder first:
    echo %CD%
    goto end
)

echo The first time, about 1 GB of build tools is downloaded.
docker run --rm --platform linux/amd64 -v "%CD%:/game" %IMAGE% bash -c "git clone -q --depth 1 --recursive --shallow-submodules -b %VERSION% %REPOSITORY% /build && bash /build/tools/easy-build/build.sh"
if errorlevel 1 echo It did not finish. The lines above say why.

:end
echo.
pause
