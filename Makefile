# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aelbouab <aelbouab@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/08 10:51:26 by ilchahbi          #+#    #+#              #
#    Updated: 2025/05/18 12:36:33 by aelbouab         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = ircserv

B_NAME = irc_bot

CC = c++

CFLAGS = -Wall -Wextra -Werror -std=c++98

SOURCES = server.cpp utils1.cpp comands_A.cpp comands_k.cpp Channel.cpp

B_SOURCES = ft_irc_bonus/bot_cl.cpp
			

OBJ = $(SOURCES:.cpp=.opp)

B_OBJ = $(B_SOURCES:.cpp=.opp)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

bonus: $(B_NAME)

$(B_NAME): $(B_OBJ)
	$(CC) $(CFLAGS) $(B_OBJ) -o $@

%.opp: %.cpp ft_irc.hpp
	$(CC) $(CFLAGS) -c $< -o $@

ft_irc_bonus/%.opp: ft_irc_bonus/%.cpp ft_irc_bonus/bot_cl.hpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ) $(B_OBJ)	

fclean: clean
	@rm -rf $(NAME) $(B_NAME)

re: fclean all