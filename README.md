# RAM Hog - Quick Start

A simple utility to allocate and hold 5GB of RAM for stress testing and system resource validation.

## Quick Start

### Option 1: Direct Compilation

```bash
gcc -O2 -o ram_hog ram_hog.c
./ram_hog
```

Output: `Allocated 5GB, sleeping...`

Press `Ctrl+C` to stop and release memory.

### Option 2: Docker

```bash
# Build the image
docker build -t ram-hog:latest .

# Run with docker-compose
docker-compose up -d

# Stop and clean up
docker-compose down
```

## What It Does

- Allocates 5GB of physical RAM
- Touches every 4KB page to ensure actual memory is used (not just virtual)
- Holds the allocation indefinitely until the process is stopped

## Monitoring

Check memory usage while running:

```bash
# Linux
watch -n 1 'free -h'
ps aux | grep ram_hog

# macOS  
vm_stat 1
```

## Customizing Allocation Size

### Option 1: Using Docker Compose (Recommended)

Edit `docker-compose.yml`:

```yaml
environment:
  MEMORY_SIZE_GB: 8  # Change to 8GB
deploy:
  resources:
    limits:
      memory: 9g
    reservations:
      memory: 8g
```

Then restart:
```bash
docker-compose up -d
```

### Option 2: Runtime Environment Variable

```bash
MEMORY_SIZE_GB=8 ./ram_hog
```

### Option 3: Direct Code Edit

Modify `ram_hog.c`:

```c
size_t size_gb = mem_env ? atoll(mem_env) : 8;  // Change default to 8GB
```

Then recompile: `gcc -O2 -o ram_hog ram_hog.c`

## Use Cases

- Test application behavior under memory pressure
- Validate system memory constraints in containers
- Stress test OOM behavior
- Benchmark performance with reduced available RAM
