
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
ENV CMAKE_BUILD_PARALLEL_LEVEL=6

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        git \
        ca-certificates \
        gcc-14 \
        g++-14 \
        cmake \
        ninja-build \
        libcurl4-openssl-dev \
        zlib1g-dev \
        libsqlite3-dev \
        libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work

CMD ["bash", "-lc", "cmake -S . -B out/ubuntu-24.04-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=gcc-14 -DCMAKE_CXX_COMPILER=g++-14 && cmake --build out/ubuntu-24.04-release --parallel 6"]
