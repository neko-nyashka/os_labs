FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    build-essential \
    make \
    mailutils \
    file \
    grep && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . /app

RUN make all

CMD ["make", "test"]