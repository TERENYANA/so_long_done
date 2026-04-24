*This project has been created as part of the 42 curriculum by yyuskiv.*

## Description

printf is a custom implementation of the standard C library function `printf()`. This project recreates the core functionality of printf from libc, handling various format specifiers and conversion types, while gaining a deep understanding of variadic functions, output formatting, and low-level string manipulation in C.

**Project Goal**: Write a library containing `printf()` that mimics the original printf() behavior.

### Subject Requirements Summary

| Requirement | Specification |
|------------|---------------|
| **Program Name** | `libftprintf.a` |
| **Files to Submit** | Makefile, *.h, */*.h, *.c, */*.c |
| **Makefile Rules** | NAME, all, clean, fclean, re |
| **External Functions** | malloc, free, write, va_start, va_arg, va_copy, va_end |
| **Libft** | Authorized |
| **Library Creation** | Use `ar` command (libtool forbidden) |
| **Header File** | `printf.h` (must contain printf prototype) |
| **Prototype** | `int printf(const char *, ...);` |

**Key Requirements**:
- **No buffer management** implementation (unlike the original printf)
- **Mandatory conversions**: `c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%%`
- **Bonus features**: Flags (`-`, `0`, `.`, `#`, `+`, space) and field minimum width
- Output must match the original printf() behavior
- Library (`libftprintf.a`) must be created at the root of the repository

This implementation provides a robust, norm-compliant printf alternative that can be integrated into other 42 projects.

README.md

## Instructions

### Compilation

The project uses a Makefile with the following **required** targets as per the subject:

```bash
# Compile the mandatory version (creates libftprintf.a)
make

# Compile the bonus version (creates libftprintf.a with bonus features)
make bonus

# Clean object files
make clean

# Clean everything (objects and library)
make fclean

# Recompile from scratch
make re
```

**Output**: All compilation targets create `libftprintf.a` at the root of the repository.

### External Functions Used

As authorized by the subject, this project uses the following external functions:

- `malloc` - Dynamic memory allocation (if needed by libft)
- `free` - Memory deallocation (if needed by libft)
- `write` - System call to write to file descriptors
- `va_start` - Initialize variable argument list
- `va_arg` - Retrieve next argument from variable argument list
- `va_copy` - Copy variable argument list
- `va_end` - Clean up variable argument list

**Note**: The use of libft is authorized. This implementation uses minimal external functions, primarily relying on custom implementations.

### Installation

1. Clone the repository:
```bash
git clone <repository-url>
cd printf
```

2. Compile the library (creates `libftprintf.a`):
```bash
make        # For mandatory version
make bonus  # For bonus version (includes all features)
```

**Important**: The library is created using the `ar` command (as required by the subject). The use of `libtool` is forbidden.

3. Include in your project:
```c
#include "printf.h"
```

4. Compile your program with the library:
```bash
cc your_program.c -L. -lftprintf -o your_program
```

### Usage Examples

```c
#include "printf.h"
#include <limits.h>

void test_section(const char *name)
{
	printf("\n=== %s ===\n", name);
}

```
make fclean && make bonus && cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test && ./test

## Features

### Mandatory Conversions

As per the subject requirements, the mandatory implementation handles the following conversions:

| Conversion | Description | Example |
|-----------|-------------|---------|
| `%c` | Prints a single character | `printf("%c", 'A')` → `A` |
| `%s` | Prints a string (as defined by common C convention) | `printf("%s", "test")` → `test` |
| `%p` | The void * pointer argument in hexadecimal format | `printf("%p", ptr)` → `0x7fff5fbff8a0` |
| `%d` | Prints a decimal (base 10) number | `printf("%d", -42)` → `-42` |
| `%i` | Prints an integer in base 10 | `printf("%i", 42)` → `42` |
| `%u` | Prints an unsigned decimal (base 10) number | `printf("%u", 42)` → `42` |
| `%x` | Prints a number in hexadecimal (base 16) lowercase | `printf("%x", 255)` → `ff` |
| `%X` | Prints a number in hexadecimal (base 16) uppercase | `printf("%X", 255)` → `FF` |
| `%%` | Prints a percent sign | `printf("%%")` → `%` |

