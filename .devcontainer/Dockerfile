FROM gcc:14

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    cmake git gdb libgtest-dev tree strace make build-essential\
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

CMD ["bash"]
