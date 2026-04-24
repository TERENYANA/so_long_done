/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:48:17 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:33:37 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	destroy_images(t_data *data)
{
	mlx_destroy_image(data->mlx, data->img->player_up);
	mlx_destroy_image(data->mlx, data->img->player_down);
	mlx_destroy_image(data->mlx, data->img->player_left);
	mlx_destroy_image(data->mlx, data->img->player_right);
	mlx_destroy_image(data->mlx, data->img->background);
	mlx_destroy_image(data->mlx, data->img->wall);
	mlx_destroy_image(data->mlx, data->img->collectable);
	mlx_destroy_image(data->mlx, data->img->exit_img);
	free(data->img);
}

void	free_all(t_data *data)
{
	int	row;

	if (!data || !data->map || !data->map->grid)
		return ;
	row = 0;
	while (data->map->grid[row])
		row++;
	row--;
	while (row >= 0)
	{
		free(data->map->grid[row]);
		row--;
	}
	free(data->map->grid);
	if (data->img && data->mlx)
		destroy_images(data);
	if (data->win && data->mlx)
	{
		mlx_destroy_window(data->mlx, data->win);
		data->win = NULL;
	}
	if (data->mlx)
		mlx_destroy_display(data->mlx);
	free(data->mlx);
}

int	ft_key_hook(int keycode, t_data *data)
{
	if (keycode == KEY_ESC)
		ft_exit(data);
	else if (keycode == KEY_W || keycode == KEY_UP)
		ft_move(data, 'y', DIR_UP);
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		ft_move(data, 'x', DIR_LEFT);
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		ft_move(data, 'y', DIR_DOWN);
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		ft_move(data, 'x', DIR_RIGHT);
	if (data->map->grid[data->player_y][data->player_x] == 'E'
		&& data->collected == data->map->hearts)
		winner(data);
	return (0);
}
