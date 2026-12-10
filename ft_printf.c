/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selkasba <selkasba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:19:25 by selkasba          #+#    #+#             */
/*   Updated: 2026/12/09 15:53:44 by selkasba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_check(char c, va_list ar)
{
	int	count;

	count = 0;
	if (c == '%')
		count += ft_putchar('%');
	else if (c == 'c')
		count += ft_putchar(va_arg(ar, int));
	else if (c == 'u')
		count += ft_putnbr(va_arg(ar, unsigned int));
	else if (c == 'd' || c == 'i')
		count += ft_putnbr(va_arg(ar, int));
	else if (c == 's')
		count += ft_putstr(va_arg(ar, char *));
	else if (c == 'x' || c == 'X')
		count += ft_puthex(va_arg(ar, unsigned int), c);
	else if (c == 'p')
		count += ft_putpointer((unsigned long) va_arg(ar, void *));
	return (count);
}

int	ft_printf(const char *s, ...)
{
	va_list	arg;
	int		i;
	int		count;
	int		res;

	va_start(arg, s);
	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] == '%' && s[i + 1] == '\0')
			return (-1);
		if (s[i] == '%')
		{
			res = ft_check(s[i + 1], arg);
			count += res;
			i++;
		}
		else
			count += write(1, &s[i], 1);
		i++;
	}
	return (va_end(arg), count);
}
