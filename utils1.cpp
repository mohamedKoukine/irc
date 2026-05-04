/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouab <aelbouab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 11:34:11 by ilchahbi          #+#    #+#             */
/*   Updated: 2025/05/18 12:18:00 by aelbouab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_irc.hpp"

Client::Client() : reg(0), has_nick(0), has_host(0)
{
}

Client::~Client()
{
}

void    Client::add_fd(int f)
{
    fd = f;
}

void	Client::set_host(std::string ht)
{
	host = ht;
}

std::string	Client::get_host()
{
	return (host);
}

void	Client::set_real(std::string rl)
{
	real = rl;
}

std::string	Client::get_real()
{
	return (real);
}

void	Client::set_serv(std::string sv)
{
	serv = sv;
}

std::string	Client::get_serv()
{
	return (serv);
}

void    Client::add_ip(std::string ci)
{
    clientip = ci;
}

void Client::set_password(std::string ps)
{
    pass = ps;
}

std::string Client::get_password() const
{
    return pass;
}

void    Client::set_flag(int n)
{
    reg = n;
}

int Client::get_flag()
{
    return reg;
}


int Client::ret_fd()
{
    return (fd);
}

std::string Client::get_clientip()
{
    return clientip;
}


Server::Server()
{
}

Server::~Server()
{
}

void	Server::closefd()
{
	for(size_t i = 0; i < cls.size(); i++)
    {
		std::cout << "Client <" << cls[i].ret_fd() << "> Disconnected" << std::endl;
		close(cls[i].ret_fd());
	}
	if (sockfd != -1)
    {
		std::cout << "Server <" << sockfd << "> Disconnected" << std::endl;
		close(sockfd);
	}
}

void Server::freeclients(int fd)
{
	for(size_t i = 0; i < fds.size(); i++)
    {
		if (fds[i].fd == fd)
			{fds.erase(fds.begin() + i); break;}
	}
	for(size_t i = 0; i < cls.size(); i++)
    {
		if (cls[i].ret_fd() == fd)
			{cls.erase(cls.begin() + i); break;}
	}

}

void	Server::client_reply(std::string ss, int fd)
{
	int x = 0;
	x = send(fd, ss.c_str(), ss.length(), 0);
	if (!x)
	{
		std::cout << "Failed to send the message to the client" << std::endl;
	}
}

void    Server::add_client()
{
    Client  cl;
    struct sockaddr_in cl_sock;
    struct pollfd pll;
    socklen_t l;
    int     acc;
    l = sizeof(cl_sock);
    acc = accept(sockfd, (sockaddr *)&(cl_sock), &l);
    if (acc < 0)
    {
        std::cout << " (accept()) Failed !" << std::endl;
        return;
    }
    if (fcntl(acc, F_SETFL, O_NONBLOCK) == -1)
    {
        std::cout << " (fcntl()) Failed !" << std::endl;
        return;
    }
    pll.fd = acc;
    pll.events = POLLIN;
    pll.revents = 0;
    cl.add_fd(acc);
    cl.add_ip(inet_ntoa((cl_sock.sin_addr)));
    cls.push_back(cl);
    fds.push_back(pll);
    
    std::cout << "Client : " << acc << " is connected!" << std::endl;
}

void Client::set_user(const std::string &us)
{
    user = us;
}

std::string Client::get_user()
{
    return (user);
}

void Client::set_nickname(const std::string &nk)
{
    nick = nk;
}

std::string Client::get_nickname()
{
    return (this->nick);
}

void	Client::set_hasnick(int k)
{
	has_nick = k;
}

int	Client::get_hasnick()
{
	return (has_nick);
}

void	Client::set_hashost(int hh)
{
	has_host = hh;
}

int	Client::get_hashost()
{
	return (has_host);
}

std::string& Client::get_buffer()
{
	return (in_buf);
}
void	Client::append_to_buffer(const std::string& data)
{
	in_buf += data;
}

void Server::add_data(int fd, char *password, Client &cl)
{
    char buff[4096];
    
    ssize_t bytes = recv(fd, buff, sizeof(buff) - 1, 0);
    
    if (bytes <= 0)
    {
        if (bytes == 0 || (bytes == -1 && errno != EAGAIN && errno != EWOULDBLOCK))
        {
            this->quit("", fd);
        }
        return;
    }
    buff[bytes] = '\0';
    cl.append_to_buffer(std::string(buff, bytes));
    std::string& buffer = cl.get_buffer();
    size_t pos = 0;
    size_t line_end = 0;
    
    int processed_commands = 0;
    
    while ((line_end = buffer.find('\n', pos)) != std::string::npos && processed_commands < 10)
    {
        std::string line = buffer.substr(pos, line_end - pos);
        
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.pop_back();
        
        if (!line.empty())
        {
            std::string command;
            size_t cmd_end = line.find(' ');
            if (cmd_end != std::string::npos)
                command = line.substr(0, cmd_end);
            else
                command = line;
            
            for (size_t i = 0; i < command.size(); i++)
                command[i] = std::toupper(command[i]);
            
            if (!cl.get_flag())
            {
                if (command == "PASS")
                {
                    size_t pass_start = line.find(' ');
                    if (pass_start != std::string::npos && pass_start + 1 < line.size())
                    {
                        std::string received_pass = line.substr(pass_start + 1);
                        received_pass.erase(0, received_pass.find_first_not_of(' '));
                        
                        if (received_pass == std::string(password))
                        {
                            cl.set_password(received_pass);
                            cl.set_flag(1);
                            std::cout << "Client <" << fd << "> authenticated successfully.\n";
                        }
                        else
                        {
                            std::string err = ":server 464 * :Password incorrect\r\n";
                            send(fd, err.c_str(), err.size(), 0);
                            cl.set_password("");
                        }
                    }
                    else
                    {
                        std::string err = ":server 461 PASS :Wrong number of parameters\r\n";
                        send(fd, err.c_str(), err.size(), 0);
                    }
                }
                else
                {
                    std::string err = ":server 464 * :Password required before other commands\r\n";
                    send(fd, err.c_str(), err.size(), 0);
                }
            }
            else if (command == "NICK" && !cl.get_hasnick())
            {
                size_t nick_start = line.find(' ');
                if (nick_start != std::string::npos && nick_start + 1 < line.size())
                {
                    std::string nickname = line.substr(nick_start + 1);
                    nickname.erase(0, nickname.find_first_not_of(' '));
                    
                    int k = 0;
                    while (nickname[k])
                    {
                        if (!std::isalnum(nickname[k]) && nickname[k] != '\r' && nickname[k] != '\n')
                        {
                            k = -1;
                            break;
                        }
                        k++;
                    }
                    if (nickname.empty() || k < 0)
                    {
                        std::string err = ":server 431 * :No nickname given\r\n";
                        send(fd, err.c_str(), err.size(), 0);
                    }
                    else
                    {
                        bool nickname_in_use = false;
                        for (size_t j = 0; j < cls.size(); j++)
                        {
                            if (cls[j].get_nickname() == nickname && cls[j].ret_fd() != fd)
                            {
                                nickname_in_use = true;
                                break;
                            }
                        }
                        
                        if (nickname_in_use)
                        {
                            std::string err = ":server 433 * :Nickname is already in use\r\n";
                            send(fd, err.c_str(), err.size(), 0);
                        }
                        else
                        {
                            cl.set_nickname(nickname);
                            cl.set_hasnick(1);
                            std::cout << "Client <" << fd << "> set NICK: " << nickname << std::endl;
                            
                            if (cl.get_hashost())
                            {
                                client_reply(RPL_WELCOME(cl.get_nickname(), cl.get_host()), fd);
                                client_reply(RPL_YOURHOST(cl.get_nickname(), cl.get_host()), fd);
                                client_reply(RPL_CREATED(cl.get_nickname(), cl.get_host()), fd);
                                client_reply(RPL_MYINFO(cl.get_nickname(), cl.get_host()), fd);
                            }
                        }
                    }
                }
                else
                {
                    std::string err = ":server 461 NICK :Wrong number of parameters\r\n";
                    send(fd, err.c_str(), err.size(), 0);
                }
            }
            else if (command == "USER" && !cl.get_hashost())
            {
                std::vector<std::string> args;
                size_t arg_start = line.find(' ');
                if (arg_start != std::string::npos)
                {
                    size_t pos = arg_start + 1;
                    while (pos < line.size())
                    {
                        while (pos < line.size() && line[pos] == ' ')
                            pos++;
                        if (pos >= line.size())
                            break;
                        
                        size_t end;
                        if (line[pos] == ':')
                        {
                            args.push_back(line.substr(pos + 1));
                            break;
                        }
                        
                        end = line.find(' ', pos);
                        if (end == std::string::npos)
                            end = line.size();
                        
                        args.push_back(line.substr(pos, end - pos));
                        pos = end + 1;
                    }
                }
                
                if (args.size() != 4)
                {
                    std::string err = ":server 461 USER :Not enough parameters\r\n";
                    send(fd, err.c_str(), err.size(), 0);
                }
                else
                {
                    cl.set_user(args[0]);
                    cl.set_host(args[1]);
                    cl.set_serv(args[2]);
                    cl.set_real(args[3]);
                    cl.set_hashost(1);
                    
                    std::cout << "Client <" << fd << "> set USER: " << args[0]
                        << " HOST: " << args[1]
                        << " SERV: " << args[2]
                        << " REAL: " << args[3] << std::endl;
                    
                    if (cl.get_hasnick())
                    {
                        client_reply(RPL_WELCOME(cl.get_nickname(), cl.get_host()), fd);
                        client_reply(RPL_YOURHOST(cl.get_nickname(), cl.get_host()), fd);
                        client_reply(RPL_CREATED(cl.get_nickname(), cl.get_host()), fd);
                        client_reply(RPL_MYINFO(cl.get_nickname(), cl.get_host()), fd);
                    }
                }
            }
            else if (cl.get_hashost() && cl.get_hasnick())
            {
                commands(command, line, fd);
            }
            else
            {
                std::string str = ERR_UNKNOWNCOMMAND(command);
                send(fd, str.c_str(), str.size(), 0);
            }
            
            processed_commands++;
        }
        
        pos = line_end + 1;
    }
    if (pos > 0)
        buffer.erase(0, pos);
}

void    Server::launch_sock(int p)
{
    struct  pollfd  pl;
    struct  sockaddr_in sk;
    int     n;

    this->port = p;
    n = 1;
    sk.sin_family = AF_INET;
    sk.sin_port = htons(port);
    sk.sin_addr.s_addr = INADDR_ANY;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        throw(std::runtime_error("Socket Creation Failed !"));
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &n, sizeof(n)) == -1)
	{
		close (sockfd);
        throw(std::runtime_error("Socket Option Failed !"));
	}
    if (fcntl(sockfd, F_SETFL, O_NONBLOCK) == -1)
	{
		close (sockfd);
        throw(std::runtime_error("fcntl() Failed !"));
	}
    if (bind(sockfd, (struct sockaddr *)&sk, sizeof(sk)) == -1)
	{
		close (sockfd);
        throw(std::runtime_error("bind() Failed !"));
	}
    if (listen(sockfd, SOMAXCONN) == -1)
	{
		close (sockfd);
        throw(std::runtime_error("listen() Failed !"));
	}
    pl.fd = sockfd;
    pl.events = POLLIN;
    pl.revents = 0;
    fds.push_back(pl);
}

void    Server::launch_serv(char *pss)
{
    size_t n;
     while (Server::sign == 0)
    {
        if ((poll(&fds[0],fds.size(),-1) == -1) && Server::sign == 0)
            std::cout << " (poll()) Failed !" << std::endl, _exit(1);
        n = 0;
        if (fds[0].revents == POLL_IN)
        {
            add_client();
            continue;
        }
        while (n < fds.size())
        {
            if (fds[n].revents & (POLL_IN | POLL_HUP))
                add_data(fds[n].fd, pss, get_client(fds[n].fd));
            n++;
        }
    }

    std::cout << "Server shutting down, closing all sockets..." << std::endl;
    closefd();
}
