/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bot_cl.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilchahbi <ilchahbi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 19:27:24 by ilchahbi          #+#    #+#             */
/*   Updated: 2025/05/17 18:16:30 by ilchahbi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BOT_CL_HPP
#define BOT_CL_HPP

#include <string>
#include <vector>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iostream>

class FactBot
{
private:
    int sockfd;
    int reg;
	static int	sign;
    std::string nick_n;
    std::string user_n;
    std::map<std::string, std::vector<std::string> > facts;
    void	initializeFacts();

public:
    FactBot();
    ~FactBot();
    int	connectToServ(const std::string& server_ip, int port);
    void	reg_bot(const std::string& password);
	std::string extract_topic(const std::string& message);
    std::string	get_fact(const std::string& topic);
	int handle_serv_resp(const std::string& message);
	static void	sign_hand(int signum);
	void	set_nk(const std::string& nk);
    void	launch();
};

#endif