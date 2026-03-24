# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jaimega2 <jaimega2@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/04 14:06:20 by jaimega2          #+#    #+#              #
#    Updated: 2026/02/23 14:17:27 by jaimega2         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g
INCLUDES = -I includes

SRCDIR = srcs
OBJDIR = objs

SRCS = $(SRCDIR)/main.c \
       $(SRCDIR)/parsing.c \
       $(SRCDIR)/parse_utils.c \
       $(SRCDIR)/init.c \
       $(SRCDIR)/init_utils.c \
       $(SRCDIR)/utils.c \
       $(SRCDIR)/actions.c \
       $(SRCDIR)/simulation.c \
       $(SRCDIR)/cleanup.c \
       $(SRCDIR)/monitor.c \
       $(SRCDIR)/monitor_utils.c

OBJS = $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "✓ philo compilado correctamente"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@echo "Compilando $<..."

clean:
	@rm -rf $(OBJDIR)
	@echo "✓ Archivos objeto eliminados"

fclean: clean
	@rm -f $(NAME)
	@echo "✓ philo eliminado"

re: fclean all

.PHONY: all clean fclean re