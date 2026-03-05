# GET_NEXT_LINE()

## Project Description

A full implementation of a line-by-line file reader designed to mimic the behavior of POSIX line retrieval.
`get_next_line()` returns one line at a time from a file descriptor, preserving any unread data using an internal stash.

The project includes:
* A **mandatory** version that reads from a single file descriptor.
* A **extra version** supporting **multiple file descriptors simultaneously** using a lightweight linked-list structure.

The function works with any valid file descriptor (regular files, stdin, pipes, sockets, etc.).

## Installation

```bash
git clone https://github.com/SirBooligan/get_next_line
cd get_next_line
make          # mandatory version → get_next_line.a
make extra    # extra version    → get_next_line_extra.a
```

To use in your project:
```bash
# include the header
#include "get_next_line.h"

# compile against the archive
cc -Wall -Wextra -Werror main.c get_next_line.a
```

## Algorithm (Buffered Line Extraction)

The internal workflow of `get_next_line()` consists of **three core stages**:

**1. Reading in Chunks**

Data is read from the file descriptor using:
```c
read(fd, buffer, BUFFER_SIZE);
```
Reading continues **until** either:
* A newline is found, or
* EOF is reached

Each chunk is appended to a **stash** (dynamic string) that preserves partial lines between calls.

**2. Line Extraction**

Once a newline exists inside the stash, the function:
* Allocates a new string sized exactly for the next line.
* Copies characters up to and including the first `\n`.
* Returns this line to the caller.

The stash is untouched until after extraction.

**3. Stash Cleanup**

After returning a line, the remaining unread data is shifted into a new stash:
```
stash:     "Hello\nWorld\n"
line:      "Hello\n"
new stash: "World\n"
```

## Data Structure (The FD Linked List – Extra Only)

The extra version uses a small struct to track each FD independently:

```c
typedef struct s_fdnode
{
    int              fd;
    char             *stash;
    struct s_fdnode  *next;
}   t_fdnode;
```

Each FD gets:
* Its own stash buffer
* A node in a linked list
* Full isolation (simultaneous reading with no interference)

This mirrors real-world systems where multiple files, pipes, or sockets may be consumed concurrently.

Nodes are freed automatically when their FD reaches EOF or encounters a read error, so no memory is leaked across calls.

## Design Notes

**Utils duplication:** `get_next_line_utils.c` and `get_next_line_utils_extra.c` are intentionally separate.

## Resources
* `man 2 read`
* `man 3 malloc` / `man free`
* A variety of technical discussions on buffered I/O, file descriptors, and memory management
