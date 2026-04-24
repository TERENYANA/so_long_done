/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isascii.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:48:50 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 18:42:35 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_isascii(int c)
{
	if (c >= 0 && c <= 127)
		return (1);
	else
		return (0);
}

/*int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		ft_printf("Usage: %s <character>\n", argv[0]);
		return 1;
	}
	ft_printf ("%d\n", ft_isascii(argv[1][0]));
	return 0;
}*/
