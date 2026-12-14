FROM debian:bookworm-slim@sha256:99c0b25c46d0214d5a2091092e7908907dcaecd6a962cde0ac700acee222b6f3

# The preserved compiler executables use the 32-bit x86 Linux loader.
RUN apt-get update \
    && apt-get install -y --no-install-recommends libc6-i386=2.36-9+deb12u14 \
    && rm -rf /var/lib/apt/lists/*

