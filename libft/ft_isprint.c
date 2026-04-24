/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:50:20 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 18:44:04 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_isprint(int c)
{
	if (c >= 32 && c <= 126)
		return (1);
	else
		return (0);
}

/*int main(int argc, char *argv[])
{
	if(argc != 2)
	{
		ft_printf("Usage: %s <character>\n", argv[0]);
	}
	ft_printf ("%d\n", ft_isprint(argv[1][0]));
}*/
