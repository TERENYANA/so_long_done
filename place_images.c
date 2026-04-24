/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   place_images.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 15:55:40 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/11 17:49:08 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	put_background(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	while (y < data->size_y)
	{
		x = 0;
		while (x < data->size_x)
		{
			mlx_put_image_to_window(data->mlx, data->win, data->img->background,
				x, y);
			x += IMG_W;
		}
		y += IMG_H;
	}
}

void	put_object(t_data *data, void *img)
{
	mlx_put_image_to_window(data->mlx, data->win, img, (data->map->cursor_x
			* IMG_W), (data->map->cursor_y * IMG_H));
}

void	put_player(t_data *data)
{
	data->player_x = data->map->cursor_x;
	data->player_y = data->map->cursor_y;
	mlx_put_image_to_window(data->mlx, data->win, data->img->player_up,
		(data->player_x * IMG_W), (data->player_y * IMG_H));
}
