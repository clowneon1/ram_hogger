# Build stage
FROM ubuntu:22.04 AS builder

RUN apt-get update && \
    apt-get install -y --no-install-recommends build-essential && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY ram_hog.c .

RUN gcc -O2 ram_hog.c -o ram_hog

# Runtime stage (small image)
FROM ubuntu:22.04

WORKDIR /app
COPY --from=builder /app/ram_hog .

CMD ["./ram_hog"]
