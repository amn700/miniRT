# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mohchaib <mohchaib@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/01 00:00:00 by amn700            #+#    #+#              #
#    Updated: 2025/09/16 20:34:31 by mohchaib         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Project name
NAME = miniRT

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -g 
MATH_FLAGS = -lm
MLX_FLAGS = -framework Cocoa -framework OpenGL -framework IOKit

# Directories
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = includes
LIBFT_DIR = ../libft
GNL_DIR = ../get_next_line
MLX42_DIR = ../MLX42

# Include paths
INCLUDES = -I$(INC_DIR) \
           -I$(LIBFT_DIR) \
           -I$(GNL_DIR) \
           -I$(MLX42_DIR)/include

# Source files
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/parsing/parsing.c \
       $(SRC_DIR)/parsing/extraction.c \
       $(SRC_DIR)/execution/execution.c \
       $(SRC_DIR)/execution/tuple_operations.c \
       $(SRC_DIR)/execution/vector_operations.c \
       $(SRC_DIR)/execution/dda.c 

# Get Next Line sources
GNL_SRCS = $(GNL_DIR)/get_next_line.c \
           $(GNL_DIR)/get_next_line_utils.c

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
GNL_OBJS = $(GNL_SRCS:$(GNL_DIR)/%.c=$(OBJ_DIR)/%.o)

# Library files
LIBFT = $(LIBFT_DIR)/libft.a
MLX42 = $(MLX42_DIR)/build/libmlx42.a
LIBGLFW3 = $(MLX42_DIR)/libglfw3.a

# Colors for output
GREEN = \033[0;32m
RED = \033[0;31m
YELLOW = \033[1;33m
NC = \033[0m # No Color

.PHONY: all clean fclean re help

# Default target
all: $(LIBFT) $(NAME)

# Create object directory structure
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(OBJ_DIR)/parsing
	@mkdir -p $(OBJ_DIR)/execution

# Build libft
$(LIBFT):
	@echo "$(YELLOW)Building libft...$(NC)"
	@$(MAKE) -C $(LIBFT_DIR)

# Object files compilation
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "$(GREEN)Compiling $<$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/%.o: $(GNL_DIR)/%.c | $(OBJ_DIR)
	@echo "$(GREEN)Compiling $<$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Main executable
$(NAME): $(OBJS) $(GNL_OBJS) $(LIBFT)
	@echo "$(YELLOW)Linking $(NAME)...$(NC)"
	@$(CC) $(CFLAGS) $(MLX_FLAGS) -o $(NAME) $(OBJS) $(GNL_OBJS) $(LIBFT) $(MLX42) $(LIBGLFW3) $(MATH_FLAGS)
	@echo "$(GREEN)$(NAME) compiled successfully!$(NC)"

# Clean object files
clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean

# Full clean
fclean: clean
	@echo "$(RED)Full clean...$(NC)"
	@rm -rf $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

# Help target
help:
	@echo "Available targets:"
	@echo "  all          - Build the project (default)"
	@echo "  clean        - Remove object files"
	@echo "  fclean       - Remove all generated files"
	@echo "  re           - Clean and rebuild everything"
	@echo "  install-deps - Show command to install system dependencies"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Dependencies:"
	@echo "  - libft (built automatically)"
	@echo "  - get_next_line (compiled with project)"
	@echo "  - MLX42 (requires OpenGL: libglfw3-dev, libgl1-mesa-dev)"
	@echo "  - Math library (linked with -lm)"