/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lyanga <lyanga@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 06:37:34 by lyanga            #+#    #+#             */
/*   Updated: 2025/09/23 06:39:38 by lyanga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

long	ft_atol(const char *nptr)
{
	long	result;
	long	sign;
	char	*s;

	result = 0;
	sign = 1;
	s = (char *)nptr;
	while (*s && ft_isspace(*s))
		s++;
	if (s && (*s == '+' || *s == '-'))
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	while (*s && ft_isdigit(*s))
	{
		result *= 10;
		result += (*s - '0');
		s++;
	}
	return (result *= sign);
}
