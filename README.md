# Inverted Search Engine in C

A menu-driven **inverted index** implemented in C using a 26-bucket hash table and linked lists. It reads words from multiple text files and builds an index that answers a simple but useful question:

> **Given a word, which input files contain it, and how many times does it occur in each file?**

Instead of opening every file again for every search, the program builds the index once and uses it to look up words.

---

## Table of Contents

- [What is an Inverted Index?](#what-is-an-inverted-index)
- [Features](#features)
- [How the Data Is Stored](#how-the-data-is-stored)
- [System Architecture](#system-architecture)
- [Algorithms and Program Flow](#algorithms-and-program-flow)
- [Operations Explained](#operations-explained)
- [Backup File Format](#backup-file-format)
- [Project Structure](#project-structure)
- [Build and Run](#build-and-run)
- [Example Session](#example-session)
- [Implementation Details and Constraints](#implementation-details-and-constraints)

---

## What is an Inverted Index?

A normal file-oriented approach starts with a file and asks which words are inside it. An **inverted index** reverses that relationship: it starts with a word and stores the files in which that word appears.

Suppose the input files contain:

**file1.txt**
```text
apple mango apple
```

**file2.txt**
```text
mango orange apple
```

The index stores the information like this:

| Word | Files containing the word | Frequency |
|---|---|---:|
| apple | file1.txt, file2.txt | 2, 1 |
| mango | file1.txt, file2.txt | 1, 1 |
| orange | file2.txt | 1 |

So searching for `apple` returns both files and their individual occurrence counts.

---

## Features

- **Create Database** – Read multiple `.txt` files and construct the inverted index.
- **Display Database** – Display every indexed word, the number of files containing it, and its per-file frequency.
- **Search Word** – Find a word directly through its hash bucket and display matching files and frequencies.
- **Save Database** – Serialize the current index and source-file list into a text backup.
- **Update Database** – Reconstruct the in-memory index from a backup created by this program.
- **Add Files** – Validate and index additional text files without intentionally rebuilding the existing files.
- **Input Validation** – Check extensions, file accessibility, empty files, duplicate names, and filename length.
- **Collision Handling** – Resolve words mapped to the same bucket through a linked list.

---

## How the Data Is Stored

The database uses **four connected data structures**.

### 1. Hash table – 26 buckets

The top-level structure is an array of 26 entries, one for each bucket index from `0` to `25`.

For each word, the bucket is calculated using its first character:

```c
index = (unsigned char)word[0] % 26;
```

This is a simple hashing strategy, not a conventional alphabet-to-index mapping. Different starting characters can map to the same bucket, so collisions are expected and handled using a linked list.

### 2. Main linked list – unique words

Each hash bucket points to a linked list of unique words assigned to that bucket.

Each `main_node` stores:
- `word` – the indexed word.
- `file_count` – number of distinct files containing that word.
- `sub_link` – head of the file/frequency list for that word.
- `main_link` – next word in the same hash bucket.

### 3. Sub linked list – file-wise frequency

Every word node points to a second linked list. Each `sub_node` stores:
- `file_name` – a file in which the word occurs.
- `word_count` – number of occurrences of that word in that file.
- `link` – next file record for the same word.

A word gets **one sub-node per file**, not one node per occurrence. When the word appears again in the same file, its existing `word_count` is incremented.

### 4. File linked list – source-file tracking

The `files` list stores the names of the input files used by the database. It is used while adding files and when saving/restoring the database.

### Data-structure relationship

```mermaid
flowchart TD
    H["Hash table: 26 buckets"]
    H --> B0["Bucket 0"]
    H --> B1["Bucket 1"]
    H --> B2["Bucket ..."]
    B0 --> W1["main_node: word"]
    W1 --> W2["main_node: next word"]
    W1 --> S1["sub_node: file1.txt, count"]
    S1 --> S2["sub_node: file2.txt, count"]
    B1 --> W3["main_node: another word"]
    W3 --> S3["sub_node: file3.txt, count"]
    F["File list"] --> F1["file1.txt"]
    F1 --> F2["file2.txt"]
    F2 --> F3["file3.txt"]
```

The diagram is conceptual: each bucket can contain zero or more word nodes, and each word node can contain zero or more file-frequency nodes.

---

## System Architecture

The implementation is split into three C source files and one shared header.

```mermaid
flowchart TB
    U["User"]
    M["main.c - Menu and operation control"]
    H["main.h - Structures, macros and declarations"]
    V["validation.c - File validation and node insertion"]
    O["operations.c - Indexing, display, search and persistence"]
    D[("In-memory inverted index")]
    T[("Input text files / backup file")]

    U --> M
    M -. uses .-> H
    V -. uses .-> H
    O -. uses .-> H
    M --> V
    M --> O
    V --> T
    O <--> T
    O <--> D
    V --> D
```

### Main menu

```text
1. Create DATABASE
2. Display Database
3. Update DATABASE
4. Search
5. Save Database
6. Add Files
7. Exit
```

The menu is controlled by `main.c`. It initializes all 26 hash buckets, accepts a menu choice, checks whether a database is available, and invokes the corresponding operation.

---

## Algorithms and Program Flow

### 1. Create database

For every validated input file:

1. Open the file in read mode.
2. Read whitespace-separated tokens using `fscanf()`.
3. Calculate the hash bucket from the first character.
4. Traverse that bucket's main linked list to check whether the word already exists.
5. If the word exists, traverse its sub-list:
   - If the current filename already exists, increment its frequency.
   - Otherwise, create a new sub-node for this file and increment the word's distinct-file count.
6. If the word does not exist, create a main node and its first sub-node.
7. Close the file and continue with the next input file.

```mermaid
flowchart TD
    A([Start]) --> B["Take next input file"]
    B --> C["Open file"]
    C --> D["Read next word token"]
    D --> E{"Token read?"}
    E -- No --> F["Close file"]
    F --> G{"More input files?"}
    G -- Yes --> B
    G -- No --> Z([Database created])
    E -- Yes --> H["Calculate bucket = first character % 26"]
    H --> I["Search main linked list"]
    I --> J{"Word exists?"}
    J -- No --> K["Create main node"]
    K --> L["Create first sub-node for current file"]
    L --> D
    J -- Yes --> M["Search word's sub-list for current file"]
    M --> N{"File entry exists?"}
    N -- Yes --> O["Increment word_count"]
    O --> D
    N -- No --> P["Create sub-node; increment file_count"]
    P --> D
```

### 2. Search a word

Searching does not scan the original text files.

1. Calculate the target word's bucket using the same hash function.
2. Traverse only that bucket's main linked list.
3. Compare each stored word using `strcmp()`.
4. If a match is found, traverse its sub-list and print each filename and frequency.
5. If no match is found, return failure.

```mermaid
flowchart TD
    A([Search starts]) --> B["Read search word"]
    B --> C["Calculate hash bucket"]
    C --> D["Traverse bucket's word list"]
    D --> E{"Exact word match?"}
    E -- No --> F{"More word nodes?"}
    F -- Yes --> D
    F -- No --> G["Report word not found"]
    E -- Yes --> H["Traverse matching word's sub-list"]
    H --> I["Print filename and occurrence count"]
    I --> J{"More file nodes?"}
    J -- Yes --> H
    J -- No --> K([Search complete])
```

### 3. Add files

The add operation reuses the existing database:

1. Keep a pointer to the old file-list head.
2. Validate the newly entered filenames. Valid new nodes are inserted at the head of the file list.
3. Temporarily disconnect the newly added list from the old list.
4. Call the database-creation routine on only the new files.
5. Reconnect the new list to the old list.

Because the indexing routine checks whether a word and filename pair already exists, words from new files update the existing index rather than replacing it.

### 4. Save and update

**Save** traverses all buckets, words, and file-frequency nodes and writes them to a backup file. It then writes the source-file list.

**Update** reads that backup, validates its structure and values, and rebuilds the linked lists in memory. The backup must follow the format generated by this program.

---

## Operations Explained

| Operation | Function | Responsibility |
|---|---|---|
| Create database | `create_database()` | Read source files and build/update the index |
| Display database | `display_database()` | Traverse all buckets and print indexed records |
| Search | `search_word()` | Locate a word and print its file-wise frequencies |
| Save | `save_database()` | Write the index and source-file list to a backup |
| Update | `update_database()` | Reconstruct the index from a backup |
| Add files | `add_files()` | Validate new files and index only those files |
| Validate input | `validateInput()` | Validate and store source filenames |
| Validate extension | `has_txt_extension()` | Check for a `.txt` extension (case-insensitive) |
| Insert word node | `insert_main()` | Allocate and link a main word node |
| Insert file node | `insert_sub()` | Allocate and link a file-frequency node |

### Source-file responsibilities

- **`main.c`** – Initializes the hash table, displays the menu, and controls the application state.
- **`main.h`** – Defines structures, status macros, and function prototypes.
- **`validation.c`** – Validates filenames and provides linked-list insertion helpers.
- **`operations.c`** – Implements database creation, display, search, save, update, and add operations.

---

## Backup File Format

The backup is a text serialization of the database. It contains bucket sections followed by a source-file section.

### Bucket section

```text
#<bucket_index>;<number_of_words_in_bucket>
<word>;<number_of_files>;<filename>;<frequency>;...
#
```

Each word record contains its word, the number of files containing it, and one filename/frequency pair for each of those files.

### Source-file section

```text
#FILES;<number_of_source_files>
file1.txt
file2.txt
...
```

### Illustrative example

```text
#9;2
apple;2;file1.txt;2;file2.txt;1;
#
#FILES;2
file1.txt
file2.txt
```

This is an illustrative format example, not a guaranteed dump from a particular run. The bucket number shown must match the program's hash calculation for the word.

**Important:** Use a backup produced by this application. The update routine expects this delimiter-based structure and validates bucket indices, word counts, file counts, and word-to-bucket consistency.

---

## Project Structure

```text
Inverted-Search/
├── main.c          # Menu-driven application and control flow
├── main.h          # Structures, macros and function declarations
├── operations.c    # Core inverted-index operations
├── validation.c    # Input validation and linked-list insertion
├── Makefile        # Compilation rules
├── *.txt           # User-provided input and backup text files
└── README.md       # Project documentation
```

> Object files (`.o`) and executables are build artifacts; they are not required source files.

---

## Build and Run

### Requirements

- GCC compiler
- Make (optional)
- Linux, macOS, or Windows with a C toolchain

### Option 1: Build with Make

From the project directory:

```bash
make
```

The provided Makefile compiles the source files and produces `a.out`.

Run it:

```bash
./a.out
```

### Option 2: Compile directly with GCC

```bash
gcc main.c operations.c validation.c -o inverted_search
```

Run:

```bash
./inverted_search
```

On Windows, run the generated executable from Command Prompt or PowerShell (for example, `a.exe` if that is the output name).

---

## Example Session

Assume the current directory contains `file1.txt` and `file2.txt`.

```text
Select your choice among following options:
1. Create DATABASE
2. Display Database
3. Update DATABASE
4. Search
5. Save Database
6. Add Files
7. Exit

Enter your choice: 1
Enter file names separated by spaces: file1.txt file2.txt
File added successfully: file1.txt
File added successfully: file2.txt
Successful: Creation of DATABASE

Enter your choice: 4
Enter the word you want to search: apple
Word apple is present in 2 file/s
In file: file1.txt 2 time/s
In file: file2.txt 1 time/s
```

The exact output and ordering depend on the input files and linked-list insertion order.

---

## Implementation Details and Constraints

- **Language:** C
- **Index size:** 26 hash buckets.
- **Hash function:** `(unsigned char)word[0] % 26`.
- **Tokenization:** Words are read as whitespace-separated tokens. Punctuation is not stripped; for example, `apple` and `apple,` are different tokens.
- **Case sensitivity:** Comparisons use `strcmp()`; `Apple` and `apple` are different words.
- **Token length:** Input tokens are read into 100-byte buffers with a maximum of 99 characters per token.
- **File extension:** The validator accepts `.txt` in a case-insensitive way.
- **Duplicate input files:** Duplicate filenames are rejected by the input validator.
- **Database lifecycle:** The menu allows database creation once, or restoration once before creation. Update is not offered after a database has been created.
- **Save filename:** If the entered save filename does not end in `.txt`, the implementation writes to `backup.txt`.
- **Input location:** Input and backup paths are interpreted relative to the program's current working directory unless a path is supplied.
- **Frequency meaning:** `file_count` is the number of distinct files containing a word; `word_count` in a sub-node is the number of occurrences in that particular file.

### Complexity

Let:
- (T) = total number of word tokens read during database creation.
- (W_b) = number of unique words in the selected bucket.
- (F_w) = number of files containing a particular word.
- (W) = total number of unique words across the database.

| Operation | Time complexity | Why |
|---|---|---|
| Create database | Depends on bucket and sub-list traversal; worst case can approach (O(T(W_b + F_w))) per token | Each token may scan a bucket's word list and a matching word's file list |
| Search | (O(W_b + F_w)) | Find the word in its bucket, then print its file records |
| Display | (O(26 + W + \sum F_w)) | Visits every stored word and every file record |
| Save | (O(26 + W + \sum F_w + F)) | Serializes all index records and (F) source filenames |
| Update | (O(W + \sum F_w + F)) | Recreates all word nodes, file nodes, and source-file entries |

The hash table narrows a search to one bucket, but the linked-list collision strategy means lookup is not guaranteed (O(1)). Performance depends on how evenly words are distributed across the 26 buckets.

---

## Author

Developed as a **Data Structures and Algorithms project in C**, demonstrating hash tables, singly linked lists, file handling, input validation, and database persistence.
