
# CS253 Assignment 1 — Memory-Efficient Versioned File Indexer

**Author:** Shreyas Asthana   
**Files:** `241001_ShreyasAsthana.cpp` (source), `241001_ShreyasAsthana.md` (this README), `241001_ShreyasAsthana.pdf` (report), `241001_ShreyasAsthana.jpg` (ScreenShot)
**Date:** 05-03-2026

---

## 1. Executive Summary

This project implements a memory-efficient, versioned, word-level indexer in C++ that reads large text files using a fixed-size buffer and answers analytical queries. The program builds a case-insensitive mapping from words to their frequencies for every version (file) processed and supports three query types: `word` (frequency of a word in a version), `diff` (frequency difference of a word between two versions), and `top` (top-K most frequent words in a version). The implementation is designed to keep memory usage independent of file size (memory grows only with the number of unique words) and to demonstrate required C++ language features (OOP, inheritance, virtual functions, templates, function overloading, exception handling).

---

## 2. Design Overview

### Goals
- Read input files incrementally using a fixed-size buffer (256 KB — 1024 KB).
- Tokenize input into case-insensitive words (alphanumeric sequences only).
- Maintain a separate frequency index per user-named version.
- Support `word`, `diff`, and `top-K` queries via a command-line interface (CLI).
- Demonstrate object-oriented C++ patterns and language features required by the assignment.

### High-level flow
1. Parse CLI arguments.
2. For each version to be indexed: open file with `BufferedFileReader`, read chunk-by-chunk, tokenize with `Tokenizer` (carry partial tokens across chunk boundaries), and update the version's `FrequencyMap`.
3. Execute the user-specified query via polymorphic `Query` classes.
4. Print results and execution metrics (buffer size and elapsed time).

---

## 3. Major Components (Classes)

### `FrequencyMap<K, V>` (template)
- Generic container wrapping `unordered_map<K, V>`.
- Methods:
  - `void increment(const K& key)` — increments frequency (adds new key when needed).
  - `V get(const K& key) const` — returns frequency for a key (0 if not present).
  - `const unordered_map<K,V>& getData() const` — read-only reference to internal map.
- Purpose: central storage for word → count mapping. Implemented as a template to satisfy the assignment requirement for a user-defined template.

### `BufferedFileReader`
- Members: `ifstream file`, `size_t bufferSize`, `unique_ptr<char[]> buffer`.
- Constructor validates buffer size (256–1024 KB), allocates the buffer, and opens the file.
- `bool readChunk(string& out)` reads up to `bufferSize` bytes, returns `true` when data was read, `false` at EOF or on error.
- Purpose: enforce a fixed-size read buffer and guarantee memory usage does not grow with file size.

### `Tokenizer`
- `void tokenize(const string& chunk, string& leftover, vector<string>& tokens)`
- Token definition: contiguous sequence of alphanumeric characters (letters and digits). Tokenization is case-insensitive (characters converted to lowercase).
- Handles tokens that span buffer boundaries via the `leftover` parameter.
- Purpose: convert byte chunks into normalized tokens for counting.

### `VersionedIndexer`
- Stores `unordered_map<string, FrequencyMap<string,size_t>> versions` mapping version name → frequency map.
- `void buildIndex(const string& version, const string& path, size_t bufferKB)` builds index for a file.
- `size_t getWordCount(const string& version, const string& word) const` returns frequency for a given word in a version.
- `vector<pair<string,size_t>> getTopK(const string& version, size_t k) const` returns top-K frequent words.
- Purpose: orchestrates indexing and provides query data access. Also contains an overloaded `getWordCount(const string& version)` to demonstrate function overloading.

### `Query` (abstract base class) and derived classes
- `Query` declares `virtual void execute() = 0;` and a `virtual ~Query()` destructor.
- `WordQuery`, `DiffQuery`, and `TopKQuery` derive from `Query` and override `execute()` to implement specific query output logic.
- Purpose: runtime polymorphism and clear separation of query behaviors.

