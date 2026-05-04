/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_irc.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouab <aelbouab@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 10:51:28 by ilchahbi          #+#    #+#             */
/*   Updated: 2025/05/18 12:30:21 by aelbouab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_IRC_HPP
# define FT_IRC_HPP

#include <iostream>
#include <vector>
#include <iterator>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <poll.h>
#include <csignal> 
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <algorithm>
#include <climits>

class Client
{
    private:
        std::string clientip;
        std::string pass;
        std::string nick;
		std::string host;
		std::string real;
		std::string serv;
        std::string user;
		std::string in_buf;
        int  fd;
        int  reg;
		int	has_nick;
		int	has_host;
    public:
        Client();
        void    add_fd(int f);
		void	set_hasnick(int k);
		int		get_hasnick();
		void	set_hashost(int hh);
		int		get_hashost();
		std::string& get_buffer();
		void append_to_buffer(const std::string& data);
		void	set_host(std::string ht);
		std::string		get_host();
		void	set_real(std::string rl);
		std::string		get_real();
		void	set_serv(std::string sv);
		std::string		get_serv();
        int     ret_fd();
        void    add_ip(std::string ci);
        void    set_password(std::string ps);
        std::string    get_password() const;
        void    set_flag(int n);
        int     get_flag();
        void    set_user(const std::string &us);
        std::string get_user();
        std::string get_clientip();
        void    set_nickname(const std::string &nk);
        std::string get_nickname();
        std::string get_Cip();
        int get_fd();
        ~Client();
};


class Channel
{
    private:
        std::string name;
        std::vector<Client> clients;
        std::vector<Client> admin;
        std::vector<Client> invited;
        std::string pass;
        std::string topic;
        int limit;
        bool i;
        bool t;
        bool k;
        bool l;
    public:
		void	client_reply(std::string ss, int fd);
        std::string get_name_Channel() const;
        void set_name_Channel(std::string name);
        int set_clients(Client& client);
        int found_client(std::string client, int index);

        Channel();
        Channel(std::string name, Client &client);
        ~Channel();
        bool check_invited(Client &client);
        void remove_invite(Client &client);
        void set_topic(std::string &tpc);
        std::string get_topic() const;
        std::vector<Client>& get_channel_cl();
        std::vector<Client>& get_admin();
        std::vector<Client>& get_invited();
        std::string get_pass();
        std::string get_topic();
        bool get_i();
        bool get_t();
        bool get_k();
        bool get_l();
        int get_client_size ();
        int get_lm();
        void clear_pass();
        void set_admin(Client &client);
        void set_invited(Client &inv);
        void set_pass(std::string pwd);
        void set_i(bool vl);
        void set_t(bool vl);
        void set_k(bool vl);
        void set_l(bool vl);
        void set_limit(int lm);
        std::string channel_members();
};


class Server
{
    private:
        int sockfd;
        int port;
        std::vector<Client> cls;
        std::vector<Channel> channels;
        std::vector<struct pollfd> fds;
        static int sign;
    public:
	void	client_reply(std::string ss, int fd);
        Server();
        void    launch_sock(int p);
        void    launch_serv(char *pss);
        void    add_client();
        void    add_data(int ff, char *pss, Client &cl);
        void    closefd();
        void    freeclients(int fd);
        static void    SignalHandler(int signum);
        void prv_msg(std::string msg, std::string Cip, int ff, int on);
        void mode(std::string msg, std::string ch_name, int ff);
        void invite(std::string msg, std::string channel, int ff);
        void kick(std::string msg, std::string channel, int ff);
        void quit(std::string msg, int ff);
        void leave_channels(int ff);
        std::vector<Client> get_cls_V();
        void commands(std::string command,std::string data, int ff);
        void create_channel(std::string channel,int fd);
        int found_channel(std::string& channel, std::string& psw,int& fd);
        Client& get_client(int fd);
        void set_and_perror(int i, Client &client, std::string& channel);
        void part_funtion(std::string channel, std::string reason, int fd);
        void topic_funtion(std::string channel, std::string topic,int fd);
        ~Server();
};

std::string up_com(const std::string& com);
int no_one(std::vector<Client> &cl, std::string one);




#define PREFIX "::IRCServer "
#define POSTFIX "\r\n"

#define RPL_WELCOME(nick, hostname)  std::string("\r\n:") + std::string(hostname) + std::string(" 001 ") + std::string(nick) + std::string(" :Welcome to the Internet Relay Chat Network ") + std::string(nick) + "!~" + std::string(nick) + "@" + std::string(hostname) + "\r\n"
#define RPL_YOURHOST(nick, hostname) std::string(":") + std::string(hostname) + std::string(" 002 ") + std::string(nick) + std::string(" :Your host is ") + std::string(hostname) + std::string(", running version 1.0\r\n")
#define RPL_CREATED(nick, hostname)  std::string(":") + std::string(hostname) + std::string(" 003 ") + std::string(nick) + std::string(" :This server was created Wed Jan 01 2025\r\n")
#define RPL_MYINFO(nick, hostname)   std::string(":") + std::string(hostname) + std::string(" 004 ") + std::string(nick) + " " + std::string(hostname) + std::string(", Version: 1.0, User mode: none, Channel modes: i, t, k, o, l\r\n")


#define ERR_NICKNAMEINUSE(target)    PREFIX "433 " + target + " :Nickname is already in use" POSTFIX
#define ERR_USERONCHANNEL(channel, target)    PREFIX "443 " + channel + " " + target + " :is already on channel" POSTFIX
#define ERR_NEEDMOREPARAMS(command)    PREFIX "461 " + command + " :Not enough parameters" POSTFIX  
#define ERR_UNKNOWNCOMMAND(command)    PREFIX "421 " + command + " :Unknown command" POSTFIX 
#define ERR_CHANOPRIVSNEEDED(channel)    PREFIX "482 " + channel + " :You're not channel operator" POSTFIX
#define ERR_ERRONEUSNICKNAME(nick)    PREFIX "432 " + nick + " :Erroneus nickname" POSTFIX
#define ERR_NOTEXTTOSEND(nick)PREFIX "412 " + nick + " :No text to send" POSTFIX
#define ERR_NORECIPIENT(nick, command)              PREFIX "411 " + nick + " :No recipient given (" + command + ")" POSTFIX
#define ERR_NOSUCHCHANNEL(channel)    PREFIX "403 " + channel + " :No such channel" POSTFIX 
#define ERR_NOSUCHNICK(nick)    PREFIX "401 " + nick + " :No such nick" POSTFIX
#define ERR_NOTONCHANNEL(target, channel)    PREFIX "442 " + target + " " + channel + " :You're not on that channel" POSTFIX
#define ERR_USERNOTINCHANNEL(user, channel)     PREFIX "441 " + user + " " + channel + " :They aren't on that channel" POSTFIX
#define ERR_NONICKNAMEGIVEN(target)               PREFIX "431 " + target + " :No nickname given" POSTFIX
#define ERR_PASSWDMISMATCH(target)    PREFIX "464 " + target + ":Password incorrect" POSTFIX
#define ERR_ALREADYREGISTERED(target)PREFIX "462 " + target + ":You may not re register" POSTFIX 
#define ERR_BADCHANNELKEY(channel)    PREFIX "475 " + channel + " :Cannot join channel (+k)" + POSTFIX
#define ERR_NOTREGISTERED(nickname)                 PREFIX "451 " + nickname + " :You have not registered!" POSTFIX
#define ERR_CHANNELISFULL(client, channel)PREFIX " 471 " + client + " " + channel + " :Cannot join channel (+l)" POSTFIX
#define ERR_INVITEONLYCHAN(client, channel)PREFIX " 473 " + client + " " + channel + " :Cannot join channel (+i)" POSTFIX
#define ERR_UNKNOWNMODE(nickname, channelname, mode)(std::string(":: 472 ") + nickname + " " + channelname + " " + mode + " :is not a recognised channel mode" + POSTFIX)
#define ERR_INVALIDMODEPARM(channelname, mode)(std::string(":: 696 ") + channelname + " Invalid mode parameter. " + mode + POSTFIX)


//Replays :
#define RPL_KICK(kikker, target, channel, reason)    "::" +  kikker +" KICK " + channel + " " + target + " :" + reason + POSTFIX
#define RPL_NAMREPLY(sender, channel, users)    PREFIX "353 " + sender + " = " + channel + " :" + users + POSTFIX
#define RPL_ENDOFNAMES(sender, channel)        PREFIX "366 " + sender + " " + channel + " :End of /NAMES list." POSTFIX
#define RPL_TOPIC(sender, channel, topic)PREFIX " 332 " + sender + " " + channel + " :" + topic + POSTFIX
#define RPL_PRIVMSG(sender, username, ip, target, msg)":" + sender + "!" + username + "@" + ip + " PRIVMSG " + target + " :" + msg + POSTFIX 
#define RPL_NICK(sender, nick)"::" + sender + " NICK " + nick + POSTFIX
#define RPL_NOTOPIC(sender, channel)PREFIX " 331 " + sender + " " + channel + " :No topic is set" + POSTFIX
#define RPL_INVITING(nickname, targnick, targchan)  ":: 341 " + nickname + " " + targnick + " " + targchan + POSTFIX
#define RPL_INVITE(sender, target, channel)"::" + sender + " INVITE " + target + " " + channel + POSTFIX
#define RPL_INVITING(nickname, targnick, targchan)  ":: 341 " + nickname + " " + targnick + " " + targchan + POSTFIX
#define RPL_JOINMSG(hostname, ipaddress, channelname)("::" + hostname + "@" + ipaddress + " JOIN " + channelname + POSTFIX)
#define RPL_JOIN(sender, channel)"::" + sender + " JOIN :" + channel + POSTFIX
#define RPL_CHANGEMODE(hostname, channelname, mode)("::" + hostname + " MODE " + channelname + " " + mode + POSTFIX)
#define RPL_UMODEIS(hostname, channelname, mode, user)"::" + hostname + " MODE " + channelname + " " + mode + " " + user + POSTFIX
#define RPL_PART(sender, channel, reason)    "::" + sender + " PART " + channel + " :" + reason + POSTFIX
#define RPL_QUIT(sender, reason)                        "::" + sender + " QUIT :Quit: " + reason + POSTFIX
#define RPL_HELPSTART(nick, subject, txt)               PREFIX "704 " + nick + " " + subject + " :" + txt + POSTFIX
#define RPL_HELPTXT(nick, subject, txt)               PREFIX "705 " + nick + " " + subject + " :" + txt + POSTFIX
#define RPL_ENDOFHELP(nick, subject)               PREFIX "706 " + nick + " " + subject + " :" + "End of /HELP." + POSTFIX
#endif