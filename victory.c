/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   victory.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 04:05:45 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 04:05:49 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	winner(t_data *data)
{
	ft_printf("-----------------------------------------------\n");
	ft_printf("|    Congratulations!!!!!                     |\n");
	ft_printf("|    You found all collectibles and exit.     |\n");
	ft_printf("|    You won in %d moves!                     |\n", data->moves);
	ft_printf("-----------------------------------------------\n");
	free_all(data);
	exit(EXIT_SUCCESS);
}
