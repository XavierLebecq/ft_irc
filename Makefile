# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/02 01:54:22 by xlebecq           #+#    #+#              #
#    Updated: 2026/03/03 09:22:14 by xlebecq          ###   ########.fr        #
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

SRCS		= $(shell find $(SRC_DIR) -name "*.cpp")
OBJS		= $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS		= $(OBJS:.o=.d)

#*******************************#
#            COLOURS            #
#*******************************#

GREEN		= \033[0;32m
RESET		= \033[0m

#*******************************#
#             RULES             #
#*******************************#

all: $(NAME)

$(NAME): $(OBJS)
	@printf "$(GREEN)Linking $(NAME)...$(RESET)\n"
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)	
	@printf "$(GREEN)Build complete.$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@printf "$(GREEN)Compiling $<$(RESET)\n"
	@$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@


#*******************************#
#           CLEANING            #
#*******************************#

clean:
	@printf "$(GREEN)Cleaning objects/deps...$(RESET)\n"
	@rm -f $(OBJS) $(DEPS)

fclean: clean
	@printf "$(GREEN)Removing binary...$(RESET)\n"
	@rm -f $(NAME) 

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)
