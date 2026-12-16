# Huffman File Compression

**Problem:** Plain-text and structured files carry substantial byte-level redundancy that increases storage and transfer overhead.  
**Solution:** A standalone lossless CLI compressor and decompressor written from scratch in **C** using a binary **MinHeap**, optimal **Huffman prefix trees**, and bit-level `.huff` binary serialization.  
**Result:** Up to **80.9% size reduction** on structured text and **53.9% reduction** on LaTeX source files with **100% bit-for-bit lossless recovery**.

## Compression and Decompression Pipeline

```mermaid
flowchart LR
    A["Input File"] --> B["Byte Frequency Table"]
    B --> C["MinHeap Priority Queue"]
    C --> D["Huffman Prefix Tree"]
    D --> E["Pre-Order Tree Serialization"]
    D --> F["Bit-Level Encoder"]
    E --> G[".huff Binary Archive"]
    F --> G
    G --> H["Header and Tree Reconstructor"]
    H --> I["Bit-Level Decoder"]
    I --> J["Recovered File"]
```

## Benchmark Results

Measured locally on the sample fixtures in `data/` compiled with `gcc -Wall -Wextra -O2` and verified bit-for-bit with `cmp`:

| Sample File | Original Size | Compressed `.huff` | Size Reduction | Integrity Check |
| :--- | :---: | :---: | :---: | :---: |
| `data/test_medium.txt` | `10,006 B` | `1,907 B` | `80.9%` | 100% lossless |
| `data/animacao.tex` | `24,374 B` | `11,225 B` | `53.9%` | 100% lossless |
| `data/test_small.txt` | `3 B` | `21 B` | Header overhead on 3-byte input | 100% lossless |

## Quick Start in 3 Commands

```bash
make
make run ARGS="c data/animacao.tex output/animacao.huff"
make run ARGS="d output/animacao.huff output/animacao_recovered.tex"
```

Verify lossless recovery on Linux:

```bash
cmp -s data/animacao.tex output/animacao_recovered.tex && echo "Exact match"
```

## Binary `.huff` Archive Format

1. `4-byte int`: exact byte length of the serialized Huffman tree;
2. `bytes[...]`: pre-order serialized tree using `'1'` followed by the raw byte for leaf nodes and `'0'` for internal nodes;
3. `8-byte long`: exact original file size in bytes to ignore trailing padding bits;
4. `bytes[...]`: packed variable-length bit stream.

## Repository Structure

```text
file-compression/
├── LICENSE                # MIT License
├── Makefile               # Cross-platform build and test targets
├── README.md              # Technical overview and usage guide
├── include/               # Public C headers: arvore_huffman.h and auxiliar.h
├── src/                   # Core C implementation: compressor, decompressor, Huffman tree, MinHeap
├── data/                  # Sample fixtures for compression benchmarks
└── tests/                 # CLI entrypoint in test4.c and unit test suites
```

## Authors

- Anderson Carlos da Silva Morais;
- João Pedro Fernandes de Aquino;
- Marília Fonsêca Andrade.

## License

This repository is licensed under the **MIT License**, available in [`LICENSE`](LICENSE).
