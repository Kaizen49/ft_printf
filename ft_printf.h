/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selkasba <selkasba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 15:19:43 by selkasba          #+#    #+#             */
/*   Updated: 2026/12/01 21:27:23 by selkasba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <stdarg.h>
# include <unistd.h>

int	ft_putchar(char c);
int	ft_putnbr(long n);
int	ft_putstr(char *s);
int	ft_puthex(unsigned long n, char format);
int	ft_putpointer(unsigned long n);
int	ft_check(char c, va_list ar);
int	ft_printf(const char *s, ...);

#endif