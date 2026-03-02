# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/02 01:54:22 by xlebecq           #+#    #+#              #
#    Updated: 2026/03/03 00:34:32 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= ircserv

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
CPPFLAGS	= -MMD -MP

SRC_DIR		= src

SRC			= $(shell find $(SRC_DIR) -name "*.cpp")
OBJ			= $(SRC:.cpp=.o)
DEP			= $(OBJ:.o=.d)

all: $(NAME)

$(NAME): $(OBJ)
	@printf "Linking $(NAME)...\n"
	@$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)	
	@printf "Build complete.\n"

%.o: %.cpp
	@printf "Compiling $<\n"
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME) 

re: fclean all

.PHONY: all clean fclean re

-include $(DEP)
