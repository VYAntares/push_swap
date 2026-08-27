NAME		= push_swap
CHECKER		= checker
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

COMMON_SRCS = stack_init.c \
			  stack_utils.c \
			  error_free.c \
			  push_command.c \
			  swap_command.c \
			  rotate_command.c \
			  rev_rotate_command.c \
			  tiny_sort.c \
			  big_destroyer_command.c \
			  big_destroyer_init.c \
			  get_next_line.c \
			  get_next_line_utils.c 

SRCS		= main.c $(COMMON_SRCS)
OBJS		= $(SRCS:.c=.o)

BONUS_SRCS	= checker.c $(COMMON_SRCS)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

bonus: $(CHECKER)

$(CHECKER): $(BONUS_OBJS)
	$(CC) $(CFLAGS) -o $(CHECKER) $(BONUS_OBJS)

clean:
	rm -f $(OBJS)
	rm -f $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME)
	rm -f $(CHECKER)

re: fclean all

.PHONY: all clean fclean re bonus
