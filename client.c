/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ouamarko <marvin@42.fr>                  +#+  +:+       +#+          */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 14:15:23 by ouamarko        #+#    #+#               */
/*   Updated: 2025/11/16 16:45:12 by ouamarko       ###   ########.fr         */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static int	ft_send_char(pid_t pid, unsigned char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		if (((c >> bit) & 1) == 0)
		{
			if (kill(pid, SIGUSR1) == -1)
				return (0);
		}
		else
		{
			if (kill(pid, SIGUSR2) == -1)
				return (0);
		}
		usleep(80);
		bit--;
	}
	return (1);
}

static int	ft_send_message(pid_t pid, char *msg)
{
	size_t	i;

	i = 0;
	while (msg[i])
	{
		if (!ft_send_char(pid, (unsigned char)msg[i]))
			return (0);
		i++;
	}
	if (!ft_send_char(pid, '\0'))
		return (0);
	return (1);
}

static int	ft_validate_pid(char *pid_str, pid_t *pid)
{
	int	pid_i;

	if (!ft_is_only_digits(pid_str)
		|| !ft_atoi_strict(pid_str, &pid_i) || pid_i <= 0)
		return (0);
	*pid = (pid_t)pid_i;
	return (1);
}

int	main(int argc, char **argv)
{
	pid_t	pid;

	if (argc != 3)
	{
		ft_putstr_fd("Usage: ./client <server_pid> <message>\n", 2);
		return (1);
	}
	if (!ft_validate_pid(argv[1], &pid))
	{
		ft_putstr_fd("Error: PID invalid\n", 2);
		return (1);
	}
	if (!ft_send_message(pid, argv[2]))
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	return (0);
}
