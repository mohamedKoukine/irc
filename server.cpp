/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkaoukin <mkaoukin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 10:51:21 by ilchahbi          #+#    #+#             */
/*   Updated: 2025/05/14 12:47:36 by mkaoukin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_irc.hpp"

int Server::sign = 0;

void Server::SignalHandler(int signum)
{
	(void)signum;
	std::cout << std::endl << "Signal Received!" << std::endl;
	Server::sign = 1;
}

int	check_av(char *s)
{
	for (int n = 0; s[n]; n++)
	{
		if (!std::isdigit(s[n]))
			return (0);
	}
	return (1);
}

int	check_pass(char *s)
{
	int n = 0;
	if (s[0] == '\0')
			return (0);
	while (s[n])
	{
		if (s[n] == 32 || (s[n] >= 9 && s[n] <= 13))
			return (0);
		n++;
	}
	return (1);
}

int main(int ac, char **av)
{
    Server  server;
    int     p;
    
    if (ac != 3)
    {
        std::cout << "Worng Number Of Arguments!!!" << std::endl;
        return (1);
    }
	if (!check_av(av[1]))
		return (std::cout << "Port Number Contain a Character!!!" << std::endl, 1);
    p = std::atoi(av[1]);
    if (p < 1024|| p > 65535)
        return (std::cout << "Invalid Port Number!!!" << std::endl, 1);
	if (!check_pass(av[2]))
		return (std::cout << "Invalid Password Parameter!!!" << std::endl, 1);
    std::cout << "/............SERVER INITIATED............/" << std::endl;
    try
    {
        signal(SIGINT, Server::SignalHandler);
		signal(SIGQUIT, Server::SignalHandler);
        signal(SIGPIPE, SIG_IGN);
        server.launch_sock(p);
        server.launch_serv(av[2]);
    }
    catch(const std::exception& e)
    {
        server.closefd();
        std::cerr << e.what() << std::endl;
        return (1);
    }
    return (0);
}
