# Huffman File Compression Tool

A C++ implementation of lossless file compression and decompression using **Huffman Coding**. This project demonstrates core computer science concepts — greedy algorithms, binary trees, priority queues, and binary file I/O — applied to a real-world compression pipeline.

---

## Features

- Compress text files using the Huffman Coding algorithm
- Decompress previously compressed `.bin` files back to their original form
- Automatic Huffman Tree construction from character frequency analysis
- Variable-length binary encoding (frequent characters get shorter codes)
- Binary file generation with packed bits for minimal storage
- Metadata serialization embedded in the compressed file for accurate decompression
- Clean, menu-driven console interface

---

## Project Structure

```
cpp-huffman-compressor/
│
├── src/
│   ├── main.cpp          # Entry point and menu interface
│   ├── Huffman.h         # Class declarations and data structures
│   └── Huffman.cpp       # Core compression/decompression logic
│
├── files/
│   ├── input.txt         # Source file to compress
│   ├── compressed.bin    # Output of compression
│   └── output.txt        # Result of decompression
│
├── README.md
└── .gitignore
```

---

## How It Works

### Compression

1. Read the input file character by character
2. Calculate frequency of each character
3. Build a **min-heap priority queue** from the frequency table
4. Construct a **Huffman Tree** by repeatedly merging the two lowest-frequency nodes
5. Traverse the tree to generate a unique binary code for each character
6. Encode the full input text into a binary string using those codes
7. Pack the binary string into bytes (8 bits per byte) to minimize size
8. Write the compressed bytes and the Huffman code map (metadata) to a `.bin` file

### Decompression

1. Read the metadata (Huffman code map) from the `.bin` file
2. Reconstruct the character-to-code mappings
3. Unpack the stored bytes back into a binary string
4. Decode the binary string using the Huffman mappings
5. Write the recovered text to the output file

---

## Build & Run

### Prerequisites

- C++17 compatible compiler (e.g., `g++ 7+`)

### Compile

```bash
g++ src/*.cpp -o HuffmanCompressor
```

### Run

```bash
./HuffmanCompressor
```

### Menu Options

```
1. Compress File
2. Decompress File
3. Exit
```

Input, compressed, and output files are read from and written to the `files/` directory.

---

## Example

**Input** (`files/input.txt`):
```
Hello world
and you!
```

**Compression output:**
```
Original Size:  160 bits
Encoded Size:   74 bits
Packed Size:    10 bytes
```
> ~53.7% reduction in size

**Decompressed output** (`files/output.txt`):
```
Hello world
and you!
```

---

## Concepts Demonstrated

| Concept | Where Used |
|---|---|
| Greedy Algorithms | Huffman Tree construction (always merge lowest-frequency nodes) |
| Binary Trees | Huffman Tree structure for encoding/decoding |
| Priority Queues | Min-heap to efficiently select minimum-frequency nodes |
| Hash Maps | Character-to-code lookup during encoding |
| Bit Manipulation | Packing/unpacking bits into bytes |
| File I/O | Binary file reading and writing |
| Serialization | Storing and restoring the Huffman code map as metadata |

---

## Technologies

- **Language:** C++17
- **Data Structures:** `std::priority_queue`, `std::unordered_map`, binary tree nodes
- **File Handling:** Binary I/O with `std::ifstream` / `std::ofstream`
- **Algorithm:** Huffman Coding (greedy, optimal prefix-free encoding)

---

## Author

## About

This project implements Huffman Coding in C++ to compress and decompress text files. It uses frequency analysis, Huffman trees, binary encoding, and file serialization to reduce file size while preserving the original data.

Intern ID: CITS3843 