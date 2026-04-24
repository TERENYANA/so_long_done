/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:47:12 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:49:31 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

typedef struct s_point
{
	int			col;
	int			row;
}				t_point;

typedef struct s_bfs
{
	t_point		*queue;
	int			head;
	int			tail;
	int			rows;
	int			cols;
}				t_bfs;

static t_point	make_point(int col, int row)
{
	t_point	p;

	p.col = col;
	p.row = row;
	return (p);
}

static void	try_enqueue(char **grid, t_bfs *bfs, t_point next)
{
	if (next.row < 0 || next.row >= bfs->rows)
		return ;
	if (next.col < 0 || next.col >= bfs->cols)
		return ;
	if (grid[next.row][next.col] == '1' || grid[next.row][next.col] == 'V')
		return ;
	grid[next.row][next.col] = 'V';
	bfs->queue[bfs->tail++] = next;
}

static void	process_cell(char **grid, t_bfs *bfs, t_point cur)
{
	try_enqueue(grid, bfs, make_point(cur.col, cur.row - 1));
	try_enqueue(grid, bfs, make_point(cur.col, cur.row + 1));
	try_enqueue(grid, bfs, make_point(cur.col - 1, cur.row));
	try_enqueue(grid, bfs, make_point(cur.col + 1, cur.row));
}

void	run_bfs(t_data *data, char **grid)
{
	t_bfs	bfs;

	bfs.rows = data->size_y / IMG_H;
	bfs.cols = data->size_x / IMG_W;
	bfs.queue = malloc(sizeof(t_point) * bfs.rows * bfs.cols);
	if (!bfs.queue)
	{
		free_grid(&grid);
		handle_error(data, "Error\nAllocation failed in BFS.", 1);
	}
	bfs.head = 0;
	bfs.tail = 0;
	grid[data->player_y][data->player_x] = 'V';
	bfs.queue[bfs.tail++] = make_point(data->player_x, data->player_y);
	while (bfs.head < bfs.tail)
	{
		process_cell(grid, &bfs, bfs.queue[bfs.head]);
		bfs.head++;
	}
	free(bfs.queue);
}
