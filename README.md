*This project has been created as part of the 42 curriculum by selkasba.*

# ft_printf

## Description

**ft_printf** is a project from the 42 curriculum. Its goal is to recreate the behavior of the standard C `printf()` function by implementing a custom version called `ft_printf()`.

The project introduces important concepts in C programming, particularly variadic functions, memory management, data types, pointers, and formatted output.

Unlike standard functions that receive a fixed number of arguments, `ft_printf()` can accept a variable number of arguments depending on the format string.

The main objective is to parse a format string, identify conversion specifiers, retrieve the corresponding arguments, and print their values to the standard output.

The function must also return the total number of characters printed.

### Supported Conversions

The mandatory part implements the following conversions:

| Specifier | Description | Example |
|---|---|---|
| `%c` | Prints a single character | `ft_printf("%c", 'A')` |
| `%s` | Prints a string | `ft_printf("%s", "Hello")` |
| `%p` | Prints a pointer address in hexadecimal | `ft_printf("%p", ptr)` |
| `%d` | Prints a signed decimal integer | `ft_printf("%d", -42)` |
| `%i` | Prints an integer in decimal format | `ft_printf("%i", 42)` |
| `%u` | Prints an unsigned decimal integer | `ft_printf("%u", 42)` |
| `%x` | Prints a hexadecimal number in lowercase | `ft_printf("%x", 255)` |
| `%X` | Prints a hexadecimal number in uppercase | `ft_printf("%X", 255)` |
| `%%` | Prints a literal percent sign | `ft_printf("100%%")` |

## Instructions

### Requirements

- A C compiler (`cc`, `gcc`, or `clang`).
- GNU Make.
- A Unix-like environment (Linux or macOS).

### Compilation

Clone the repository:

```bash
git clone <repository-url>
cd ft_printf
```

Compile the project using:

```bash
make
```

This generates the static library:

```text
lprintf.a
```

### Makefile Commands

| Command | Description |
|---|---|
| `make` | Compiles the source files and creates the static library. |
| `make clean` | Removes object files (`.o`). |
| `make fclean` | Removes object files and the compiled library. |
| `make re` | Recompiles the project from scratch. |

### Using the Library

To use `ft_printf()` in another C project, include the header and link the static library during compilation.

Example:

```c
#include "ft_printf.h"

int main(void)
{
    int count;

    count = ft_printf("Hello %s! Number: %d\n", "42", 1337);
    ft_printf("Characters printed: %d\n", count);

    return (0);
}
```

Compile:

```bash
cc main.c -I. printf.a -o test
```

Execute:

```bash
./test
```

## Algorithm and Data Structure

### 1. General Algorithm

The implementation follows a parsing and dispatching approach.

The format string is processed character by character. When a normal character is encountered, it is printed directly. When the `%` character is encountered, the next character is interpreted as a conversion specifier.

The corresponding argument is then retrieved from the variadic argument list and passed to the appropriate output function.

The general algorithm can be represented as follows:

```text
             ft_printf(format, ...)
                       |
                       v
             Initialize va_list
                       |
                       v
              Read format string
                       |
                       v
              Is current char '%'?
                  /        \
                No          Yes
                |            |
                v            v
          Print char    Read specifier
                |            |
                |            v
                |      Identify conversion
                |            |
                |            v
                |      Retrieve argument
                |            |
                |            v
                |      Call output function
                |            |
                +------------+
                       |
                       v
                Update character count
                       |
                       v
               Continue parsing
                       |
                       v
                 va_end()
                       |
                       v
             Return character count
```

### 2. Variadic Functions and va_list

One of the most important concepts in this project is variadic functions.

A variadic function accepts a variable number of arguments. In C, the `<stdarg.h>` library provides the necessary tools to handle them.

The implementation uses four important concepts:

- `va_list`: Declares a variable used to access the additional arguments.
- `va_start`: Initializes the argument list after the last named parameter.
- `va_arg`: Retrieves the next argument with the requested data type.
- `va_end`: Completes the processing of the argument list.

For example:

```c
va_list args;

va_start(args, format);

int number = va_arg(args, int);

va_end(args);
```

