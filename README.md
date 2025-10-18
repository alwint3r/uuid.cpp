# uuid.cpp

Header-only C++23 library for working with RFC 4122 UUIDs. It provides lightweight helpers for generating random v4 and time-ordered v7 UUIDs, parsing textual representations, and inspecting metadata such as variant or version.

## Highlights
- Header-only (`#include "uuid/uuid.hpp"`), no link-time dependency.
- RFC 4122 compliant variant and version handling.
- Thread-local random v4/v7 generation plus a seedable v4 generator utility.
- Friendly CMake target (`uuid::uuid`) for smooth consumption and optional example build.

## Requirements
- CMake ≥ 3.20
- Ninja (default in `build.sh`, optional)
- A C++23-capable compiler (e.g., clang++ 17+, g++ 13+)

## Installation
- **Subdirectory**: drop this repository into your tree and call `add_subdirectory(path/to/uuid.cpp)` before linking `uuid::uuid`.

  ```cmake
  add_subdirectory(external/uuid.cpp)
  add_executable(app main.cpp)
  target_link_libraries(app PRIVATE uuid::uuid)
  ```
- **FetchContent**: pull the project during configure time:

  ```cmake
  include(FetchContent)
  FetchContent_Declare(uuid
      GIT_REPOSITORY https://github.com/alwint3r/uuid.cpp.git
      GIT_TAG        main)
  FetchContent_MakeAvailable(uuid)
  ```

- **System-wide**: configure and build once, then install the headers and CMake package:

  ```bash
  cmake -S . -B build
  cmake --build build --target install
  ```

  Consumers can then rely on `find_package(uuid REQUIRED)` and link `uuid::uuid`.

- **Manual header copy**: copy `include/uuid/uuid.hpp` into your include path; no other files are required.

All entry points live in the header, so linking is unnecessary once the include path is configured.

## Usage
```cpp
#include "uuid/uuid.hpp"
#include <iostream>

int main() {
  const auto random = uuid::uuid::v4();
  const auto ordered = uuid::uuid::v7();

  std::cout << "v4: " << random << '\n';
  std::cout << "v7: " << ordered << '\n';

  if (auto parsed = uuid::uuid::from_string(ordered.to_string())) {
    if (parsed->detect_version() == uuid::version::unix_time) {
      std::cout << "Parsed UUID reports version 7\n";
    }
  }
}
```

## Local Development
- Configure & build (examples enabled): `./build.sh`
- Run the sample program: `./run.sh`
- Execute the test suite: `ctest --test-dir build`
- Build artifacts live in `./build/` (including `compile_commands.json`).

## API Sketch
- `uuid::uuid::v4()` — thread-safe random v4 UUID.
- `uuid::uuid::v7()` — thread-safe, time-orderable v7 UUID (Unix epoch milliseconds).
- `uuid::uuid::from_string(str)` — parse UUID strings (with or without hyphens).
- `uuid::uuid::detect_variant()` / `.detect_version()` — inspect metadata.
- `uuid::generator` — reusable RNG wrapper (`generator gen; auto id = gen();`).
- Streaming and hashing support: `std::cout << id;`, `std::unordered_set<uuid::uuid>`.

See `examples/basic_usage.cpp` for a concrete walkthrough.
