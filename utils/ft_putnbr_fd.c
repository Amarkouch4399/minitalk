/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ouamarko <marvin@42.fr>                  +#+  +:+       +#+          */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:31:28 by ouamarko        #+#    #+#               */
/*   Updated: 2025/11/16 13:35:10 by ouamarko       ###   ########.fr         */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static void	ft_putnbr_rec(long n, int fd)
{
	char	c;

	if (n >= 10)
		ft_putnbr_rec(n / 10, fd);
	c = (char)('0' + (n % 10));
	ft_putchar_fd(c, fd);
}

void	ft_putnbr_fd(int n, int fd)
{
	long	ln;

	ln = n;
	if (ln < 0)
	{
		ft_putchar_fd('-', fd);
		ln = -ln;
	}
	ft_putnbr_rec(ln, fd);
}
