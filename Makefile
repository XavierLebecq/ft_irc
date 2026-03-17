NAME = ircserv

# Directories and Paths
SRC_DIR = ./src
OBJ_DIR = ./obj
INC_DIR = ./include

# Compiler and Flags
CC = c++
CFLAGS = -std=c++98 -Wall -Werror -Wextra -I$(INC_DIR)
RM = rm -f
SMAKE = make --no-print-directory

# Colors
GREEN = \033[1;32m
BEIGE = \033[1;33m
RED = \033[1;31m
BLUE = \033[1;34m
CYAN = \033[1;36m
MAGENTA = \033[1;35m
NC = \033[0m

# Source files
SRC_FILES = $(SRC_DIR)/server.cpp $(SRC_DIR)/main.cpp $(SRC_DIR)/client.cpp  $(SRC_DIR)/channel.cpp $(SRC_DIR)/commands.cpp $(SRC_DIR)/cmd_invite.cpp $(SRC_DIR)/cmd_kick.cpp $(SRC_DIR)/cmd_part.cpp $(SRC_DIR)/cmd_quit.cpp $(SRC_DIR)/cmd_topic.cpp
HEADER_FILES = $(INC_DIR)/server.hpp $(INC_DIR)/client.hpp $(INC_DIR)/irc.hpp $(INC_DIR)/colors.hpp
# SRC_FILES = $(SRC_DIR)/

# Object files
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRC_FILES))

# Rules
all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(MAGENTA)Linking object files into executable...$(NC)"
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME) \
	&& echo "$(GREEN)Compilation successful! Executable: $(CYAN)$(NAME)$(NC)" || echo "$(RED)Compilation failed!$(NC)"

$(OBJ_DIR):
	@echo "$(MAGENTA)Creating $(OBJ_DIR) directory...$(NC)"
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADER_FILES) | $(OBJ_DIR)
	@echo "$(BEIGE)Compiling $< into $@$(NC)"
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) -c $< -o $@ || echo "$(RED)Compilation failed on $<$(NC)"

clean:
	@if [ -d $(OBJ_DIR) ]; then \
		$(RM) -r $(OBJ_DIR); \
		echo "$(BLUE)Object files cleaned!$(NC)"; \
	fi

fclean: clean
	@if [ -f $(NAME) ]; then \
		$(RM) $(NAME); \
		echo "$(BLUE)$(NAME) executable files cleaned!$(NC)"; \
	fi

re: fclean all

.PHONY: all clean fclean re
