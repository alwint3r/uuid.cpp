# uuid.cpp

Header-only C++23 library for working with RFC 4122 UUIDs. It provides lightweight helpers for generating random v4 UUIDs, parsing textual representations, and inspecting metadata such as variant or version.

## Highlights
- Header-only (`#include "uuid/uuid.hpp"`), no link-time dependency.
- RFC 4122 compliant variant and version handling.
- Thread-local random v4 generator plus seedable generator utility.
- Friendly CMake target (`uuid::uuid`) for smooth consumption and optional example build.

## Requirements
- CMake ≥ 3.20
- Ninja (default in `build.sh`, optional)
- A C++23-capable compiler (e.g., clang++ 17+, g++ 13+)

## Using the Library

### With CMake (recommended)
Add the project as a subdirectory or FetchContent dependency and link the interface target:

```cmake
add_subdirectory(external/uuid)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE uuid::uuid)
```

The target exposes the include directory. Consumers just need:

```cpp
#include "uuid/uuid.hpp"

auto id = uuid::uuid::v4();
```

Install the library (optional) with:

```bash
cmake --build build --target install
```

This exports a `uuid::uuid` package configuration for `find_package(uuid)`.

### Manual Include
Copy `include/uuid/uuid.hpp` into your project and include it directly. All definitions live in the header.

## Local Development
- Configure & build (examples enabled): `./build.sh`
- Run the sample program: `./run.sh`
- Build artifacts live in `./build/` (including `compile_commands.json`).

## API Sketch
- `uuid::uuid::v4()` — thread-safe random v4 UUID.
- `uuid::uuid::from_string(str)` — parse UUID strings (with or without hyphens).
- `uuid::uuid::detect_variant()` / `.detect_version()` — inspect metadata.
- `uuid::generator` — reusable RNG wrapper (`generator gen; auto id = gen();`).
- Streaming and hashing support: `std::cout << id;`, `std::unordered_set<uuid::uuid>`.

See `examples/basic_usage.cpp` for a concrete walkthrough.