---

## 4. Command-Line Interface (CLI)

### Supported flags
- `--file <path>` — input file for single-version queries (`word`, `top`)
- `--file1 <path>`, `--file2 <path>` — input files for `diff`
- `--version <name>` — version name for single-version queries
- `--version1 <name>`, `--version2 <name>` — version names for `diff`
- `--buffer <kb>` — buffer size in KB (must be 256–1024)
- `--query <type>` — `word` | `diff` | `top`
- `--word <token>` — word for `word` and `diff` queries
- `--top <k>` — number of results for `top` query

### Example usage (Windows)
```
Final_Application.exe --file test_logs.txt --version v1 --buffer 512 --query word --word error
Final_Application.exe --file test_logs.txt --version v1 --buffer 512 --query top --top 10
Final_Application.exe --file1 test_logs.txt --version1 v1 --file2 verbose_logs.txt --version2 v2 --buffer 512 --query diff --word error
```

---

## 5. Testing and Validation

### Compile (Windows, MinGW or similar)
```
g++ -std=c++17 -O2 "241001_ShreyasAsthana.cpp" -o Final_Application
```

### Notes for testing
- Place `Final_Application.exe`, the `*.cpp` source, and dataset files (`test_logs.txt`, `verbose_logs.txt`) in the same directory.
- Example test sequence:
  1. `Final_Application.exe --file test_logs.txt --version v1 --buffer 512 --query top --top 10`
  2. `Final_Application.exe --file test_logs.txt --version v1 --buffer 512 --query word --word error`
  3. `Final_Application.exe --file1 test_logs.txt --version1 v1 --file2 verbose_logs.txt --version2 v2 --buffer 512 --query diff --word error`
- The program prints buffer size and execution time to help evaluate performance.
- If you get `g++ not recognized`, install MinGW-w64 or use WSL/Ubuntu terminal on Windows.

### Edge cases to verify
- Very long tokens spanning multiple buffers (tokenizer + leftover logic).
- Files where the last character is alphanumeric (final leftover should be counted).
- Very small and very large buffer values at the allowed bounds (256 KB and 1024 KB).
- Nonexistent files or invalid query parameters (throws descriptive runtime errors).

---

## 6. Performance Characteristics & Memory Use

- Memory usage is dominated by the in-memory frequency maps and the fixed read buffer. The buffer size is constant (user-controlled) and does not grow with file size.
- Worst-case memory growth occurs when the number of unique words increases (the `unordered_map` grows proportional to unique tokens). For highly diverse datasets this may use significant RAM, but that is inherent to any word-frequency approach.
- Increasing buffer size reduces system call overhead and may improve throughput on large files; it does not change asymptotic memory behavior relative to file size.

---

## 7. Limitations & Possible Improvements

### Limitations
- The `FrequencyMap` is in-memory and will consume memory proportional to the number of unique words; extremely large vocabularies may exhaust RAM.
- Tokenization treats only alphanumeric characters as part of words — domain-specific token rules (URLs, timestamps, UUIDs) might require adapted tokenization.
- Single-machine in-memory indexing; not distributed or persisted between invocations.

### Improvements
- Use on-disk or compact counting structures (e.g., disk-backed hash or sorted runs) for extremely large vocabularies.
- Add multithreaded reading and aggregation (careful with memory and thread-safety).
- Add an option to serialize version indexes to disk for reuse across runs.
- Use more efficient memory allocators or reserve `unordered_map` buckets when expected cardinality is known.

---

## 8. Files Delivered
- `241001_ShreyasAsthan.cpp` --> C++ source
- `241001_ShreyasAsthana.md` --> this README (markdown)
- `241001_ShreyasAsthana.pdf` --> PDF report (formatted version of this README)
- `241001_ShreyasAsthana.jpg` --> Screenshot of code working

---

