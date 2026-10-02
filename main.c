#include "ft_printf.h"
#include <stdio.h>
#include <limits.h>

static int	sum_ints(int count, ...)
{
	va_list	args;
	int		i;
	int		sum;

	va_start(args, count);
	i = 0;
	sum = 0;
	while (i < count)
	{
		sum += va_arg(args, int);
		i++;
	}
	va_end(args);
	return (sum);
}

static void printf_test(const char *str, ...)
{
	va_list args;
	int		i;

	va_start(args, str);
	i = 0;
	while (str[i])
	{
		printf("%c", str[i]);
		i++;
	}
	va_end(args);
}

static void	print_one(va_list *args, const char format)
{
	if (format == 'c')
		printf("%c", va_arg(*args, int));
	else if (format == 's')
		printf("%s", va_arg(*args, char *));
	else if (format == 'd')
		printf("%d", va_arg(*args, int));
	else if (format == 'u')
		printf("%u", va_arg(*args, unsigned int));
	else if (format == 'p')
		printf("%p", va_arg(*args, void *));
}

static void printf_test2(const char *format, ...)
{
	va_list args;
	int		i;

	va_start(args, format);
	i = 0;
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			i++;
			print_one(&args, format[i]);
		}
		else
			printf("%c", format[i]);
		i++;
	}
	va_end(args);
}

static void va_list_test(void)
{
	printf("=== va_list Test ===\n");
	printf("count 0: %d\n", sum_ints(0, 10, 20, 30));
	printf("count 2: %d\n", sum_ints(2, 10, 20, 30));
	printf("count 3: %d\n", sum_ints(3, 10, 20, 30));
	printf("count 4: %d\n", sum_ints(4, 10, 20, 30));
	printf_test("x%x");
	printf("--- handle %% ---\n");
	printf_test2("char: %c\n", 'a');
	printf_test2("multiple char %c %c\n", 'a', 'c');
	printf_test2("multiple str: %s %s\n","HEllo", "world");
	printf_test2("number: %d\n", 1234);
	printf_test2("%c|%s|%d|%u\n", 'A', "Hello", 1234, 1234);
	printf_test2("%c|%s|%d|%u\n", 'A', "Hello", -42, -42);
}

static void char_test(void)
{
	int x, y = 0;

	printf("\n--- %%c ---\n");
	x = printf("%c\n", 'a');
	y = ft_printf("%c\n", 'a');
	printf("Or: %d, Ft: %d\n", x, y);
	x = printf("%c%c%c\n", 'a', 'b', 'c');
	y = printf("%c%c%c\n", 'a', 'b', 'c');
	printf("Or: %d, Ft: %d\n", x, y);
	x = printf("%c\n",0);
	y = ft_printf("%c\n",0);
	printf("Or: %d, Ft: %d\n", x, y);
	x = printf("%c%c%c\n", 'a', 0, 'c');
	y = printf("%c%c%c\n", 'a', 0, 'c');
	printf("Or: %d, Ft: %d\n", x, y);
}

static void	str_test(void)
{
	int	x, y = 0;

	printf("\n=== %%s ===n");
	x = printf("%s\n", "hello");
	y = ft_printf("%s\n", "hello");
	printf("Or: %d, Ft: %d\n", x, y);

	printf("--- NULL ---\n");
	x = printf("%s\n", (char *)NULL);
	y = ft_printf("%s\n", (char *)NULL);
	printf("Or: %d, Ft: %d\n", x, y);
}

static void	percent(void)
{
	int	x, y = 0;

	printf("\n=== %% ===n");
	x = printf("%%\n");
	y = ft_printf("%%\n");
	printf("Or: %d, Ft: %d\n", x, y);
}

static void	number(void)
{

	int	x, y = 0;

	printf("\n=== %%d/i ===n");
	x = printf("%d\n", 1234);
	y = ft_printf("%d\n", 1234);
	printf("Or: %d, Ft: %d\n", x, y);

	printf("--- minus ---\n");
	x = printf("%d\n", -1234);
	y = ft_printf("%d\n", -1234);
	printf("Or: %d, Ft: %d\n", x, y);

	printf("--- 0 ---\n");
	x = printf("%d\n", 0);
	y = ft_printf("%d\n", 0);
	printf("Or: %d, Ft: %d\n", x, y);
}

static void unsignednbr(void)
{
	int	x, y = 0;

	printf("\n=== %%u ===n");
	x = printf("%u\n", 1234);
	y = ft_printf("%u\n", 1234);
	printf("Or: %d, Ft: %d\n", x, y);

	printf("--- minus ---\n");
	x = printf("%u\n", -1234);
	y = ft_printf("%u\n", -1234);
	printf("Or: %d, Ft: %d\n", x, y);

	printf("--- 0 ---\n");
	x = printf("%d\n", 0);
	y = ft_printf("%u\n", 0);
	printf("Or: %d, Ft: %d\n", x, y);
}

static void hex(void)
{
	int x, y = 0;

	printf("\n--- --- %%x --- ---\n");
	printf("Testing %%x, 10\\n\n");
	x = printf("%x\n", 10);
	y = ft_printf("%x\n", 10);
	printf("Printf: %d, ft_printf: %d\n", x, y);

	printf("\n --- Origin --- \n");
	printf("%x\n", 255);
	printf("%X\n", 255);
	printf("%x\n", -1);

	ft_printf("\n --- Ft --- \n");
	ft_printf("%x\n", 255);
	ft_printf("%X\n", 255);
	ft_printf("%x\n", -1);
}

static void ptr(void)
{
	int	x, y = 0;
	char	*str =  "Hi";
	int	stack_var = 5;

	printf("\n --- --- %%p --- ---\n");
	printf(" Testing Origin \n");
	x = printf("%p\n", str);
	y = ft_printf("%p\n", str);
	printf("Printf: %d, ft_printf: %d\n", x, y);

	printf(" Testing Null \n");
	x = printf("%p\n", NULL);
	y = ft_printf("%p\n", NULL);
	printf("Printf: %d, ft_printf: %d\n", x, y);
	printf("Name: %s, Age: %d, Hex: %x, Ptr: %p\n", "Tom", 25, 255, &x);

	printf(" Testing stack address \n");
	x = printf("%p\n", (void *)&stack_var);
	y = printf("%p\n", (void *)&stack_var);
	printf("Printf: %d, ft_printf: %d\n", x, y);

	printf(" Long MIN/MAX \n");
	printf("---%ld %ld\n", LONG_MIN, LONG_MAX);
	x = printf("%p %p\n", (void *)LONG_MIN, (void *)LONG_MAX);
	y = ft_printf("%p %p\n", (void *)LONG_MIN, (void *)LONG_MAX);
	printf("Printf: %d, ft_printf: %d\n", x, y);

	printf(" Long UMIN/MAX \n");
	printf("---%lu %lu\n", ULONG_MAX, -ULONG_MAX);
	x = printf("%p %p\n", (void *)ULONG_MAX, (void *)-ULONG_MAX);
	y = ft_printf("%p %p\n", (void *)ULONG_MAX, (void *)-ULONG_MAX);
	printf("Printf: %d, ft_printf: %d\n", x, y);
}

int	main(void)
{
	// va_list_test();
	// char_test();
	// str_test();
	// percent();
	// number();
	// unsignednbr();
	// hex();
	ptr();
	return (0);
}
