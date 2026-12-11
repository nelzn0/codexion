# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nda-roch <nda-roch@student.42porto.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/04 10:52:39 by nda-roch          #+#    #+#              #
#    Updated: 2026/12/11 14:44:16 by nda-roch         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Settings

NAME = codexion
CC = cc
INCS = .
HEADER = inc/codexion.h
CFLAGS = -Wall -Wextra -Werror -pthread -I$(INCS)

# Sources and objects

SRCS = src/coder.c \
						src/coder_utils.c \
						src/dongle.c \
						src/heap.c \
						src/heap_utils.c \
						src/init.c \
						src/log.c \
						src/main.c \
						src/monitor.c \
						src/parse_fields.c \
						src/parse.c \
						src/utils.c
OBJS_DIR = obj
OBJS = $(SRCS:src/%.c=$(OBJS_DIR)/%.o)

# Build rules

all: $(NAME)

$(NAME): $(OBJS)
				$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJS_DIR)/%.o: src/%.c $(HEADER)
				mkdir -p $(OBJS_DIR)
				$(CC) $(CFLAGS) -c $< -o $@

# Cleanup

clean:
		rm -f $(OBJS)

fclean: clean
		rm -f $(NAME)
		rm -rf $(OBJS_DIR)

re: fclean all

# Phony

.PHONY: all clean fclean re
