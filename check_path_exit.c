/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_path_exit.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 20:00:00 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 20:45:42 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	block_exit_in_grid(char **grid, int rows, int cols)
{
	int	row;
	int	col;

	row = 0;
	while (row < rows)
	{
		col = 0;
		while (col < cols)
		{
			if (grid[row][col] == 'E')
				grid[row][col] = '1';
			col++;
		}
		row++;
	}
}

// Выделена из check_collectibles_without_exit чтобы уложиться в 25 строк
static void	check_no_c_remaining(t_data *data, char **grid_copy)
{
	int	row;
	int	col;

	row = 0;
	while (row < data->size_y / IMG_H)
	{
		col = 0;
		while (col < data->size_x / IMG_W)
		{
			if (grid_copy[row][col] == 'C')
			{
				free_grid(&grid_copy);
				handle_error(data,
					"Error\nCollectibles are only reachable through exit.", 1);
			}
			col++;
		}
		row++;
	}
}

void	check_collectibles_without_exit(t_data *data)
{
	char	**grid_copy;

	grid_copy = copy_grid(data);
	block_exit_in_grid(grid_copy,
		data->size_y / IMG_H,
		data->size_x / IMG_W);
	run_bfs(data, grid_copy);
	check_no_c_remaining(data, grid_copy);
	free_grid(&grid_copy);
}
