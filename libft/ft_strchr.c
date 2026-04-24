/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 16:08:20 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 18:44:15 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

char	*ft_strchr(const char *s, int c)
{
	char	search_char;

	search_char = (char)c;
	while (*s != '\0')
	{
		if (*s == search_char)
			return ((char *)s);
		s++;
	}
	if (*s == search_char)
		return ((char *)s);
	return (NULL);
}

/*int main(int argc, char *argv[])
  {
  const char *result;
  if (argc != 3)
  {
  ft_printf("Usage: %s <string> <character>\n", argv[0]);
  return (1);
  }
  result = ft_strchr(argv[1], (int)argv[2][0]);
  if (result != NULL)
  ft_printf("Character found at position: %ld\n", result - argv[1]);
  else
  ft_printf("Character not found.\n");
  return (0);
  }   */
