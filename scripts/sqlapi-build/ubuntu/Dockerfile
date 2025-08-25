FROM ubuntu:latest
WORKDIR /usr/src
RUN dpkg --add-architecture i386 && apt-get update -qq && apt-get install g++ g++-multilib make git libcrypt-dev:i386 -qq
COPY ./build.sh ./


