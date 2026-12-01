*This project has been created as part of the 42 curriculum by jbalayan.*

# ft_printf

## Description

- This project recreates the C `printf()` function. It prints formatted output and returns the number of characters printed.
- Supported formats: `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X`, and `%%`.

## Instructions

- `make` — Compile the library.
- `make clean` — Remove object files.
- `make fclean` — Remove compiled files.
- `make re` — Recompile everything.
- To test: `cc main.c libftprintf.a -o test`
- To run: `./test`
- Use this sample main for testing:

#include "ft_printf.h"

int	main(void)
{
	char	c;
	char	*str;
    char    *str2;
	void	*ptr;

	c = 'A';
	str = "Hello";
    str2 = NULL;
	ptr = &c;
// Individual Testing

    ft_printf("Test1\n");
	ft_printf("1: Character: %c\n", c);
	ft_printf("2: String: %s\n", str);
	ft_printf("3: Pointer: %p\n", ptr);
	ft_printf("4: Decimal: %d\n", -12345);
	ft_printf("5: Integer: %i\n", 12345);
	ft_printf("6: Unsigned: %u\n", 4294967295U);
	ft_printf("7: Hex Lower: %x\n", 255);
	ft_printf("8: Hex Upper: %X\n", 255);
	ft_printf("9: Percent: %%\n");

// Combination Test
	ft_printf("\nHello %s! I am %d cadet\n", "World", 42); // You can add more

// Null Test
    ft_printf("Test2\n");
    ft_printf("Pointer Empty: %p\n", NULL);
    ft_printf("Str2 (null): %s\n", str2);

	return (0);
}

## Resources

- `man 3 printf` - Understanding format specifiers.
- `man 2 write` - Understanding output operations.
- C documentation - Understanding variadic functions and `va_list`.
- Google - Searching for C documentation and code examples.
- ChatGPT - Used to understand C concepts, explain functions, and troubleshoot errors.

## Algorithm and Data Structure

**Algorithm:**

1. The function reads the format string one character at a time.
2. When `%` is found, it identifies the format specifier and calls the corresponding helper function.
3. `va_list` and `va_arg` retrieve the arguments passed to the function.
4. Numbers are printed using division, modulo, and recursion. Decimal numbers use base 10, while hexadecimal numbers use base 16.
5. Pointers are converted to an unsigned integer type and printed as hexadecimal addresses.
6. Each helper function returns the number of printed characters, which `ft_printf()` adds to the total count.

**Data Structure and Justification:**

- `va_list` handles multiple arguments without requiring a fixed number of parameters.
- Character pointers are used to access and print strings.
- Recursion prints number digits in the correct order without allocating extra memory.
- This approach was chosen because it is simple, uses minimal memory, and separates each format conversion into its own function.er digits in the correct order without allocating extra memory.
- This approach was chosen because it is simple, uses minimal memory, and separates each format conversion into its own function.