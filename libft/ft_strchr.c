/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjeon2 <qwer10897@naver.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/15 18:43:57 by minkyole          #+#    #+#             */
/*   Updated: 2023/08/27 21:48:15 by minjeon2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_strchr(const char *s, int c)
{
	int		i;
	char	*parr;

	i = 0;
	parr = (char *)s;
	while (parr[i])
	{
		if (parr[i] == (char)c)
			return (1);
		i++;
	}
	if (parr[i] == (char)c)
		return (1);
	return (0);
}
