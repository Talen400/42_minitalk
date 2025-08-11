#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void	ft_write(char *str)
{
	while (*str != '\0')
	{
		write(1, str, 1);
		str++;
	}
}

void	handler(int signum, siginfo_t *info, void *context)
{
	if (signum == SIGUSR1)
		write(1, "0", 1);
	if (signum == SIGUSR2)
		write(1, "1", 1);
}

int main (void)
{
	struct sigaction sa;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR2);
	sa.sa_sigaction = handler;
	sa.sa_flags = SA_SIGINFO;

	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		return (1);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		return (1);
	printf("Server on! ID: %d\n", getpid());
	while (1)
	{
		sleep(1);
	}
}
