*This project has been created as part of the 42 curriculum by yyuskiv.*

## Description

Get Next Line (GNL) is a project that implements a function to read a line from a file descriptor. The primary goal is to understand and implement static variables in C, manage memory efficiently, and handle file I/O operations. This function reads from a file descriptor one line at a time, making it useful for parsing files or reading from standard input without loading the entire file into memory.

The project consists of two parts:
- **Mandatory**: A basic implementation that reads from a single file descriptor
- **Bonus**: An enhanced version that can handle multiple file descriptors simultaneously using an array of static variables

## Instructions

### Compilation

The project can be compiled with or without specifying a buffer size. The buffer size determines how many bytes are read from the file descriptor in each `read()` call.

#### Mandatory Part

```bash
# Compile with default buffer size (42)
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl

# Compile with custom buffer size
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c -o gnl

# Using the Makefile
make                    # Creates get_next_line.a archive
make BUFFER_SIZE=100    # Creates archive with custom buffer size
```

#### Bonus Part

```bash
# Compile bonus version
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus

# Using the Makefile
make bonus
```

### Usage

```c
#include "get_next_line.h"
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h> 

int	main(void)
{
	int		fd;
	char	*string;

	string = NULL;
	fd = open("./", O_RDONLY);
	if (fd < 0)
	{
		printf("Error opening file\n");
		return (1);
	}
	string = get_next_line(fd);
	while (string != NULL)
	{
		printf("%s", string);
		free(string);
		string = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl

```c
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd1 = open("./test.txt", O_RDONLY);
    int fd2 = open("./test_empty_lines.txt", O_RDONLY);
    char *line;

    line = get_next_line(fd1);
    printf("%s", line);
    free(line);

    line = get_next_line(fd2);
    printf("%s", line);
    free(line);


    line = get_next_line(fd1);
    printf("%s", line);
    free(line);


    line = get_next_line(fd2);
    printf("%s", line);
    free(line);

    close(fd1);
    close(fd2);
    return (0);
}
```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o bonus
./bonus

```c
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd1 = open("./test.txt", O_RDONLY);
    int fd2 = open("./test_empty_lines.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd1)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    while ((line = get_next_line(fd2)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd1);
    close(fd2);
    return (0);
}
```
### Testing

Create a test file (`test.txt`) with some content:
```
Hello World!
This is line 2
And this is line 3
```

Then run your compiled program:
```bash
./gnl
```

To test with different buffer sizes:
```bash
# Test with very small buffer (edge case)
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c -o gnl && ./gnl

# Test with large buffer
cc -Wall -Wextra -Werror -D BUFFER_SIZE=10000 get_next_line.c get_next_line_utils.c main.c -o gnl && ./gnl

valgrind for leaks
```

## Algorithm Explanation and Justification

### Core Design: Static Variable as Persistent Buffer

The algorithm utilizes a **static variable** (`stash`) to maintain reading state between function calls. This is the key innovation that allows the function to read a file line by line without losing data between calls.

### Algorithm Steps

1. **Read and Accumulate** (`ft_read_to_stash`)
   - Read from the file descriptor in chunks of `BUFFER_SIZE` bytes
   - Append each chunk to the static `stash` variable
   - Continue reading until a newline character (`\n`) is found or EOF is reached
   - This ensures we have at least one complete line (or all remaining data) in the stash

2. **Extract Line** (`ft_extract_line`)
   - Locate the first newline character in the stash
   - Extract everything from the beginning up to and including the newline
   - If no newline exists, extract all remaining data (end of file case)
   - Return this as the current line

3. **Update Stash** (`ft_update_stash`)
   - Remove the returned line from the stash
   - Keep any remaining data after the newline for the next call
   - If the stash becomes empty, free it and return NULL
   - This preserves unprocessed data between function calls

### Why This Approach?

**Memory Efficiency**: The function reads only as much as needed to return one line at a time. It doesn't load the entire file into memory, making it suitable for large files or continuous streams.

**Simplicity**: Using a static variable eliminates the need for the caller to manage reading state. The function is self-contained and maintains its own context.

**Performance**: By storing leftover data in the stash, we minimize redundant I/O operations. Data read in one call that belongs to the next line is preserved efficiently.

### Bonus: Multiple File Descriptors

The bonus implementation uses an **array of static variables** indexed by file descriptor:

```c
static char *stash[MAX_FD];
```

This allows the function to maintain independent reading states for up to `MAX_FD` (1024) file descriptors simultaneously. Each file descriptor has its own stash, so reading from `fd 3`, then `fd 5`, then back to `fd 3` works seamlessly without data corruption.

### Edge Cases Handled

- **Buffer Size = 1**: Works correctly by reading one byte at a time
- **Very Large Buffer**: Efficient, reads in larger chunks
- **No Newline at EOF**: Returns the final line without a trailing newline
- **Empty Lines**: Correctly returns lines with only a newline character
- **Read Errors**: Returns NULL and frees allocated memory
- **Invalid File Descriptors**: Validated before processing

### Potential Issues and Considerations

**Undefined Behavior Cases** (as per subject requirements):
- File modified during reading (after last call, before EOF)
- Binary files (implementation provides basic handling)

**Memory Management**: All allocated memory is properly freed. The static variable persists between calls but is freed when reading is complete or an error occurs.

## Resources

### Documentation & References
- [Man pages](https://man7.org/): `read(2)`, `malloc(3)`, `free(3)`
- [C Static Variables](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File I/O in C](https://www.gnu.org/software/libc/manual/html_node/I_002fO-on-Streams.html)

### Tutorials & Articles
- [Understanding Static Variables in C](https://www.tutorialspoint.com/cprogramming/c_storage_classes.htm)
- [File Descriptors Explained](https://www.bottomupcs.com/file_descriptors.xhtml)

### 42 Community Resources
- Peer discussions on memory management in GNL
https://www.youtube.com/watch?v=jT9N8gY36Os

### AI Usage

AI (Claude) was used for the following tasks:

1. **Code Review**: Analyzing the implementation for potential bugs, memory leaks, and edge cases
2. **Algorithm Explanation**: Helping articulate the logic and design decisions clearly
3. **README Creation**: Structuring and writing this comprehensive documentation
4. **Testing Strategies**: Suggesting various buffer sizes and edge cases to test

**Parts completed without AI**: The entire implementation of `get_next_line.c`, `get_next_line_utils.c`, and their bonus versions were written independently as part of the learning process.

## Project Structure

```
get_next_line/
├── README.md
├── Makefile
├── get_next_line.c              # Mandatory: main function
├── get_next_line.h              # Mandatory: header file
├── get_next_line_utils.c        # Mandatory: helper functions
├── get_next_line_bonus.c        # Bonus: multi-fd support
├── get_next_line_bonus.h        # Bonus: header file
├── get_next_line_utils_bonus.c  # Bonus: helper functions
└── main.c                       # Test file (not submitted)
```

## Key Features

### Mandatory Part
✅ Reads one line at a time from a file descriptor  
✅ Returns line including the terminating `\n` (except at EOF without newline)  
✅ Returns `NULL` when nothing left to read or on error  
✅ Uses a single static variable  
✅ Works with any buffer size (1 to 10000000+)  
✅ Proper memory management (no leaks)  

### Bonus Part
✅ Manages multiple file descriptors simultaneously  
✅ Uses only one static variable (array)  
✅ Maintains independent state for up to 1024 file descriptors  
✅ Can interleave reads from different FDs without data loss  

## Author

Created by yyuskiv as part of the 42 curriculum.

## License

This project is part of the 42 school curriculum and follows their academic policies.