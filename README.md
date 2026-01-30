# Get Next Line: Stateful Buffered I/O

![Language](https://img.shields.io/badge/Language-C-blue.svg)
![Standard](https://img.shields.io/badge/Standard-C99-green.svg)
![License](https://img.shields.io/badge/License-MIT-lightgrey.svg)

## 📖 Overview

**Get Next Line** is a C function that reads a file line by line from a file descriptor. While standard libraries in high-level languages provide this out-of-the-box, implementing it in C requires precise management of memory allocation and buffers.

From a **Systems Engineering** perspective, this project explores the concept of **Static Storage Duration**. The challenge lies in managing a variable-size buffer that must persist data between function calls without leaking memory, effectively creating a stateful reader for input streams.

This implementation allows for reading from multiple file descriptors simultaneously (Bonus) and handling arbitrary buffer sizes defined at compile time.

## 🛠 Technical Concepts

* **Static Variables:** Utilizing static memory to store "leftover" data from a `read()` call that hasn't yet been returned as a line.
* **File Descriptor Management:** Direct interaction with the kernel's file table via integer handles.
* **Buffer Management:** Handling data chunks of variable sizes (defined by `BUFFER_SIZE`) to optimize I/O calls.
* **Memory Safety:** Ensuring all dynamic allocations are freed correctly, even in error states or EOF.

## 📂 Content

The project contains the logic to handle the read buffer and the line extraction.

| File | Description |
| :--- | :--- |
| `get_next_line.c` | Core logic: managing the static buffer and reading loop. |
| `get_next_line_utils.c` | Helper functions for string manipulation (length, join, substring). |
| `get_next_line.h` | Header file with prototypes and the `BUFFER_SIZE` macro definition. |
| `*_bonus.c` | Extended functionality to handle multiple file descriptors simultaneously. |

## 🚀 Usage & Integration

The function prototype is:
```c
char *get_next_line(int fd);
```

### 1. Compilation

Since `get_next_line` depends on a defined buffer size, define it during compilation using the `-D` flag:

```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    main.c get_next_line.c get_next_line_utils.c -o gnl_program
```

### 2. Integration example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line); // Important: User is responsible for freeing the line
    }
    close(fd);
    return (0);
}
```
## 🌟 Bonus Features

The Bonus implementation adds support for **multiple file descriptors** simultaneously:

- **Multiple FDs:** Manages concurrent streams without losing reading state.
- **Implementation:** Static array of pointers indexed by FD (or linked list).
- **Use Case:** Reading stdin while parsing config files simultaneously.

**Compile with bonus:**
```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=1024 \
    main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o multi_fd_reader
```

## 👨‍💻 Author

**Sergi Juarez** *Systems Software Engineer | RISC-V & Kernel Enthusiast*

- **GitHub:** [imserez](https://github.com/imserez)
- **LinkedIn:** [sergijuarez](https://www.linkedin.com/in/sergijuarez)

---
*This project is part of the 42 Barcelona curriculum.*

