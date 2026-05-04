/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bot_cl.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouab <aelbouab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 19:29:01 by ilchahbi          #+#    #+#             */
/*   Updated: 2025/05/18 11:32:24 by aelbouab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bot_cl.hpp"

int FactBot::sign = 0;

FactBot::FactBot() : sockfd(-1), reg(0), nick_n("\0"), user_n("FactbBot")
{
    initializeFacts();
}

FactBot::~FactBot()
{
    if (sockfd != -1)
	{
        std::cout << "Closing socket " << sockfd << std::endl;
        close(sockfd);
        sockfd = -1;
    }
}

void	FactBot::set_nk(const std::string& nk)
{
	nick_n = nk;
}

void	FactBot::initializeFacts()
{
    facts["science"].push_back("The speed of light is approximately 299,792 kilometers per second.");
    facts["science"].push_back("Water is made up of two hydrogen atoms and one oxygen atom (H₂O).");
    facts["science"].push_back("The Earth's core is primarily composed of iron and nickel.");

    facts["history"].push_back("The Great Wall of China is over 13,000 miles long.");
    facts["history"].push_back("The ancient city of Rome was founded in 753 BC.");
    facts["history"].push_back("The first moon landing occurred on July 20, 1969.");

    facts["technology"].push_back("The first computer programmer was Ada Lovelace in the 1840s.");
    facts["technology"].push_back("The first electronic computer, ENIAC, weighed over 27 tons.");
    facts["technology"].push_back("The iPhone was introduced by Steve Jobs in 2007.");

    facts["space"].push_back("A day on Venus is longer than a year on Venus.");
    facts["space"].push_back("The Sun makes up 99.86% of the mass in our solar system.");
    facts["space"].push_back("There are more stars in the universe than grains of sand on Earth.");

    facts["cars"].push_back("The first car was invented by Karl Benz in 1886.");
    facts["cars"].push_back("The fastest production car in the world is the Bugatti Chiron Super Sport 300+, with a top speed of 304 mph (490 km/h).");
    facts["cars"].push_back("The Ford Model T, introduced in 1908, was the first car to be mass-produced on an assembly line.");
}

int FactBot::connectToServ(const std::string& server_ip, int port)
{
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
	{
        std::cerr << "Error creating socket" << std::endl;
        return (0);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0)
	{
        std::cerr << "Invalid address/Address not supported" << std::endl;
        return (0);
    }

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
	{
        std::cerr << "Connection failed" << std::endl;
        return (0);
    }

    std::cout << "Connected to server at " << server_ip << ":" << port << std::endl;
    return (1);
}

int FactBot::handle_serv_resp(const std::string& message)
{
    if (message.find("433 *") != std::string::npos)
	{
        std::cout << "Nickname in use\r\n" << std::endl;
		sign = 1;
        return (1);
    }
	if (message.find("464 *") != std::string::npos)
	{
		std::cerr << "Password incorrect\r\n";
		sign = 1;
		return (1);
	}
    if (message.find("001") != std::string::npos)
	{
        reg = 1;
        std::cout << "Successfully registered as " << nick_n << std::endl;
    }
    
    return 0;
}

void	FactBot::reg_bot(const std::string& password)
{
    std::string pass_msg = "PASS " + password + "\r\n";
    std::string nick_msg = "NICK " + nick_n + "\r\n";
    std::string user_msg = "USER " + user_n + " 0 * :IRC Fact Bot\r\n";

    send(sockfd, pass_msg.c_str(), pass_msg.length(), 0);
    send(sockfd, nick_msg.c_str(), nick_msg.length(), 0);
    send(sockfd, user_msg.c_str(), user_msg.length(), 0);
}

std::string FactBot::get_fact(const std::string& topic)
{
    std::string lowercase_topic = topic;
    if (topic.empty())
        return ("Please Try: science, history, technology, space, cars");
    for (size_t i = 0; i < lowercase_topic.length(); ++i)
        lowercase_topic[i] = tolower(lowercase_topic[i]);
    if (facts.find(lowercase_topic) != facts.end() && !facts[lowercase_topic].empty())
	{
        srand(time(0));
        int random_index = rand() % facts[lowercase_topic].size();
        return (facts[lowercase_topic][random_index]);
    }
    
    return ("Sorry, I don't have facts about '" + topic + "'. Try: science, history, technology, space, cars");
}

std::string FactBot::extract_topic(const std::string& message)
{
    size_t cmd_start = message.find("!fact ");
    if (cmd_start == std::string::npos)
        return ("");

    size_t topic_start = cmd_start + 6;
    size_t topic_end = message.find_first_of(" \r\n", topic_start);
    
    if (topic_end == std::string::npos)
        return message.substr(topic_start);
    
    return (message.substr(topic_start, topic_end - topic_start));
}

void	FactBot::sign_hand(int signum)
{
    (void)signum;
    FactBot::sign = 1;
    std::cout << "\nSignal received, shutting down..." << std::endl;
}

void FactBot::launch()
{
	signal(SIGINT, FactBot::sign_hand);
    signal(SIGQUIT, FactBot::sign_hand);
    struct pollfd fds[1];
    fds[0].fd = sockfd;
    fds[0].events = POLLIN;

    char buffer[4096];
    std::cout << "------------------------------------------------------------------------" << std::endl;
	std::cout << "Welcome TO IRC_BOT , to get a fact from specefic topics  ['science', 'history', 'technology', 'space', 'cars']  use commands:\nin LimeChat -> PRIVMSG factbot !fact `topic`\nin netCat -> PRIVMSG factbot :!fact `topic`" << std::endl;
	std::cout << "------------------------------------------------------------------------" << std::endl;
	while (!sign)
	{
        int ret = poll(fds, 1, 5000);
        
        if (ret < 0)
		{
            std::cerr << "Poll error" << std::endl;
            break;
        }
        else if (ret == 0)
            continue;
        
        if (fds[0].revents & POLLIN)
		{
            ssize_t bytes = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0)
			{
                std::cerr << "Connection closed by server" << std::endl;
                break;
            }
            buffer[bytes] = '\0';
            std::string message(buffer);
			 if (!reg)
			{
                handle_serv_resp(message);
                continue;
            }
            size_t privmsg_pos = message.find("PRIVMSG ");
            if (privmsg_pos != std::string::npos)
			{
                size_t from_pos = message.find(':', 1);
                size_t msg_start = message.find(':', privmsg_pos);
                
                if (from_pos != std::string::npos && msg_start != std::string::npos)
				{
                    std::string from = message.substr(1, message.find('!', 1) - 1);
                    std::string content = message.substr(msg_start + 1);
                    
                    if (content.size() >= 2 && content.substr(content.size() - 2) == "\r\n")
                        content = content.substr(0, content.size() - 2);
                    
                    if (content.find("!fact ") == 0)
					{
                        std::string topic = extract_topic(content);
                        if (!topic.empty())
						{
                            std::string fact = get_fact(topic);
                            std::string response = "PRIVMSG " + from + " :" + fact + "\r\n";
                            send(sockfd, response.c_str(), response.length(), 0);
                        }
                        else
                        {
                            std::string rep = "Please Try: science, history, technology, space, cars\r\n";
                            send(sockfd, rep.c_str(), rep.size(), 0);
                        }
                    }
                    else
                    {
                        std::string rep = "Please Try '!fact: ' and one of: science, history, technology, space, cars\r\n";
                        send(sockfd, rep.c_str(), rep.size(), 0);
                    }
                }
            }
        }
    }
	std::cout << "Bot Is TERMINATED!! ADIOS..." << std::endl;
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

int main(int argc, char** argv)
{
    if (argc != 5)
	{
        std::cerr << "Error! -> Usage is: " << argv[0] << " <server_ip> <port> <password> <nickname>" << std::endl;
        return (1);
    }

    FactBot bot;
	if (!check_av(argv[2]))
		return (std::cout << "Invalid Port Number!!!" << std::endl, 1);
    int port = atoi(argv[2]);
    if (port < 1024|| port > 65535)
        return (std::cout << "Invalid Port Number!!!" << std::endl, 1);
	int k = 0;
    while (argv[4][k])
    {
        if (!std::isalnum(argv[4][k]) && argv[4][k] != '\r' && argv[4][k] != '\n' && argv[4][k] != '_')
        {
            k = -1;
            break;
        }
        k++;
    }
	if (k < 0 || argv[4][0] == '\0')
	{
		std::cerr << "No nickname given\r\n";
		return (1);
	}
    if (!bot.connectToServ(argv[1], port))
	{
		std::cerr << "Error! Cannot Connect To The Server" << std::endl;
        return (1);
    }
    bot.set_nk(argv[4]);
    bot.reg_bot(argv[3]);
    bot.launch();
    
    return 0;
}