/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   comands_k.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouab <aelbouab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/17 15:13:35 by mkaoukin          #+#    #+#             */
/*   Updated: 2025/05/18 12:30:27 by aelbouab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_irc.hpp"

void Server::set_and_perror(int i, Client &client, std::string& channel)
{
    if (channels[i].set_clients(client))
    {
        std::string hostname = client.get_nickname() + "!" + client.get_user();
        prv_msg(RPL_JOINMSG(hostname,client.get_clientip(), channels[i].get_name_Channel()), channel, -1, 1);
        prv_msg(RPL_NAMREPLY(client.get_nickname(), channel, channels[i].channel_members()), client.get_nickname(),-1, 1);
        prv_msg(RPL_ENDOFNAMES(client.get_nickname(), channel), client.get_nickname(),-1, 1);
        if (channels[i].get_topic().empty())
            prv_msg(RPL_NOTOPIC(client.get_nickname(), channel), client.get_nickname(),-1, 1);
        else
            prv_msg(RPL_TOPIC(client.get_nickname(),channel, channels[i].get_topic()),channel,-1,1);
    }
    else
        prv_msg(ERR_USERONCHANNEL(client.get_nickname(), channel), client.get_nickname(),-1, 1);
}

void Server::part_funtion(std::string channel, std::string reason, int fd)
{
    if (reason[0] == ':')
        reason.erase(reason.begin());
    else
    {
        std::istringstream iss(reason);
        std::string freason;
        iss >> freason;
        reason = freason;
    }
    Client &client = get_client(fd);
    if (channel.empty())
        return prv_msg(ERR_NEEDMOREPARAMS(static_cast<std::string>("PART")),client.get_nickname(),-1,1);
    for (size_t i = 0; i < channel.length(); i++)
    {
        size_t l = channel.find("," , i);
        if (l > channel.length())
            l = channel.length();
        std::string c = channel.substr(i , l - i);
        i = l;
        if (c[0] == '#' && c[1])
        {
            for (size_t e = 0; e < this->channels.size(); e++)
            {
                if (this->channels[e].get_name_Channel() == c)
                {
                    l = -2;
                    int index;
                    if ((index = this->channels[e].found_client(client.get_nickname(), 1)))
                    {
                        if (index == 2)
                            this->prv_msg(RPL_UMODEIS(client.get_nickname(), c, "+o", this->channels[e].get_admin()[0].get_nickname()), c, -1, 1);
                        if (!this->channels[e].get_client_size())
                        {
                            this->channels.erase(this->channels.begin() + e);
                            prv_msg(RPL_PART(client.get_nickname(), c, reason),client.get_nickname(),-1, 1);
                        }
                        else
                        {
                            prv_msg(RPL_PART(client.get_nickname(), c, reason),client.get_nickname(),-1, 1);
                            prv_msg(RPL_PART(client.get_nickname(), c, reason),c,-1, 1);
                        }
                    }
                    else
                        prv_msg(ERR_NOTONCHANNEL(client.get_nickname(), c),client.get_nickname(),-1, 1);
                    break;
                }
            }
            if (l != (size_t) -2)
                prv_msg(ERR_NOSUCHCHANNEL(c),client.get_nickname(),-1, 1);
        }
        else 
           prv_msg(ERR_NOSUCHCHANNEL(c),client.get_nickname(),-1, 1);

    }
}

void Server::topic_funtion(std::string channel, std::string topic,int fd)
{
    Client &client = get_client(fd);
    if (channel.empty())
        return prv_msg(ERR_NEEDMOREPARAMS(static_cast<std::string>("TOPIC")),client.get_nickname(),-1,1);
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i].get_name_Channel() == channel)
        {
            if (!no_one(channels[i].get_channel_cl(),client.get_nickname()))
            {
                if (!topic.empty())
                {
                    if (channels[i].get_t())
                    {
                        if (!no_one(channels[i].get_admin(),client.get_nickname()))
                        {
                            channels[i].set_topic(topic);
                            prv_msg(RPL_TOPIC(client.get_nickname(),channel, channels[i].get_topic()),channel,-1,1);
                        }
                        else
                            prv_msg(ERR_CHANOPRIVSNEEDED(channel),client.get_nickname(),-1,1);
                    }
                    else
                    {
                        channels[i].set_topic(topic);
                        prv_msg(RPL_TOPIC(client.get_nickname(),channel, channels[i].get_topic()),channel,-1,1);
                    }
                }
                else
                {
                    if (!channels[i].get_topic().empty())
                        prv_msg(RPL_TOPIC(client.get_nickname(),channel, channels[i].get_topic()),client.get_nickname(),-1,1);
                    else
                        prv_msg(RPL_NOTOPIC(client.get_nickname(),channel),client.get_nickname(),-1,1);
                }
            }
            else
                prv_msg(ERR_NOTONCHANNEL(client.get_nickname(),channel),client.get_nickname(),-1,1);
            return ;
        }
    }
    prv_msg(ERR_NOSUCHCHANNEL(channel),client.get_nickname(),-1,1);
}

int Server::found_channel(std::string& channel, std::string& psw, int& fd)
{
    Client &client = get_client(fd);
    for (size_t i = 0; i < this->channels.size(); i++)
    {
        if (channels[i].get_name_Channel() == channel)
        {
            if (!channels[i].get_lm() || (channels[i].get_lm() > channels[i].get_client_size()))
            {
                if (channels[i].get_i())
                {
                    if (channels[i].check_invited(client))
                    {
                        if (channels[i].get_k())
                        {
                            if (channels[i].get_pass() == psw)
                            {
                                set_and_perror(i, client, channel);
                                channels[i].remove_invite(client);
                            }
                            else if (psw[0])
                                prv_msg(ERR_PASSWDMISMATCH(channel), client.get_nickname(),-1, 1);  
                            else
                                prv_msg(ERR_BADCHANNELKEY(channel), client.get_nickname(),-1, 1);
                        }
                        else
                            set_and_perror(i, client, channel);
                    }
                    else
                        prv_msg(ERR_INVITEONLYCHAN(client.get_nickname(), channel), client.get_nickname(),-1, 1);
                }
                else if (channels[i].get_k())
                {
                    if (channels[i].get_pass() == psw)
                        set_and_perror(i, client, channel);
                    else if (psw[0])
                        prv_msg(ERR_PASSWDMISMATCH(channel), client.get_nickname(),-1, 1);  
                    else
                        prv_msg(ERR_BADCHANNELKEY(channel), client.get_nickname(),-1, 1);  

                                                
                }
                else
                    set_and_perror(i, client, channel);
            }
            else
                prv_msg(ERR_CHANNELISFULL(client.get_nickname(),channel), client.get_nickname(),-1, 1);  
            return 1;
        }
    }
    return 0;
}

Client& Server::get_client(int fd)
{
    size_t l = 0;
    for (size_t i = 0; i < cls.size(); i++)
    {
        if (cls[i].get_fd() == fd)
        {
            l = i;
            break;   
        }
    }
    return  cls[l];
}

void Server::create_channel (std::string data, int fd)
{
    std::istringstream iss(data);
    std::string channel;
    std::string psw;
    std::string p;
    iss >> channel;
    iss >> psw;
    size_t j = 0;
    size_t k = 0;
    if (channel.empty())
        return prv_msg(ERR_NEEDMOREPARAMS(static_cast<std::string>("JOIN")),get_client(fd).get_nickname(),-1,1);
    for (size_t i = 0; i < channel.length(); i++)
    {
        p.clear();
        p = '\0';
        if (k <= psw.length())
        {
            k = psw.find("," , j);
            if (k > psw.length())
                k = psw.length();
            p = psw.substr(j , k - j);
            j = ++k;
        }
        size_t l = channel.find("," , i);
        if (l > channel.length())
            l = channel.length();
        std::string c = channel.substr(i , l - i);
        i = l;
        if (c[0] == '#' && c[1])
        {
            if (!found_channel(c, p,fd))
            {
                Client &client = get_client(fd);
                Channel channel(c,client);
                this->channels.push_back(channel);
                std::string hostname = client.get_nickname() + "!" + client.get_user();
                prv_msg(RPL_JOINMSG(hostname,client.get_clientip(), c), c, -1, 1);
                prv_msg(RPL_NAMREPLY(client.get_nickname(), c, "@" + client.get_nickname()), client.get_nickname(),-1, 1);
                prv_msg(RPL_ENDOFNAMES(client.get_nickname(), c), client.get_nickname(),-1, 1);
            }
        }
        else 
            prv_msg(ERR_NOSUCHCHANNEL(c),get_client(fd).get_nickname(),-1, 1);
    }

}
