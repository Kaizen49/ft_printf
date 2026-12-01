/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ex1.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selkasba <selkasba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:07:57 by selkasba          #+#    #+#             */
/*   Updated: 2026/11/29 18:09:12 by selkasba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

int ft_sum(int a, ...)

{
	va_list args;
	int i;
	int total;
	i= 0;
	total =0;
	
	va_start(args, a);

	while(i<a)
	{
		total += va_arg(args, int);
		i++;
	}
	va_end(args);
	
	return total;

	
}

double ft_average(int count, ...)
{
	va_list args;
	
	va_start(args, count);

	double res;
	double total = 0;
	int i = 0;
	while(i < count)
	{
		total +=  va_arg(args, int);
		i++;
	}
	va_end(args);
	res = total/count;
	return(res);
	
	
	
}

int ft_max(int count, ...)
{
	va_list args;

	va_start(args, count);
	
	int tmp;
	int i = 1;
	int max = va_arg(args, int);
	
	while(i < count)
	{
		tmp = va_arg(args, int);
		if(tmp > max)
			max = tmp;
		i++;
		
	}
	va_end(args);
	return(max);
	
}
typedef struct s_res {
	int sump;
	int sumn;
}res;

res ft_sump(int count, ...)
{
	va_list arg;
	va_start(arg,count);

	res sum;
	
	sum.sump = 0;
	sum.sumn = 0;

	int tmp ;
	
	int i = 0;
	while(i < count)
	{
		tmp = va_arg(arg, int);
		if (tmp >= 0)
			sum.sump += tmp;
		else 
			sum.sumn += tmp;
		
		i++;
	}
	va_end(arg);
	return(sum);

	
}
void ft_putnbr(int n)
{
	char c;
	if(n == -2147483648)
	{
		write(1,"-2147483648", 11);
		return;
		
	}
		
	if (n < 0)
	{
		n = -n;
		write(1, "-", 1);
	}
	if (n >= 10)
		ft_putnbr(n/10);
	c = n % 10 + '0';
	write(1,&c,1);
	
}
void printarg(int count , ...)
{
	va_list arg;
	int n;

	va_start(arg, count);
	int i = 0;
	while(i < count)
	{
		n = va_arg(arg, int);
		ft_putnbr(n);
		i++;
	}
	va_end(arg);
}

void ft_putstr(char *s)

{
	while (*s)
	{
		write(1, s,1);
		*s++;
	}
}

void print_strings(int count, ...)
{
	char *s;
	int i;
	va_list arg;
	va_start(arg, count);
	
	i = 0;
	while (i < count)
	{
		s = va_arg(arg, char *);
		ft_putstr(s);
		i++;
	}
	va_end(arg);
}

int main ()

{
	// printf("%d\n", ft_sum(3,10,20,19));


	// printf("%f", ft_average(2,5,2));

	// printf("%d", ft_max(2,5,3));                                                                                                                                                                                                                                

	// res a = ft_sump(4, 1, 2, -2, -3);
	
	// printf("%d \n %d",a.sump, a.sumn );
	
	// printarg(3,48,49,50);
	// printf("%.555555f\n", (float)5555);
	// printarg(3,1,2,3);
	
	// ft_putstr("hgjjhggh");
	print_strings(2, "dima", "raja");
	
	
}