/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_toupper.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 16:12:38 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 18:42:58 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <locale.h>
#include <stdlib.h>

int	ft_toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

/*int main(int argc, char *argv[])
  {
  if (argc != 2)
  {
  ft_printf("Usage: %s <character>\n", argv[0]);
  return (1);
  }

  ft_printf ("%c\n", ft_toupper((int)argv[1][0]));

  return (0);
  }*/
