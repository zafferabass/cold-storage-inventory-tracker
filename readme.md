# Cold Storage Inventory & Order Tracker (C Programming)

A menu-driven console application built in C to manage incoming apple crate batches, monitor cold-storage stock levels, process client dispatch orders, and persist records across sessions using text file handling.

## Features
- **Batch Logging:** Records Batch ID, apple variety, grower/client name, and crate quantity using custom `struct` records.
- **Live Inventory Summary:** Displays all stored batches in formatted columns and computes total crates in storage.
- **Stock-Validated Dispatch:** Deducts dispatched crates by Batch ID while preventing negative stock or over-dispatch errors.
- **Persistent File Storage:** Automatically saves and reloads records via pipe-delimited formatting (`inventory.txt`).

## C Concepts Implemented
- Structures (`struct`) and arrays of structures
- Modular functions and pass-by-reference pointers (`int *count`)
- File I/O (`fopen`, `fscanf`, `fprintf`, `fclose`)
- Buffered string input handling (`%[^\n]` and `%[^|]`)

## How to Compile and Run
Open [OnlineGDB C Compiler](https://www.onlinegdb.com/online_c_compiler).
Paste the code from `tracker.c` into the editor and click **Run**.
Follow the on-screen menu to add batches, check inventory, or dispatch crates (records save automatically to `inventory.txt`).
