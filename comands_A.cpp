/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   comands_A.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouab <aelbouab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 12:42:53 by aelbouab          #+#    #+#             */
/*   Updated: 2025/05/18 13:05:53 by aelbouab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_irc.hpp"

std::string up_com(const std::string& com)
{
	std::string result = com;
	for (size_t i = 0; i < result.length(); ++i)
	{
		result[i] = std::toupper(result[i]);
	}
	return (result);
}

std::string Client::get_Cip() {
	return (this->clientip);
}

int Client::get_fd() {
	return (this->fd);
}

std::vector<Client> Server::get_cls_V()
{
	return this->cls;
}

std::vector<Client>& Channel::get_channel_cl()
{
	return (this->clients);
}

std::vector<Client>& Channel::get_admin()
{
	return (this->admin);
}

std::vector<Client>& Channel::get_invited()
{
	return (this->invited);
}

void Channel::set_admin(Client &client)
{
	for (size_t i = 0; i < admin.size(); i++)
	{
		if (admin[i].get_nickname() == client.get_nickname())
			return ;
	}
	this->admin.push_back(client);
}

void Channel::set_invited(Client &inv)
{
	for (size_t i = 0; i < invited.size(); i++)
	{
		if (invited[i].get_nickname() == inv.get_nickname())
			return ;
	}
	this->invited.push_back(inv);
}

void Channel::set_pass(std::string pwd)
{
	this->pass = pwd;
}

void Channel::set_i(bool vl)
{
	this->i = vl;
}

void Channel::set_t(bool vl)
{
	this->t = vl;
}

void Channel::set_k(bool vl)
{
	this->k = vl;
}

void Channel::set_l(bool vl)
{
	this->l = vl;
}

void Channel::set_limit(int lm)
{
	this->limit = lm;
}

std::string Channel::get_topic() {
	return this->topic;
}

std::string Channel::get_pass(){
	return this->pass;
}

void Channel::clear_pass() {
	this->pass.clear();
	this->pass.push_back('\0');
}

bool Channel::get_i() {
	return this->i;
}

bool Channel::get_t() {
	return this->t;
}

bool Channel::get_k() {
	return this->k;
}

bool Channel::get_l() {
	return this->l;
}

int Channel::get_lm() {
	return this->limit;
}

std::string remove_first(std::string s)
{
	for (int i = 0; s[i] ; i++)
	{
		if (s[i] == ' ' || s[i] =='\t')
		{
			while (s[i] == ' ' || s[i] =='\t')
				i++;
			return(s.substr(i, s.size() - i));
		}
	}
	return "";
}
int non_digit(const char *limit)
{
	while (*limit)
	{
		if (!std::isdigit(*limit))
			return 1;
		limit++;
	}
	return 0;
}

int already_on(Channel &ch, std::string one)
{
	std::vector<Client>& cl =  ch.get_channel_cl();
	for (size_t i = 0; i < cl.size(); i++)
	{
		if (cl[i].get_nickname() == one)
			return 1;
	}
	return 0;
}

int no_channel(std::vector<Channel> &ch, std::string ch_name)
{
	for (size_t i = 0; i < ch.size(); i++)
	{
		if (ch[i].get_name_Channel() == ch_name)
			return 0;
	}
	return 1;
}

int no_one(std::vector<Client> &cl, std::string one)
{
	for (size_t i = 0; i < cl.size(); i++)
	{
		if (cl[i].get_nickname() == one)
			return 0;
	}
	return 1;
}

void Server::prv_msg(std::string msg, std::string nick, int ff, int on) {

	std::string command = "PRIVMSG";
	std::string str;
	Client &this_cl = this->get_client(ff);
	if (nick.empty())
	{
		str = ERR_NORECIPIENT(this_cl.get_nickname(), command);
		str.erase(str.begin());
		send(this_cl.get_fd(), str.c_str() , str.length() , 0);
		return ;
	}
	if (msg.empty())
	{
		str = ERR_NOTEXTTOSEND(this_cl.get_nickname());
		str.erase(str.begin());
		send(this_cl.get_fd(), str.c_str() , str.length() , 0);
		return ;
	}
	if (nick[0] != '#' && no_one(this->cls, nick))
	{
		str = ERR_NOSUCHNICK(nick);
		str.erase(str.begin());
		send(this_cl.get_fd(), str.c_str() , str.length() , 0);
		return ;
	}
	else if (nick[0] == '#' && no_channel(this->channels, nick))
	{
		str = ERR_NOSUCHCHANNEL(nick);
		str.erase(str.begin());
		send(this_cl.get_fd(), str.c_str() , str.length() , 0);
		return ;
	}
	if (msg[0] == ':')
		msg.erase(msg.begin());
	else
	{
		std::istringstream iss(msg);
		std::string fmsg;
		iss >> fmsg;
		msg = fmsg;
	}
	if (on == 0)
		str = RPL_PRIVMSG(this_cl.get_nickname(), this_cl.get_user(), this_cl.get_clientip(), nick, msg);
	else
		str = msg;
	if (*nick.c_str() != '#')
	{
		for (size_t i = 0; i < cls.size(); i++)
		{
			if (cls[i].get_nickname() == nick)
			{
				send(cls[i].get_fd(), str.c_str() , str.length() , 0);
				return ;
			}
		}
	}
	else
	{
		for (size_t i = 0; i < channels.size(); i++)
		{
			if (channels[i].get_name_Channel() == nick)
			{
				if (!already_on(channels[i], this_cl.get_nickname()) && !on)
				{
					str = ERR_NOTONCHANNEL(this_cl.get_nickname(), nick);
					str.erase(str.begin());
					send(this_cl.get_fd(), str.c_str() , str.length(), 0);
					return ;
				}
				std::vector<Client> CClient = channels[i].get_channel_cl();
				for (size_t i = 0; i < CClient.size(); i++)
					if (CClient[i].get_fd() != ff)
						send(CClient[i].get_fd(), str.c_str() , str.length(), 0);
				return ;
			}
		}
	}
}
void Server::mode(std::string msg, std::string ch_name, int ff) {
	
	std::string command = "MODE";
	Client &this_cl = this->get_client(ff);
	if (ch_name.empty())
	{
		this->prv_msg(ERR_NEEDMOREPARAMS(command), this_cl.get_nickname(), -1, 1);
		return ;
	}
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].get_name_Channel() == ch_name)
		{
			std::vector<Client>& CClient = channels[i].get_channel_cl();
			std::vector<Client>& admins = channels[i].get_admin();
			if (no_one(CClient, this_cl.get_nickname()))
			{
				this->prv_msg(ERR_NOTONCHANNEL(this_cl.get_nickname(), ch_name), this_cl.get_nickname(), -1, 1);
				return ;
			}
			if (no_one(admins, this_cl.get_nickname()))
			{
				this->prv_msg(ERR_CHANOPRIVSNEEDED(ch_name), this_cl.get_nickname(), -1, 1);
				return ;
			}
			for (size_t j = 0; j < CClient.size(); j++)
			{
				if (CClient[j].get_fd() == ff)
				{
					for (size_t k = 0; k < admins.size(); k++)
					{
						if (CClient[j].get_nickname() == admins[k].get_nickname())
						{
							std::istringstream iss(msg);
							std::string flags;
							iss >> flags;
							msg = remove_first(msg);
							if (flags.empty())
								this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "No modes to set"), ch_name, -1, 1);
							const char *fl = flags.c_str();
							while (*fl)
							{
								while (*fl == '+' || *fl == '-')
								{
									if (fl[1] != '+' || fl[1] != '-')
										break ;
									fl++;
								}
								if (*fl == '-')
								{
									fl++;
									if (*fl == 'i')
									{
										channels[i].set_i(0);
										this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "-i"), ch_name, -1, 1);
									}
									else if (*fl == 't')
									{
										channels[i].set_t(0);
										this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "-t"), ch_name, -1, 1);
									}
									else if (*fl == 'k')
									{
										channels[i].set_k(0);
										channels[i].clear_pass();
										this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "-k"), ch_name, -1, 1);
									}
									else if (*fl == 'l')
									{
										channels[i].set_l(0);
										channels[i].set_limit(0);
										this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "-l"), ch_name, -1, 1);
									}
									else if (*fl == 'o')
									{
										std::istringstream iss(msg);
										std::string name;
										iss >> name;
										msg = remove_first(msg);
										for (size_t l = 0; l < admins.size(); l++)
										{
											if (admins.size() == 1)
												break ;
											else if (admins[l].get_nickname() == name && admins.size() > 1)
											{
												admins.erase(admins.begin() + l);
												this->prv_msg(RPL_UMODEIS(this_cl.get_nickname(), ch_name, "-o", name), ch_name, -1, 1);
											}
										}
									}
									else
										this->prv_msg(ERR_UNKNOWNMODE(this_cl.get_nickname(), ch_name, *fl), this_cl.get_nickname(), -1, 1);
								}
								else
								{
									if (*fl == '+')
										fl++;
									if (*fl == 'i')
									{
										channels[i].set_i(1);
										this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "+i"), ch_name, -1, 1);
									}
									else if (*fl == 't')
									{
										channels[i].set_t(1);
										this->prv_msg(RPL_CHANGEMODE(this_cl.get_nickname(), ch_name, "+t"), ch_name, -1, 1);
									}
									else if (*fl == 'k')
									{
										std::istringstream iss(msg);
										std::string pass;
										iss >> pass;
										msg = remove_first(msg);
										if (pass.empty())
											prv_msg(ERR_NEEDMOREPARAMS(command), this_cl.get_nickname(), -1, 1);
										else
										{
											channels[i].set_k(1);
											channels[i].set_pass(pass);
											this->prv_msg(RPL_UMODEIS(this_cl.get_nickname(), ch_name, "+k", pass), ch_name, -1, 1);
										}
									}
									else if (*fl == 'l')
									{
										std::istringstream iss(msg);
										std::string limit;
										iss >> limit;
										msg = remove_first(msg);
										long lm = std::atoi(limit.c_str());
										if (limit.empty())
											prv_msg(ERR_NEEDMOREPARAMS(command), this_cl.get_nickname(), -1, 1);
										else if (non_digit(limit.c_str()) || lm <= 0 || lm > INT_MAX || limit.size() > 12)
											this->prv_msg(ERR_INVALIDMODEPARM(ch_name, "+l"), ch_name, -1, 1);
										else
										{
											channels[i].set_l(1);
											channels[i].set_limit(lm);
											this->prv_msg(RPL_UMODEIS(this_cl.get_nickname(), ch_name, "+l", limit), ch_name, -1, 1);
										}
									}
									else if (*fl == 'o')
									{
										std::string o = "o";
										std::istringstream iss(msg);
										std::string name;
										iss >> name;
										msg = remove_first(msg);
										bool on ;
										for (size_t l = 0; l < CClient.size(); l++)
										{
											on = 0;
											if (CClient[l].get_nickname() == name && no_one(admins, name))
											{
												on = 1;
												channels[i].set_admin(CClient[l]);
												this->prv_msg(RPL_UMODEIS(this_cl.get_nickname(), ch_name, "+o", name), ch_name, -1, 1);
												break;
											}
										}
										if (name.empty())
											this->prv_msg(ERR_NEEDMOREPARAMS(o), this_cl.get_nickname(), -1, 1);
										else if (on != 1)
											this->prv_msg(ERR_USERNOTINCHANNEL(name, ch_name), this_cl.get_nickname(), -1, 1);
									}
									else
										this->prv_msg(ERR_UNKNOWNMODE(this_cl.get_nickname(), ch_name, *fl), this_cl.get_nickname(), -1, 1);
								}
								fl++;
							}
							
							break;
						}
					}
					break;
				}
			}
			return ;
		}
	}
	this->prv_msg(ERR_NOSUCHCHANNEL(ch_name), this_cl.get_nickname(), -1, 1);
}


void Server::invite(std::string msg, std::string one, int ff)
{
	std::istringstream iss(msg);
	std::string ch_name;
	iss >> ch_name;
	msg = remove_first(msg);
	std::string command = "INVITE";
	Client &this_cl = this->get_client(ff);
	if (ch_name.empty() || one.empty() || !msg.empty())
	{
		this->prv_msg(ERR_NEEDMOREPARAMS(command), this_cl.get_nickname(), -1, 1);
		return ;
	}
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].get_name_Channel() == ch_name)
		{
			if (already_on(channels[i], one))
			{
				this->prv_msg(ERR_USERONCHANNEL(ch_name, one), this_cl.get_nickname(), -1, 1);
				return ;
			}
			if (no_one(cls, one))
			{
				this->prv_msg(ERR_NOSUCHNICK(one), this_cl.get_nickname(), -1, 1);
				return ;
			}
			std::vector<Client>& ad = channels[i].get_admin();
			for (size_t j = 0; j < ad.size(); j++)
			{
				if (ad[j].get_fd() == ff)
				{
					for (size_t k = 0; k < cls.size(); k++)
					{
						if (cls[k].get_nickname() == one)
						{
							channels[i].set_invited(cls[k]);
							this->prv_msg(RPL_INVITING(this_cl.get_nickname(), one, ch_name), this_cl.get_nickname(), -1, 1);
							this->prv_msg(RPL_INVITE(this_cl.get_nickname(), one, ch_name), one, -1, 1);
							return ;
						}
					}
					return ;
				}
			}
			this->prv_msg(ERR_CHANOPRIVSNEEDED(ch_name), this_cl.get_nickname(), -1, 1);
			return ; 
		}
	}
	this->prv_msg(ERR_NOSUCHCHANNEL(ch_name), this_cl.get_nickname(), -1, 1);
}

void Server::kick(std::string msg, std::string ch, int ff)
{
	int on = 0;
	std::istringstream iss(msg);
	std::string nk;
	iss >> nk;
	msg = remove_first(msg);
	if (msg[0] == ':')
		msg.erase(msg.begin());
	else
	{
		std::istringstream iss(msg);
		iss >> msg;
	}
	std::string command = "KICK";
	Client &this_cl = this->get_client(ff); 
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].get_name_Channel() == ch)
		{ 
			if (no_one(channels[i].get_channel_cl(), this_cl.get_nickname()))
			{
				this->prv_msg(ERR_NOTONCHANNEL(this_cl.get_nickname(), ch), this_cl.get_nickname(), -1, 1);
				return ;
			}
			if (nk.empty())
			{
			   this->prv_msg(ERR_NEEDMOREPARAMS(command), this_cl.get_nickname(), -1, 1);
				return ;
			}
			std::vector<Client>& admins = channels[i].get_admin();
			for (size_t a = 0; a < admins.size(); a++)
			{
				if (admins[a].get_fd() == ff)
				{
					on = 1;
					for (size_t j = 0 ; nk[j] ; j++)
					{
						if (nk[j] != ',')
						{
							size_t l = nk.find("," , j);
							if (l > nk.length())
								l = nk.length();
							std::string c = nk.substr(j , l - j);
							j = l - 1;
							for (size_t u = 0; u < admins.size(); u++)
							{
								if (admins[u].get_nickname() == c)
									admins.erase(admins.begin() + u);
							}
							std::vector<Client>& ch_client = channels[i].get_channel_cl();
							for (size_t k = 0; k < ch_client.size(); k++)
							{
								on = 0;
								if (ch_client[k].get_nickname() == c)
								{
									on = 3;
									this->prv_msg(RPL_KICK(this_cl.get_nickname(), c, ch, msg), channels[i].get_name_Channel(), -1, 1);
									ch_client.erase(ch_client.begin() + k);
									break ;
								}
							}
							if (ch_client.size() == 0)
							{
								channels.erase(channels.begin() + i);
								return ;
							}
							if (admins.size() == 0)
							{
								channels[i].set_admin(ch_client[0]);
								this->prv_msg(RPL_UMODEIS(ch, ch, "+o", ch_client[0].get_nickname()), ch, -1, 1);
							}
							if (on != 3)
								this->prv_msg(ERR_NOSUCHNICK(c), this_cl.get_nickname(), -1, 1);
						}
					}
					return ;
				}
			}
			if (on != 1)
				this->prv_msg(ERR_CHANOPRIVSNEEDED(ch), this_cl.get_nickname(), -1, 1);
			return ;
		}
	}
	this->prv_msg(ERR_NOSUCHCHANNEL(ch), this_cl.get_nickname(), -1, 1);
}

void Server::leave_channels(int ff)
{
	Client &this_cl = get_client(ff);
	for (size_t i = 0; i < this->channels.size(); i++)
	{
		std::vector<Client> &cl = channels[i].get_channel_cl();
		for (size_t j = 0; j < cl.size(); j++)
		{
			if (cl[j].get_nickname() == this_cl.get_nickname())
			{
				part_funtion(channels[i].get_name_Channel(), "",ff);
				break ;
			}
		}
	}
}

void Server::quit(std::string msg, int ff) {
	if (msg[0] == ':')
		msg.erase(msg.begin());
	else
	{
		std::istringstream iss(msg);
		iss >> msg;
	}
	std::cout << "> this Client   ==>  < " << ff << " > " << this->get_client(ff).get_nickname() << " <==  Disconnected " << msg << std::endl;
	leave_channels(ff);
	close(ff);
	freeclients(ff);
	return;
}

void Server::commands(std::string com, std::string data, int ff)
{
    std::string tmp = remove_first(data);
    std::string command = up_com(com);
    std::istringstream iss(tmp);
    std::string name;
    iss >> name;
    std::string msg = remove_first(tmp);
    if (command == "PRIVMSG")
        this->prv_msg(msg, name, ff, 0);
    else if (command == "INVITE")
        this->invite(msg, name, ff);
    else if (command == "KICK")
        this->kick(msg, name, ff);
    else if (command == "MODE")
        this->mode(msg, name, ff);
    else if (command == "QUIT")
        quit(tmp, ff);
    else if (command == "JOIN")
        create_channel(tmp, ff);
    else if (command == "PART")
        part_funtion(name, msg,ff);
    else if (command == "TOPIC")
        topic_funtion(name,msg, ff);
    else
        prv_msg(ERR_UNKNOWNCOMMAND(command), get_client(ff).get_nickname(), -1, 1);
}
