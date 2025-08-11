#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <stdio.h>

void	ft_write(char *str)
{
	while (*str != '\0')
	{
		write(1, str, 1);
		str++;
	}
}

void	ft_converse(int *PID, int nb)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		if (nb % 2 == 0)
			kill(*PID, SIGUSR1);
		if (nb % 2 == 1)
			kill(*PID, SIGUSR2);
		nb = nb / 2;
		usleep(100);
		i--;
	}
}

int	main(int argc, char *argv[])
{
	int		PID = atoi(argv[1]);
	char	*text = argv[2];
	if (argc != 3)
	{
		printf("error");
	}
	while (*text != '\0')
	{
		ft_converse(&PID, *text);
		ft_write("\n");
		text++;
	}
}
