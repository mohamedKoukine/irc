/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilchahbi <ilchahbi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/15 13:23:14 by mkaoukin          #+#    #+#             */
/*   Updated: 2025/05/10 11:57:38 by ilchahbi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "ft_irc.hpp"

bool Channel::check_invited(Client &client)
{
    for (size_t i = 0; i < invited.size(); i++)
    {
        if (invited[i].get_nickname() == client.get_nickname())
            return 1;
    }
    return 0;
}
void Channel::remove_invite(Client &client)
{
    for (size_t i = 0; i < invited.size(); i++)
    {
        if (invited[i].get_nickname() == client.get_nickname())
        {
            invited.erase(invited.begin() + i);
            return ;
        }
    }
}
int Channel::get_client_size ()
{
    return clients.size();
}


void Channel::set_topic(std::string &tpc)
{
    if (tpc[0] == ':')
        tpc.erase(tpc.begin());
    else
    {
        std::istringstream iss(tpc);
        std::string ftpc;
        iss >> ftpc;
        tpc = ftpc;
    }
    topic = tpc;
}

std::string Channel::get_topic() const
{
    return topic;
}

std::string Channel::get_name_Channel() const
{
    return this->name;
}
void Channel::set_name_Channel(std::string name)
{
    this->name = name;
}
int Channel::set_clients(Client& client)
{
    for (size_t i = 0; i < clients.size(); i++)
    {
        if (clients[i].get_nickname() == client.get_nickname())
            return 0;
    }
    this->clients.push_back(client);
    return 1;
}
int Channel::found_client(std::string client, int index)
{
    for (size_t i = 0 ; (i < admin.size()) && index ; i++)
    {
        if (admin[i].get_nickname() == client)
        {
            admin.erase(admin.begin() + i);
            if (!admin.size() && clients.size() > 1)
            {
                for (size_t l = 0; l < clients.size(); l++)
                {
                    if (clients[l].get_nickname() != client)
                    {
                        admin.push_back(clients[l]);
                        index = 2;
                        break;
                    }
                }
                
            }
            break;
        }
    }
    for (size_t i = 0 ; i < clients.size() ; i++)
    {
        if (clients[i].get_nickname() == client)
        {
            if (index)
                clients.erase(clients.begin() + i);
            return index;
        }
    }
    return 0;
}
Channel::Channel(std::string name, Client& client)
{
    this->i = 0;
    this->t = 0;
    this->k = 0;
    this->l = 0;
    this->limit = 0;
    this->name = name;
    clients.push_back(client);
    admin.push_back(client);
}
std::string Channel::channel_members()
{
    std::string l_clients;
    int e = 0;
    for (size_t i = 0; i < this->admin.size(); i++)
    {
        l_clients += "@" + this->admin[i].get_nickname() + " ";
    }
    for (size_t i = 0; i < this->clients.size(); i++)
    {
        for (size_t j = 0; j < this->admin.size(); j++)
        {
            if (this->admin[j].get_nickname() == this->clients[i].get_nickname())
            {
                e = 1;
                break ;
            }
        }
        if (!e)
            l_clients += this->clients[i].get_nickname() + " ";
        e = 0;
    }
    return l_clients;
}


Channel::Channel()
{
}

Channel::~Channel()
{
}