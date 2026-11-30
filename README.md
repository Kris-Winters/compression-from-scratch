# compression-from-scratch

File compression algorithms in C++, written without compression libraries.

The goal is to learn about compression. I build each algorithm myself.

## Plan

1. Huffman coding
2. LZ77

Each algorithm gets its own folder in `algorithms/`.

## Build

You need CMake and a C++20 compiler.

```
cmake -S . -B build
cmake --build build
```

Run the programs from the repository root, because they read their test files from `testdata/`.

## Status

- **Huffman coding:** works. It compresses a file and decompresses it back to the same bytes.
- **LZ77:** in progress.

