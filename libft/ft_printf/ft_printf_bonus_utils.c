/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 04:19:51 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/01/06 06:27:47 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	number_len(long n, int base)
{
	int				len;
	unsigned long	num;

	len = 0;
	if (n == 0)
		return (1);
	if (n < 0)
		num = (unsigned long)(-n);
	else
		num = (unsigned long)n;
	while (num > 0)
	{
		num /= base;
		len++;
	}
	return (len);
}

int	print_width(int width, int zeros)
{
	int	count;

	count = 0;
	while (width-- > 0)
	{
		if (zeros)
			count += write(1, "0", 1);
		else
			count += write(1, " ", 1);
	}
	return (count);
}

int	print_sign(t_flags *flags, int is_negative)
{
	if (is_negative)
		return (write(1, "-", 1));
	if (flags->plus)
		return (write(1, "+", 1));
	if (flags->space)
		return (write(1, " ", 1));
	return (0);
}

int	print_prefix(t_flags *flags, unsigned int n)
{
	if (flags->hash && n != 0)
	{
		if (flags->specifier == 'x')
			return (write(1, "0x", 2));
		if (flags->specifier == 'X')
			return (write(1, "0X", 2));
	}
	return (0);
}

int	calc_int_len(long nbr, t_flags *flags)
{
	int		len;
	long	tmp;

	if (flags->precision == 0 && nbr == 0)
		return (0);
	if (nbr < 0)
		tmp = -nbr;
	else
		tmp = nbr;
	len = number_len(tmp, 10);
	if (flags->precision > len)
		len = flags->precision;
	if (nbr < 0 || flags->plus || flags->space)
		len++;
	return (len);
}