**Important**: The mandatory part does NOT implement buffer management (unlike the original printf).

### Bonus Features

The bonus implementation manages the following flags and features:

**Flag Set 1**: `-`, `0`, `.` (period) and field minimum width
- `-` : Left-justify within the given field width
- `0` : Zero-padding (when no `-` flag and no precision for numbers)
- `.` : Precision specification
- Width: Minimum field width (can be specified as number or `*`)

**Flag Set 2**: `#`, `+`, ` ` (space)
- `#` : Alternate form (adds `0x`/`0X` prefix for hex)
- `+` : Always show sign for signed conversions
- ` ` : Space before positive numbers (if no `+`)

| Example | Output | Explanation |
|---------|--------|-------------|
| `printf("%-5d", 42)` | `42   ` | Left-justified in width 5 |
| `printf("%05d", 42)` | `00042` | Zero-padded to width 5 |
| `printf("%.3d", 42)` | `042` | Precision 3 |
| `printf("%#x", 42)` | `0x2a` | Alternate form for hex |
| `printf("%+d", 42)` | `+42` | Force sign display |
| `printf("% d", 42)` | ` 42` | Space for positive numbers |
| `printf("%*d", 5, 42)` | `   42` | Dynamic width via `*` |
| `printf("%.*d", 3, 42)` | `042` | Dynamic precision via `*` |

**Flag Combination Rules** (as per printf standard):
- `-` overrides `0` (left-justify takes precedence)
- Precision (`.`) overrides `0` for numeric types
- `+` overrides ` ` (space) for sign display
- All flags can be combined: `printf("%#-10.5x", 42)` → `0x0002a   `

### Bonus Part Implementation

**This implementation includes BOTH bonus requirements:**

1. ✅ **Bonus 1**: Manage any combination of the following flags: `-`, `0`, `.` and field minimum width under all conversions
2. ✅ **Bonus 2**: Manage all the following flags: `#`, `+`, ` ` (space)

All bonus flags work with all applicable conversions (`c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%%`), with proper precedence rules and flag interactions as per the printf standard.

## Algorithm and Data Structure

### Algorithm Choice

The implementation uses a **state machine parsing approach** for format string processing:

1. **Linear Scan**: Iterates through the format string character by character
2. **State Detection**: When `%` is encountered, enters format parsing mode
3. **Sequential Parsing**: Processes flags → width → precision → specifier in order
4. **Handler Dispatch**: Calls appropriate formatting function based on specifier

### Data Structure

The core data structure is the `t_flags` struct:

```c
typedef struct s_flags
{
    int     minus;      // Left-justify flag (-)
    int     zero;       // Zero-padding flag (0)
    int     width;      // Minimum field width
    int     precision;  // Precision value (-1 if not specified)
    int     hash;       // Alternate form flag (#)
    int     plus;       // Force sign flag (+)
    int     space;      // Space before positive numbers
    char    specifier;  // Format specifier (c, s, d, etc.)
}           t_flags;
```

**Design Rationale:**

1. **Flat Structure**: All flags in one struct for easy passing to functions
2. **Integer Flags**: Boolean flags as ints (0/1) for simplicity and C89 compatibility
3. **Precision Sentinel**: Uses -1 to distinguish "no precision" from "precision 0"
4. **Specifier Storage**: Stores the conversion character for handler dispatch

**Memory Efficiency:**
- Stack-allocated (no dynamic memory)
- Small footprint (~32 bytes on 64-bit systems)
- Reinitialized for each format specifier

### Parsing Flow

```
Format String: "Value: %#-10.5x"
               ↓
1. Detect '%' → Enter parsing mode
               ↓
2. Parse flags → hash=1, minus=1
               ↓
3. Parse width → width=10
               ↓
4. Parse precision → precision=5
               ↓
5. Parse specifier → specifier='x'
               ↓
6. Apply flag precedence rules
               ↓
7. Call print_unsigned_bonus() with populated t_flags
               ↓
8. Format and output: "0x0001a   "
```

### Key Implementation Decisions

1. **Separate Mandatory/Bonus**: 
   - Mandatory: Simpler implementation without flags
   - Bonus: Full formatting with `t_flags` structure
   - Allows clean separation and easier testing

