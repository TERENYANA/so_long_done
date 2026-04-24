/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 16:10:19 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 18:44:32 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

/*int main(int argc, char *argv[])
  {
  if(argc != 2)
  {
  ft_printf("Usage: %s <string>\n", argv[0]);
  return 1;
  }
  ft_printf ("%zu\n", ft_strlen(argv[1]));
  return 0;
  }*/
