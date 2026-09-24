#!/bin/bash

CONTAINER=TPEArqui
USER_ID=$(id -u)
GROUP_ID=$(id -g)

docker start $CONTAINER

docker exec -it -u $USER_ID:$GROUP_ID $CONTAINER make clean -C /root/Toolchain
docker exec -it -u $USER_ID:$GROUP_ID $CONTAINER make clean -C /root/
docker exec -it -u $USER_ID:$GROUP_ID $CONTAINER make -C /root/Toolchain
docker exec -it -u $USER_ID:$GROUP_ID $CONTAINER make -C /root/