**Important:** The type passed to `va_arg()` must correspond to the actual argument type after the default argument promotions.

For example:

| Conversion | Argument type |
|---|---|
| `%c` | `int` |
| `%s` | `char *` |
| `%p` | `void *` |
| `%d` | `int` |
| `%i` | `int` |
| `%u` | `unsigned int` |
| `%x` | `unsigned int` |
| `%X` | `unsigned int` |

### 3. Data Structures and Technical Choices

The implementation does not require complex data structures such as linked lists, trees, or hash tables.

Instead, it relies on two main elements:

**A. Format String**

The format string is a sequence of characters stored in memory. It is traversed using an index or a pointer.

Each character is examined to determine whether it is a regular character or a conversion specifier.

This approach is simple and efficient because the string is processed sequentially without requiring additional storage.

**B. va_list**

`va_list` is the mechanism provided by C to traverse the variable arguments.

It maintains the information required by the compiler and platform to retrieve the next argument.

It should be treated as an opaque type rather than as a simple array or pointer because its internal representation is implementation-dependent.

### 4. Number Conversion Algorithms

Some conversions require more than simply printing a value.

**Decimal Conversion**

For signed integers (`%d` and `%i`), the implementation handles positive and negative values.

A special consideration is the minimum value of a signed integer (`INT_MIN`), because its positive counterpart cannot be represented using the same signed integer type.

For unsigned decimal numbers (`%u`), the value is printed without a negative sign.

**Hexadecimal Conversion**

For `%x` and `%X`, decimal values are converted into base 16.

The algorithm uses division and modulo operations:

- Divide the number by 16 to obtain the next quotient.
- Use the remainder to identify the hexadecimal digit.
- Continue until the quotient reaches zero.
- Print the digits in the correct order.

The hexadecimal alphabet depends on the conversion:

- `%x`: `0123456789abcdef`
- `%X`: `0123456789ABCDEF`

**Pointer Conversion**

For `%p`, the pointer address is represented in hexadecimal notation.

The pointer is retrieved as a `void *` and converted to an appropriate unsigned integer type for hexadecimal processing.

### 5. Character Counting

An important requirement is that `ft_printf()` returns the total number of characters printed.

Each output function contributes to this count.

For example:

```c
int count;

count = ft_printf("Hello %d", 42);
```

The output is:

```text
Hello 42
```

The returned value is `8`.

This is achieved by making the output functions return the number of characters they successfully write, then accumulating these values during format-string processing.

### 6. Complexity Analysis

Let `n` represent the length of the format string and `k` the total number of characters produced by the conversions.

- **Time Complexity:** O(n + k), assuming the output operations are considered proportional to the number of characters written.
- **Auxiliary Space Complexity:** O(1), excluding the variadic argument handling performed internally by the compiler and standard library.

The implementation processes the format string sequentially and does not need to allocate an additional buffer for parsing.

## Resources

The following resources were useful for understanding the concepts and implementing the project.

### Official Documentation

- [Linux Manual – printf(3)]
- [Linux Manual – stdarg(3)]
- [C Reference – Variadic Functions]
- [C Reference – Integer Types]

### Learning Resources

- [42 School](https://42.fr/)
- [GNU C Library – Formatted Output]

### AI Usage

AI tools were used as learning and support resources throughout the development of this project.

Their use included:

- **Conceptual explanations:** Understanding variadic functions, `va_list`, `va_start`, `va_arg`, and `va_end`.
- **Memory and low-level concepts:** Understanding pointers, integer representations, data types, and how arguments are accessed.
- **Algorithm design:** Discussing the parsing strategy and number-conversion algorithms.
- **Debugging assistance:** Understanding compiler errors, incorrect outputs, edge cases, and memory-related problems.
- **Code review and learning:** Reviewing implementation decisions and identifying logical errors through explanations and exercises.

AI was used as an educational assistant.

---

**Project:** ft_printf

**Language:** C

**Library:** `<stdarg.h>`

**Build System:** Makefile

**Output:** Static library (`libftprintf.a`)