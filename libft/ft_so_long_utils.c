/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_so_long_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 15:53:21 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/11 17:50:00 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_count_c(char *str, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			count++;
		i++;
	}
	return (count);
}

int	ft_line_length(int fd)
{
	int		length;
	char	buffer;
	int		bytes;

	length = 0;
	bytes = read(fd, &buffer, 1);
	while (bytes == 1 && buffer != '\n')
	{
		length++;
		bytes = read(fd, &buffer, 1);
	}
	return (length);
}

int	ft_count_lines(int fd)
{
	int		lines;
	int		col;
	char	buffer;

	lines = 0;
	col = 0;
	while (read(fd, &buffer, 1) == 1)
	{
		if (buffer == '\n')
		{
			if (col > 0)
				lines++;
			col = 0;
		}
		else
			col++;
	}
	if (col > 0)
		lines++;
	return (lines);
}
