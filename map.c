/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:48:43 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 23:31:05 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	window_size(t_data *data, char **argv)
{
	int	fd;

	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		ft_putstr_fd("Error\nCannot open map file.\n", 1);
		exit(EXIT_FAILURE);
	}
	data->size_x = ft_line_length(fd) * IMG_W;
	close(fd);
	fd = open(argv[1], O_RDONLY);
	data->size_y = ft_count_lines(fd) * IMG_H;
	close(fd);
}

static void	put_tile(t_data *data, int col, int row)
{
	char	cell;

	data->map->cursor_x = col;
	data->map->cursor_y = row;
	cell = data->map->grid[row][col];
	if (cell == 'P')
		put_player(data);
	else if (cell == '1')
		put_object(data, data->img->wall);
	else if (cell == 'C')
		put_object(data, data->img->collectable);
	else if (cell == 'E')
		put_object(data, data->img->exit_img);
}

void	create_map(t_data *data)
{
	int	col;
	int	row;

	row = 0;
	while (row < data->size_y / IMG_H)
	{
		col = 0;
		while (col < data->size_x / IMG_W)
		{
			put_tile(data, col, row);
			col++;
		}
		row++;
	}
}
