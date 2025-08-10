/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 16:56:08 by ican              #+#    #+#             */
/*   Updated: 2024/10/22 12:49:37 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	neg(int n, int len)
{
	long	a;

	a = n;
	if (a < 0)
	{
		a = -a;
		len++;
	}
	while (a >= 10)
	{
		a = a / 10;
		len++;
	}
	return (len);
}

static char	*func(int i, int len, char *num, long a)
{
	while (i < len)
	{
		num[len - 1] = a % 10 + 48;
		a = a / 10;
		len--;
	}
	return (num);
}

char	*ft_itoa(int n)
{
	char	*num;
	int		i;
	int		len;
	int		slen;
	long	a;

	a = n;
	i = 0;
	len = neg(a, 1);
	num = (char *)malloc(sizeof(char) * (len + 1));
	if (!num)
		return (NULL);
	else if (a < 0)
	{
		num[0] = '-';
		a = -a;
		i++;
	}
	slen = len;
	func(i, len, num, a);
	num[slen] = '\0';
	return (num);
}