2. **Base Conversion Function**:
   - `ft_putnbr_base_fd()` handles all numeric conversions
   - Recursive approach for clarity
   - Single function for decimal, hex, octal support

3. **Width/Precision Handling**:
   - Pre-calculate total output length
   - Determine padding requirements
   - Apply padding in correct order (sign → prefix → zeros → number)

4. **Null Pointer Handling**:
   - Strings: Display "(null)"
   - Pointers: Display "(nil)" (bonus) or "0x0" (mandatory)
   - Matches standard printf behavior

## Project Structure

```
printf/
├── printf.h                    # Header file with function prototypes
├── printf.c                    # Mandatory printf implementation
├── printf_args.c               # Mandatory format handlers (c, s, p, d, u)
├── printf_args2.c              # Mandatory format handlers (x, X, %)
├── printf_utils.c              # Utility functions (strlen, putchar, etc.)
├── printf_bonus.c              # Bonus printf with flag parsing
├── printf_bonus_parse.c        # Flag, width, precision parsing
├── printf_bonus_utils.c        # Bonus utility functions
├── printf_bonus_utils2.c       # Additional bonus utilities
├── printf_bonus_numbers.c      # Bonus number formatting (d, i, u, x, X)
├── printf_bonus_print.c        # Bonus char/string formatting
├── printf_bonus_print2.c       # Bonus pointer formatting
├── Makefile                       # Compilation rules
└── README.md                      # This file
```

## Technical Choices

### What is NOT Implemented

As per the subject requirements:
- **Buffer Management**: Unlike the original printf(), this implementation does NOT use an internal buffer to optimize write calls. Each conversion writes directly to stdout (file descriptor 1) using the `write()` system call.

### Why Separate Mandatory and Bonus?

The project is split into two distinct implementations:

1. **Mandatory version** (`printf.c`):
   - Simple, direct approach
   - No flag parsing overhead
   - Minimal complexity for basic requirements

2. **Bonus version** (`printf_bonus.c`):
   - Full flag parsing with `t_flags` structure
   - Comprehensive width/precision handling
   - All edge cases for flag combinations

### Flag Precedence Implementation

The implementation handles flag conflicts according to printf standards:

```c
// In parse_flags():
if (flags->minus)
    flags->zero = 0;  // Left-justify overrides zero-padding

// In parse_precision():
if (**format == '.')
    flags->zero = 0;  // Precision overrides zero-padding

// In print_sign():
if (is_negative)
    return (write(1, "-", 1));
if (flags->plus)
    return (write(1, "+", 1));  // Plus overrides space
if (flags->space)
    return (write(1, " ", 1));
```

### Error Handling

- Returns -1 for NULL format string
- Handles NULL string pointers (displays "(null)")
- Handles NULL pointers (displays "(nil)" or "0x0")
- All write operations return character count
- Total character count returned (like printf)

## Resources

### Documentation and References

- [printf(3) - Linux manual page](https://man7.org/linux/man-pages/man3/printf.3.html)

### Tutorials and Articles

https://www.youtube.com/watch?v=WPiZ9rZBllk

### AI Usage

AI assistance (Claude) was used for the following tasks:

1. **Documentation Generation**:
   - Structuring this comprehensive README.md

2. **Algorithm Explanation**:
   - Articulating the state machine parsing approach
   - Explaining data structure design choices
   - Documenting flag precedence rules

3. **Code Review Suggestions** (not implementation):
   - Suggesting test cases for validation

**Important Note**: All actual code implementation was written manually. AI was used only for documentation, explanation, and structural organization of this README file.

## Testing

**Subject Requirement**: "Your function will be compared against the original printf()."

The implementation has been tested to ensure output matches the original printf() for all mandatory conversions and bonus flag combinations.

The project includes test functions in the main files (commented out). To test:

1. Uncomment the test code in `printf.c` or `printf_bonus.c`
2. Compile with test target:
```bash
make test         # For mandatory
make test_bonus   # For bonus
```

3. Run the executable:
```bash
./test
./test_bonus

## Author

**yyuskiv** - 42 Student

## License

This project is part of the 42 School curriculum and follows the school's academic policies.