NAME		= philo
 
CFLAGS  = -Wall -Wextra -Werror
LDFLAGS = -pthread
 
SRCS		= main.c \
			  init.c \
			  routine.c \
			  monitor.c \
			  utils.c \
			  cleanup.c \
			  parser.c
 
OBJS		= $(SRCS:.c=.o)
 
all:		$(NAME)
 
$(NAME):	$(OBJS)
			$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS)

%.o:		%.c philo.h
			$(CC) $(CFLAGS) -c $< -o $@
 
clean:
			rm -f $(OBJS)
 
fclean:		clean
			rm -f $(NAME)
 
re:			fclean all
 
.PHONY:		all clean fclean re