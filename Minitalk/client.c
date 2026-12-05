/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrhalmi <hrhalmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 01:12:02 by hrhalmi           #+#    #+#             */
/*   Updated: 2026/03/14 10:39:12 by hrhalmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_client;

void	ack_handler(int pid)
{
	(void)pid;
	g_client = 0;
}

void	end_handler(int pid)
{
	(void)pid;
	ft_printf("The signal is received !\n");
	exit(0);
}

int	send_char(int pid, char c)
{
	int	bit;

	bit = 0;
	while (bit < 8)
	{
		g_client = 1;
		if (((c >> (7 - bit)) & 1) == 0)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		bit++;
		while (g_client == 1)
			usleep(42);
	}
	return (1);
}

int	send_message(int pid, char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!send_char(pid, str[i]))
			return (exit_error("Bad PID or No acces"));
		i++;
	}
	if (!send_char(pid, '\0'))
		return (exit_error("Bad PID or No acces"));
	return (0);
}

int	main(int ac, char **av)
{
	int	pid;

	g_client = 0;
	if (ac == 3)
	{
		if (!parsing(av[1]))
			return (exit_error("PID not good"));
		pid = ft_atoi(av[1]);
		if (pid <= 0)
			return (exit_error("serveur doesnt exist"));
		if (kill(pid, 0) == -1)
			return (exit_error("serveur doesnt exist"));
		signal(SIGUSR1, ack_handler);
		signal(SIGUSR2, end_handler);
		if (!send_message(pid, av[2]))
			return (0);
	}
	else
		exit_error("please put : ./client <PID> <Message>");
	return (1);
}
