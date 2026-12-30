#!/bin/sh
# Soulcalibur II NX: builds soulcalibur2.nro from your own Default.xbe (USA Xbox disc).
# Put this file in a folder with your Default.xbe, start Docker, and run:  sh build-mac-linux.sh
set -eu
IMAGE=devkitpro/devkita64@sha256:1fc388c3a0d34bd2045a6dadcb1020e069d5f876a187fd705de14b4440c00282
REPOSITORY=${SC2_REPOSITORY:-https://github.com/Tac24/soulcalibur2-nx.git}
VERSION=${SC2_VERSION:-all-fixes}
folder=$(cd "$(dirname "$0")" && pwd)

command -v docker > /dev/null 2>&1 || { echo "Docker is not installed. Get it at https://www.docker.com/products/docker-desktop/"; exit 1; }
docker info > /dev/null 2>&1 || { echo "Docker is not running. Start it, wait until it is ready, and try again."; exit 1; }
[ -n "$(find "$folder" -maxdepth 1 -iname default.xbe)" ] || { echo "Put your own Default.xbe in this folder first: $folder"; exit 1; }

echo "The first time, about 1 GB of build tools is downloaded."
# shellcheck disable=SC2086
docker run --rm --platform linux/amd64 ${SC2_DOCKER_OPTIONS:-} -v "$folder:/game" "$IMAGE" bash -c \
    "git clone -q --depth 1 --recursive --shallow-submodules -b $VERSION $REPOSITORY /build && bash /build/tools/easy-build/build.sh"
