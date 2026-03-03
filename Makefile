# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/02 01:54:22 by xlebecq           #+#    #+#              #
#    Updated: 2026/03/03 01:08:47 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#******************************************************************************#
#                                FT_IRC MAKEFILE                               #
#******************************************************************************#

#*******************************#
#            CONFIG             #
#*******************************#

NAME		= ircserv

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
CPPFLAGS	= -MMD -MP

#*******************************#
#          DIRECTORIES          #
#*******************************#

SRC_DIR		= src
OBJ_DIR		= obj

#*******************************#
#            SOURCES            #
#*******************************#

SRC			= $(shell find $(SRC_DIR) -name "*.cpp")
OBJ			= $(SRC:.cpp=.o)
DEP			= $(OBJ:.o=.d)

#*******************************#
#             RULES             #
#*******************************#

all: $(NAME)

$(NAME): $(OBJ)
	@printf "Linking $(NAME)...\n"
	@$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)	
	@printf "Build complete.\n"

%.o: %.cpp
	@printf "Compiling $<\n"
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@


#*******************************#
#           CLEANING            #
#*******************************#

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME) 

re: fclean all

.PHONY: all clean fclean re

-include $(DEP)
