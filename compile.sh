#!/bin/bash
set -e

cd "$(dirname "$0")"

IMAGE=agodio/itba-so-multiarch:3.1
CONTAINER=so-tpe2
TARGET=${1:-all}          # ./compile.sh        -> memory manager propio
                          # ./compile.sh buddy  -> buddy system

if ! docker image inspect "$IMAGE" > /dev/null 2>&1; then
    docker pull "$IMAGE"
fi

if [ -z "$(docker ps -aq -f name=^${CONTAINER}$)" ]; then
    docker run -d -it --name "$CONTAINER" \
        -v "$PWD:/root" -u "$(id -u):$(id -g)" \
        -v /etc/passwd:/etc/passwd:ro -v /etc/group:/etc/group:ro \
        -e XDG_CACHE_HOME=/tmp \
        "$IMAGE" bash > /dev/null
elif [ -z "$(docker ps -q -f name=^${CONTAINER}$)" ]; then
    docker start "$CONTAINER" > /dev/null
fi

docker exec -t -e GCC_COLORS='error=01;31:warning=01;35:note=01;36:caret=01;32:locus=01:quote=01' "$CONTAINER" make -C /root clean
docker exec -t -e GCC_COLORS='error=01;31:warning=01;35:note=01;36:caret=01;32:locus=01:quote=01' "$CONTAINER" make -C /root "$TARGET"
