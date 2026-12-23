# Huffman Compression & Decompression (C++)

A single-file C++ Huffman coding implementation using custom linked-list and tree classes (`CTNode`, `CNode`, `CSList`, `CBSTree`, `CKNode`, `HCode`) with explicit bitwise packing and unpacking.

## How It Works

1. **Frequency Tally & Tree Building (Phase 1)**
   - Reads `file.txt` character-by-character with `get()` (skipping `\r` from CRLF line endings while keeping `\n`).
   - Builds a sorted list (`CSList`) of `CNode` entries, merges the lowest-frequency nodes into `CTNode` trees, and writes `key.txt`.
   - Encodes newline characters in `key.txt` as `\n,<code>` so they don't break line parsing.
2. **Encoding (Phase 2)**
   - Loads `key.txt` into an `HCode` linked list of `CKNode` entries.
   - Reads `file.txt` again with `get()`, maps each character to its Huffman code, and packs bits into `unsigned char tmp` using `msk << tct`.
   - Flushes completed bytes (and any leftover partial byte) to `cmprsd.txt`.
3. **Decoding**
   - Reads `cmprsd.txt`, shifts bits left into `bits` with `msk`, tracks `depth`, matches against `CKNode` codes, and writes `decmprsd.txt`.
