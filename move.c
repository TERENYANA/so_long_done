/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:48:53 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:17:44 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	ft_player_move(t_data *data, char position, int direction)
{
	if (position == 'y' && direction == DIR_UP)
		mlx_put_image_to_window(data->mlx, data->win, data->img->player_up,
			(data->player_x * IMG_W), (data->player_y * IMG_H));
	if (position == 'x' && direction == DIR_LEFT)
		mlx_put_image_to_window(data->mlx, data->win, data->img->player_left,
			(data->player_x * IMG_W), (data->player_y * IMG_H));
	if (position == 'y' && direction == DIR_DOWN)
		mlx_put_image_to_window(data->mlx, data->win, data->img->player_down,
			(data->player_x * IMG_W), (data->player_y * IMG_H));
	if (position == 'x' && direction == DIR_RIGHT)
		mlx_put_image_to_window(data->mlx, data->win, data->img->player_right,
			(data->player_x * IMG_W), (data->player_y * IMG_H));
}

static void	ft_collect(t_data *data, char pos, int dir)
{
	data->collected++;
	data->map->grid[data->player_y][data->player_x] = '0';
	mlx_put_image_to_window(data->mlx, data->win, data->img->background,
		(data->player_x * IMG_W), (data->player_y * IMG_H));
	ft_player_move(data, pos, dir);
}

static void	ft_try_move(t_data *data, char pos, int dir)
{
	char	next;

	if (pos == 'y')
		next = data->map->grid[data->player_y + dir][data->player_x];
	else
		next = data->map->grid[data->player_y][data->player_x + dir];
	if (next == '1')
		return ;
	if (next == 'E' && data->collected != data->map->hearts)
	{
		ft_printf("Collect all collectibles before leaving\n");
		return ;
	}
	if (pos == 'y')
		data->player_y += dir;
	else
		data->player_x += dir;
}

void	ft_move(t_data *data, char pos, int dir)
{
	int	old_x;
	int	old_y;

	old_x = data->player_x;
	old_y = data->player_y;
	mlx_put_image_to_window(data->mlx, data->win, data->img->background,
		(data->player_x * IMG_W), (data->player_y * IMG_H));
	ft_try_move(data, pos, dir);
	ft_player_move(data, pos, dir);
	if (data->map->grid[data->player_y][data->player_x] == 'C')
		ft_collect(data, pos, dir);
	mlx_do_sync(data->mlx);
	if (data->player_x != old_x || data->player_y != old_y)
		ft_printf("You moved %d times.\n", ++data->moves);
}
