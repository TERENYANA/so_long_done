/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 16:12:19 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 19:56:48 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_tolower(int c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	return (c);
}

/*int main(int argc, char *argv[])
  {
  if (argc != 2)
  {
  ft_printf("Usage: %s <character>\n", argv[0]);
  return (1);
  }

  ft_printf ("%c\n", ft_tolower((int)argv[1][0]));

  return (0);
  }*/
