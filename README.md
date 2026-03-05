# Doubly Linked List Serialization (C++)

A high-performance implementation for serializing and deserializing a doubly linked list that includes "random" pointers.

## Key Features
- **Efficiency:** Linear time complexity $O(N)$ for both serialization and deserialization.
- **Data Integrity:** Includes a custom checksum (rolling hash) to detect file corruption during loading.
- **Robustness:** Handles edge cases like empty strings, special characters, and self-referencing random pointers.
- **Memory Safety:** Comprehensive cleanup to prevent memory leaks.

## Project Structure
- `ListNode.h`: Definition of the list node structure.
- `ListManager.h/cpp`: Logic for serialization, deserialization, and checksum.
- `main.cpp`: Test suite including edge cases and integrity checks.
- `CMakeLists.txt`: Build configuration.

## How to Build
1. `mkdir build && cd build`
2. `cmake .. -G "MinGW Makefiles"`
3. `cmake --build .`
4. `./solution.exe`
