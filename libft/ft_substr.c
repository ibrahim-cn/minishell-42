/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 16:57:55 by ican              #+#    #+#             */
/*   Updated: 2024/10/26 10:45:27 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t		i;
	char		*dst;
	size_t		a;

	i = 0;
	a = ft_strlen(s);
	if (!s)
		return (NULL);
	if (start >= a)
		return (ft_strdup(""));
	if (start < a)
		i = a - start;
	if (i > len)
		i = len;
	dst = malloc((i + 1) * sizeof(char));
	if (!dst)
		return (NULL);
	ft_strlcpy(dst, s + start, i + 1);
	return (dst);
}
