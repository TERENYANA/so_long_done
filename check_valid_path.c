/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_valid_path.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:47:24 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:50:31 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**alloc_copy_row(t_data *data, char **copy, int row, int cols)
{
	int	col;

	copy[row] = malloc(sizeof(char) * (cols + 1));
	if (!copy[row])
	{
		while (--row >= 0)
			free(copy[row]);
		free(copy);
		handle_error(data, "Error\nAllocation failed in path check.", 1);
	}
	col = 0;
	while (col < cols)
	{
		copy[row][col] = data->map->grid[row][col];
		col++;
	}
	copy[row][col] = '\0';
	return (copy);
}

char	**copy_grid(t_data *data)
{
	int		total_rows;
	int		total_cols;
	char	**copy;
	int		row;

	total_rows = data->size_y / IMG_H;
	total_cols = data->size_x / IMG_W;
	copy = malloc(sizeof(char *) * (total_rows + 1));
	if (!copy)
		handle_error(data, "Error\nAllocation failed in path check.", 1);
	row = 0;
	while (row < total_rows)
	{
		copy = alloc_copy_row(data, copy, row, total_cols);
		row++;
	}
	copy[total_rows] = NULL;
	return (copy);
}

static void	check_no_unreachable_tiles(t_data *data, char **grid_copy)
{
	int	row;
	int	col;

	row = 0;
	while (row < data->size_y / IMG_H)
	{
		col = 0;
		while (col < data->size_x / IMG_W)
		{
			if (grid_copy[row][col] == 'C' || grid_copy[row][col] == 'E')
			{
				free_grid(&grid_copy);
				handle_error(data,
					"Error\nNo valid path to all collectibles/exit.", 1);
			}
			col++;
		}
		row++;
	}
}

void	check_path(t_data *data)
{
	char	**grid_copy;

	find_player_position(data);
	grid_copy = copy_grid(data);
	run_bfs(data, grid_copy);
	check_no_unreachable_tiles(data, grid_copy);
	free_grid(&grid_copy);
	check_collectibles_without_exit(data);
}
