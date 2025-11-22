/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ouamarko <marvin@42.fr>                  +#+  +:+       +#+          */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 14:10:15 by ouamarko        #+#    #+#               */
/*   Updated: 2025/11/16 16:40:08 by ouamarko       ###   ########.fr         */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static void	ft_handle_signal(int signo, siginfo_t *info, void *ucontext)
{
	static unsigned char	current_byte = 0;
	static int				bit_index = 0;

	(void)ucontext;
	(void)info;
	if (signo == SIGUSR2)
		current_byte |= (1 << (7 - bit_index));
	bit_index++;
	if (bit_index == 8)
	{
		if (current_byte == '\0')
			ft_putchar_fd('\n', 1);
		else
			ft_putchar_fd((char)current_byte, 1);
		current_byte = 0;
		bit_index = 0;
	}
}

int	main(void)
{
	struct sigaction	sa;
	pid_t				pid;

	pid = getpid();
	ft_putstr_fd("Server PID: ", 1);
	ft_putnbr_fd((int)pid, 1);
	ft_putchar_fd('\n', 1);
	sa.sa_sigaction = ft_handle_signal;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		ft_putstr_fd("sigaction error\n", 2);
		return (1);
	}
	while (1)
		pause();
	return (0);
}
