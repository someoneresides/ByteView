# ByteView

A compact, cross-platform hexadecimal viewer for inspecting binary files from the terminal.

## Features

- Display file offsets, hexadecimal bytes, and printable ASCII side by side.
- Choose a display width from 1 to 32 bytes per row.
- Read files in binary mode, so text and binary content are handled consistently.
- No external dependencies.

## Requirements

- A C11 compiler
- CMake 3.16 or newer

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The executable is placed in the build output directory (on multi-configuration generators, under `Release`).

## Usage

```bash
byteview path/to/file.bin
byteview --width 8 path/to/file.bin
```

Width must be between 1 and 32 bytes. Printable ASCII characters are shown in the right-hand column; other bytes are represented by `.`.

## Tests

The project currently uses a build-and-run smoke test. Build the program and inspect a small sample file with the commands above.

## License

MIT. See [LICENSE](LICENSE).
