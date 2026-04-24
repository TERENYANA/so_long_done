/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_print.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 04:16:56 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/01/06 06:25:59 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	calc_unsigned_len(unsigned int n, t_flags *f, int base_len)
{
	int	len;

	if (f->precision == 0 && n == 0)
		return (0);
	len = number_len(n, base_len);
	if (f->precision > len)
		len = f->precision;
	if (f->hash && n != 0 && f->specifier != 'u')
		len += 2;
	return (len);
}

int	print_char_bonus(char c, t_flags *flags)
{
	int	count;
	int	padding;

	count = 0;
	padding = flags->width - 1;
	if (!flags->minus && padding > 0)
		count += print_width(padding, 0);
	count += write(1, &c, 1);
	if (flags->minus && padding > 0)
		count += print_width(padding, 0);
	return (count);
}

static int	handle_null_string(t_flags *flags)
{
	if (flags->precision >= 0 && flags->precision < 6)
		return (0);
	return (6);
}

static int	print_str_content(char *s, int print_len, t_flags *flags)
{
	int	count;

	count = 0;
	if (!flags->minus && flags->width > print_len)
		count += print_width(flags->width - print_len, 0);
	if (print_len > 0 && s)
		count += write(1, s, print_len);
	if (flags->minus && flags->width > print_len)
		count += print_width(flags->width - print_len, 0);
	return (count);
}

int	print_string_bonus(char *s, t_flags *flags)
{
	int	len;
	int	print_len;

	if (!s)
	{
		print_len = handle_null_string(flags);
		if (print_len == 0)
			return (print_str_content(s, 0, flags));
		s = "(null)";
		len = 6;
		print_len = len;
		if (flags->precision >= 0 && flags->precision < len)
			print_len = flags->precision;
	}
	else
	{
		len = ft_strlen(s);
		print_len = len;
		if (flags->precision >= 0 && flags->precision < len)
			print_len = flags->precision;
	}
	return (print_str_content(s, print_len, flags));
}
