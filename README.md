# Memory File System (MEMFS)

An in-memory filesystem simulator written in C, inspired by Unix-like directory and file hierarchies.

## Project Overview

This project implements a simplified filesystem that exists entirely in memory. It simulates how files and directories are structured, created, and navigated in a Unix-like operating system, without interacting with the actual OS filesystem.

The goal of this project is educational: to understand core system-level concepts such as tree-based data structures, pointer relationships, and manual memory management in C. All directories and files are represented using dynamically allocated structures, and the filesystem state is lost once the program terminates.

## Features

- In-memory representation of files and folders
- Hierarchical directory structure with a single root
- Create directories (`mkdir`)
- Create files (`touch`)
- Navigate between directories (`cd`)
- List directory contents (`ls`)
- Support for parent-child relationships between folders
- Manual memory management using dynamic allocation

## Project Structure

The project is intentionally kept minimal and is organised into three core files, each with a well-defined responsibility:

- `main.c`  
  Acts as the entry point of the program. It is currently used to demonstrate and test filesystem operations such as creating directories, creating files, navigating the directory tree, and listing contents. No interactive shell is implemented at this stage.

- `fs.h`  
  Contains all core data structure definitions and function declarations related to the filesystem. This includes structures for files and folders, along with the public interface used by `main.c`.

- `fs.c`  
  Implements the filesystem logic declared in `fs.h`. All operations such as directory creation, file creation, navigation, and traversal are handled here, using dynamic memory allocation and pointer-based relationships.

## Core Data Structures

The filesystem is represented using pointer-based structures that model a tree hierarchy similar to a real Unix filesystem. Each directory can contain multiple subdirectories and files, and every node maintains a link to its parent to allow upward navigation.

At the core of the design are two primary structures:

- **Folder (Directory)**
  - Stores its name
  - Maintains a pointer to its parent directory
  - Holds a linked list of child folders
  - Holds a linked list of files present in the directory

- **File**
  - Stores its name
  - Maintains a pointer to the next file in the same directory

Directories and files within a folder are managed using linked lists. This choice allows dynamic growth without predefined limits and closely reflects how hierarchical relationships are maintained using pointers.

A dedicated root folder is created at program startup. All navigation begins from this root, and a `current` directory pointer is maintained to track the present working directory (similar to `cwd` in Unix systems). Operations such as `cd`, `mkdir`, and `touch` rely on updating or traversing this pointer structure.

Path traversal is performed step-by-step by walking through directory nodes rather than relying on string-based shortcuts. This design exposed common pitfalls in C, such as incorrect string termination checks and improper pointer comparisons, which were identified and fixed during development.

All memory for files and folders is allocated dynamically. No implicit cleanup is performed by the system, reinforcing the importance of explicit memory management and careful pointer handling throughout the codebase.

## Supported Operations

This project does not implement a shell or command parser. Instead, filesystem operations are exposed as C functions that are invoked directly from the code (currently from `main.c`). These operations are conceptually similar to common Unix commands, but they operate through function calls and pointer manipulation rather than textual command input.

Each operation typically receives a pointer to the current directory and, where required, a name or path string.

The supported operations include:

- **Directory Creation (`mkdirFolder`)**  
  Creates a new directory under the specified current folder. The directory is linked into the parent’s list of subdirectories.

- **File Creation (`createFile`)**  
  Creates a file within the current directory and links it into the directory’s file list.

- **Directory Navigation (`cd`)**  
  Changes the current working directory by traversing the directory tree using the provided path. Navigation is performed by walking folder nodes rather than relying on string shortcuts.

- **Listing Contents (`ls`)**  
  Lists all subdirectories and files present in the given directory by traversing the corresponding linked lists.

These operations are designed to reflect how a filesystem might be manipulated internally by an operating system or library, rather than how a user would interact with it through a shell. An interactive command-line interface may be added in future versions.

## How to Build and Run

This project is written in standard C and does not rely on any external libraries beyond the C standard library.

### Build

Use `gcc` (or any compatible C compiler) to compile the source files:

```bash
gcc main.c fs.c -o memfs
```

### Run

After successful compilation, run the executable:

```bash
./memfs
```



## Design Decisions

Several deliberate design choices were made to keep the project focused on learning core system-level concepts rather than building a feature-heavy application.

- **In-memory only filesystem**  
  The filesystem exists entirely in memory. This avoids OS-level complexity and keeps the focus on data structures, pointer relationships, and traversal logic.

- **Tree-based directory structure**  
  Directories are organised as a tree with a single root node. Each folder maintains explicit links to its parent and children, enabling both upward and downward traversal without relying on global state.

- **Linked lists for files and subdirectories**  
  Files and subdirectories within a folder are stored using linked lists. This allows dynamic growth without predefined limits and reinforces manual memory management concepts.

- **Function-call based interface instead of a shell**  
  Filesystem operations are exposed as C functions rather than textual commands. This mirrors how internal filesystem APIs operate and keeps the implementation closer to system-level logic.

- **Explicit current directory tracking**  
  A pointer to the current working directory is maintained and passed across operations. This avoids hidden state and makes directory navigation logic explicit and debuggable.

- **Minimal abstraction**  
  The project avoids excessive abstraction layers. Most logic is implemented directly using pointers and structures to make behavior transparent and easier to reason about during debugging.

## Limitations

This project is intentionally limited in scope and does not aim to replicate a full operating system filesystem.

- No persistent storage; all data is lost when the program terminates
- No interactive shell or command parser
- No file contents or read/write operations
- No permissions, ownership, or metadata handling
- No concurrency or multi-process support
- No direct interaction with the host operating system’s filesystem

## Future Improvements

The current implementation establishes a solid foundation for a filesystem simulator. Possible future extensions include:

- Adding an interactive shell to accept user input and parse commands
- Supporting absolute and relative path normalization
- Implementing file contents with read and write operations
- Introducing persistent storage by serializing the filesystem state
- Improving error handling and validation for invalid paths and operations
- Adding recursive deletion of directories and files

## Learning Outcomes

Through this project, the following concepts and skills were explored and reinforced:

- Designing and implementing tree-based data structures in C
- Managing complex pointer relationships between parent and child nodes
- Manual dynamic memory allocation and deallocation
- Debugging segmentation faults and pointer-related logic errors
- Implementing filesystem-like traversal without relying on OS abstractions
- Translating high-level filesystem concepts into low-level C code

## License

This project is developed for learning and educational purposes. It is not intended for production use.

You are free to study, modify, and experiment with the code for personal or academic learning.
