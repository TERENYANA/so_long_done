/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_print2.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 06:32:15 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/01/06 06:36:00 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_ptr_null(t_flags *flags)
{
	t_flags	ptr_flags;

	ptr_flags = *flags;
	ptr_flags.precision = -1;
	ptr_flags.plus = 0;
	ptr_flags.space = 0;
	return (print_string_bonus("(nil)", &ptr_flags));
}

static int	print_ptr_prefix(t_flags *flags, int padding)
{
	int	count;

	count = 0;
	if (!flags->minus && !flags->zero && padding > 0)
		count += print_width(padding, 0);
	if (flags->plus)
		count += write(1, "+", 1);
	else if (flags->space)
		count += write(1, " ", 1);
	count += write(1, "0x", 2);
	return (count);
}

int	print_pointer_bonus(void *ptr, t_flags *flags)
{
	unsigned long	addr;
	int				count;
	int				len;
	int				padding;

	count = 0;
	if (ptr == NULL)
		return (print_ptr_null(flags));
	addr = (unsigned long)ptr;
	len = number_len_ptr(addr, 16) + 2;
	if (flags->plus || flags->space)
		len++;
	padding = flags->width - len;
	count += print_ptr_prefix(flags, padding);
	if (!flags->minus && flags->zero && padding > 0)
		count += print_width(padding, 1);
	count += ft_putnbr_base_fd(addr, "0123456789abcdef", 1);
	if (flags->minus && padding > 0)
		count += print_width(padding, 0);
	return (count);
}
