/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_input.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 15:56:01 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:31:12 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_border_cell(int col, int row, int total_cols, int total_rows)
{
	return (row == 0 || col == 0 || row == total_rows - 1 || col == total_cols
		- 1);
}

static void	check_cell(t_data *data, int col, int row, int totals[2])
{
	char	c;

	c = data->map->grid[row][col];
	if (c != '0' && c != '1' && c != 'C' && c != 'P' && c != 'E')
		handle_error(data,
			"Error\nInvalid char. Only '0','1','C','P','E' allowed.", 1);
	if (is_border_cell(col, row, totals[0], totals[1]) && c != '1')
		handle_error(data,
			"Error\nMap must be fully surrounded by walls ('1').", 1);
}

static void	check_borders(t_data *data)
{
	int	col;
	int	row;
	int	totals[2];

	totals[0] = data->size_x / IMG_W;
	totals[1] = data->size_y / IMG_H;
	row = 0;
	while (row < totals[1])
	{
		if ((int)ft_strlen(data->map->grid[row]) != totals[0])
			handle_error(data, "Error\nMap must be rectangular.", 1);
		col = 0;
		while (col < totals[0])
		{
			check_cell(data, col, row, totals);
			col++;
		}
		row++;
	}
}

static void	check_content(t_data *data)
{
	int	row;
	int	player_count;
	int	exit_count;

	player_count = 0;
	exit_count = 0;
	data->map->hearts = 0;
	row = 0;
	while (data->map->grid && data->map->grid[row])
	{
		player_count += ft_count_c(data->map->grid[row], 'P');
		exit_count += ft_count_c(data->map->grid[row], 'E');
		data->map->hearts += ft_count_c(data->map->grid[row], 'C');
		row++;
	}
	if (player_count != 1)
		handle_error(data, "Error\nMap must have exactly one player (P).", 1);
	if (exit_count != 1)
		handle_error(data, "Error\nMap must have exactly one exit (E).", 1);
	if (data->map->hearts == 0)
		handle_error(data, "Error\nMap must have at least one collectible (C).",
			1);
}

void	validate_input(t_data *data, char **argv, int argc)
{
	int	rows_read;

	if (argc != 2)
		handle_error(data, "Error\nUsage: './so_long maps/map.ber'", 0);
	rows_read = read_map_from_file(data, argv[1]);
	(void)rows_read;
	check_content(data);
	check_borders(data);
}
