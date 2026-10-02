NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Werror -Wextra
AR			= ar rcs
RM			= rm -rf

SRCS		= ft_printf.c \
			  ft_printf_utils.c

OBJS		= $(SRCS:.c=.o)

$(NAME)		: $(OBJS)
			$(AR) $(NAME) $(OBJS)

all			: $(NAME)

clean		:
			$(RM) $(OBJS)

fclean		:
			$(RM) $(NAME)

re			: fclean all

.PHONY		: all clean fclean re
