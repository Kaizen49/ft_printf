/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selkasba <selkasba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:19:25 by selkasba          #+#    #+#             */
/*   Updated: 2026/12/01 21:21:04 by selkasba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_check(char c, va_list ar)
{
	int	count;

	count = 0;
	if (c == '%')
		count += ft_putchar('%');
	if (c == 'c')
		count += ft_putchar(va_arg(ar, int));
	if (c == 'u')
		count += ft_putnbr(va_arg(ar, unsigned int));
	if (c == 'd' || c == 'i')
		count += ft_putnbr(va_arg(ar, int));
	if (c == 's')
		count += ft_putstr(va_arg(ar, char *));
	if (c == 'x' || c == 'X')
		count += ft_puthex(va_arg(ar, int), c);
	if (c == 'p')
		count += ft_putpointer((unsigned long) va_arg(ar, void *));
	return (count);
}

int	ft_printf(char *s, ...)
{
	va_list	arg;
	int		i;
	int		count;

	va_start(arg, s);
	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] == '%' && s[i + 1] == '\0')
			return (-1);
		if (s[i] == '%')
		{
			count += ft_check(s[i + 1], arg);
			i++;
		}
		else
			count += write(1, &s[i], 1);
		i++;
	}
	return (count);
}
