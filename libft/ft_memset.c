/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 17:05:20 by ican              #+#    #+#             */
/*   Updated: 2024/10/27 12:52:27 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *b, int c, size_t len)
{
	char			*dest;
	unsigned int	i;

	i = 0;
	dest = b;
	while (len > 0)
	{
		dest[i] = (char)c;
		len--;
		i++;
	}
	return (dest);
}
