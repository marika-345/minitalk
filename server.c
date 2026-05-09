/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgumberi <mgumberi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 14:50:00 by mgumberi          #+#    #+#             */
/*   Updated: 2026/05/09 14:50:00 by mgumberi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	put_pid(int pid)
{
	char	buf[12];
	int		i;

	i = 11;
	buf[i--] = '\n';
	if (pid == 0)
		buf[i--] = '0';
	while (pid > 0)
	{
		buf[i--] = '0' + (pid % 10);
		pid /= 10;
	}
	write(1, &buf[i + 1], 11 - i);
}

void	handler(int sig, siginfo_t *info, void *context)
{
	static unsigned char	c = 0;
	static int				bit_index = 0;
	int						bit;

	(void)context;
	if (sig == SIGUSR2)
		bit = 1;
	else
		bit = 0;
	c |= (bit << bit_index);
	bit_index++;
	if (bit_index == 8)
	{
		write(1, &c, 1);
		c = 0;
		bit_index = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	t_sigaction	sa;

	put_pid(getpid());
	sa.sa_sigaction = handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
