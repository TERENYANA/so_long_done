/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:47:35 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 23:50:56 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	handle_error(t_data *data, char *message, int free_map)
{
	if (free_map)
		free_all(data);
	ft_putstr_fd(message, 1);
	ft_putstr_fd("\n", 1);
	exit(EXIT_FAILURE);
}

int	ft_exit(t_data *data)
{
	mlx_destroy_window(data->mlx, data->win);
	data->win = NULL;
	free_all(data);
	exit(EXIT_SUCCESS);
}
