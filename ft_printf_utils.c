/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bsaw <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 19:20:15 by bsaw              #+#    #+#             */
/*   Updated: 2026/09/28 19:20:15 by bsaw             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(const char *s)
{
	int	len;
	int	check;

	if (!s)
		s = "(null)";
	len = 0;
	while (s[len])
	{
		check = ft_putchar(s[len]);
		if (check == -1)
			return (-1);
		len++;
	}
	return (len);
}

int	ft_putnbr(long n)
{
	int	len;

	len = 0;
	if (n < 0)
	{
		if (ft_putchar('-') == -1)
			return (-1);
		len++;
		n = -n;
	}
	if (n >= 10)
		len += ft_putnbr(n / 10);
	len += ft_putchar((n % 10) + '0');
	return (len);
}

int	ft_puthex(unsigned long n, const char *hex)
{
	int	len;

	len = 0;
	if (n >= 16)
		len += ft_puthex(n / 16, hex);
	len += ft_putchar(hex[n % 16]);
	return (len);
}

int	ft_putptr(void *ptr)
{
	int				len;
	int				init;
	unsigned long	n;

	len = 0;
	if (!ptr)
	{
		len = ft_putstr("0x0");
		if (len == -1)
			return (-1);
		return (len);
	}
	n = (unsigned long)ptr;
	init = ft_putstr("0x");
	if (init == -1)
		return (-1);
	len = ft_puthex(n, "0123456789abcdef");
	if (len == -1)
		return (-1);
	return (init + len);
}
