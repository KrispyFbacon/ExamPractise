/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_popen.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frbranda <frbranda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 15:19:29 by frbranda          #+#    #+#             */
/*   Updated: 2025/10/22 14:25:11 by frbranda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int ft_popen(const char *file, char *const argv[], char type)
{
	int		fd[2];
	pid_t	pid;

	if (!file || !(*argv))
		return (-1);
	if (type != 'r' && type != 'w')
		return (-1);
	printf ("Here\n");
	if (pipe(fd) == -1)
		return (-1);
	pid = fork();
	if (pid == -1)
	{
		close (fd[0]);
		close (fd[1]);
		return(-1);
	}
	if (pid == 0)
	{
		if (type == 'r')
		{
			close (fd[0]);
			dup2(fd[1], STDOUT_FILENO);
			close (fd[1]);
		}
		else if (type == 'w')
		{
			close (fd[1]);
			dup2(fd[0], STDIN_FILENO);
			close (fd[0]);
		}
		else
			exit (-1);
		execvp(file, argv);
		exit (-1);
	}
	wait (NULL);
	if (type == 'r')
	{
		close (fd[1]);
		return (fd[0]);
	}
	else if (type == 'w')
	{
		close (fd[0]);
		return (fd[1]);
	}
	return (-1);
}

// Given main (but updated by me)
int main(void)
{
	int		fd;
	char	buf;
	
	fd = ft_popen("ls", (char *const []){"ls", NULL}, 'w');
	if (fd == -1)
	{
		printf("Error\n");
		return (1);
	}
	while (read(fd, &buf, 1) > 0)
		write(STDOUT_FILENO, &buf, 1);
	close (fd);
	return (0);
}