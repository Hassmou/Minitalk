/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrhalmi <hrhalmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 01:11:58 by hrhalmi           #+#    #+#             */
/*   Updated: 2026/03/14 10:57:44 by hrhalmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	fill_bits(int *bit, char *c, int sig)
{
	if (*bit < 8)
	{
		*c = *c << 1;
		if (sig == SIGUSR2)
			*c = *c | 1;
		(*bit)++;
	}
}

void	str_end(pid_t *client_pid)
{
	write(1, "\n", 1);
	kill(*client_pid, SIGUSR2);
}

void	action(int sig, siginfo_t *info, void *oldinfo)
{
	static int		bit;
	static char		c;
	static pid_t	client_pid;
	static pid_t	verif_pid;

	client_pid = info->si_pid;
	if (verif_pid != client_pid)
	{
		bit = 0;
		c = 0;
	}
	verif_pid = client_pid;
	(void)oldinfo;
	if (bit < 8)
		fill_bits(&bit, &c, sig);
	if (bit == 8)
	{
		if (c == '\0')
			str_end(&client_pid);
		else
			write(1, &c, 1);
		c = 0;
		bit = 0;
	}
	kill(client_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	info;
	int					pid;

	pid = getpid();
	ft_printf("PID = %d\n", pid);
	info.sa_sigaction = &action;
	info.sa_flags = SA_SIGINFO | SA_RESTART;
	sigemptyset(&info.sa_mask);
	sigaddset(&info.sa_mask, SIGUSR1);
	sigaddset(&info.sa_mask, SIGUSR2);
	sigaction(SIGUSR1, &info, NULL);
	sigaction(SIGUSR2, &info, NULL);
	while (1)
		pause();
	return (0);
}

// struct sigaction
// {
//     void     (*sa_handler)(int);
//     void     (*sa_sigaction)(int, siginfo_t *, void *);
//     sigset_t   sa_mask;
//     int        sa_flags;
//     void     (*sa_restorer)(void);
// };

// if (bit < 8)
// {
//   if (sig == SIGUSR1)
//       write(1, "0", 1);
//   else
//       write(1, "1", 1);
//   bit++;
// }
// if (bit == 8)
// {
//   write(1, "\n", 1);
//   bit = 0;
// }