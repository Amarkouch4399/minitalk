/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_strict.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ouamarko <marvin@42.fr>                  +#+  +:+       +#+          */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:36:05 by ouamarko        #+#    #+#               */
/*   Updated: 2025/11/16 13:42:18 by ouamarko       ###   ########.fr         */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static int	ft_check_overflow(long res, int sign)
{
	if (res * sign > 2147483647L || res * sign < -2147483648L)
		return (0);
	return (1);
}

static int	ft_process_sign(const char *str, size_t *i, int *sign)
{
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
			*sign = -1;
		(*i)++;
	}
	return (1);
}

int	ft_atoi_strict(const char *str, int *out)
{
	long	res;
	int		sign;
	size_t	i;

	if (!str || !out)
		return (0);
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	sign = 1;
	ft_process_sign(str, &i, &sign);
	if (!str[i])
		return (0);
	res = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - '0');
		if (!ft_check_overflow(res, sign))
			return (0);
		i++;
	}
	if (str[i] != '\0')
		return (0);
	*out = (int)(res * sign);
	return (1);
}
