NAME_SERVER	= server
NAME_CLIENT	= client

SRC_SERVER	= server.c \
		  utils/ft_strlen.c \
		  utils/ft_putchar_fd.c \
		  utils/ft_putstr_fd.c \
		  utils/ft_putnbr_fd.c \
		  utils/is_only_digits.c \
		  utils/ft_atoi_strict.c

SRC_CLIENT	= client.c \
		  utils/ft_strlen.c \
		  utils/ft_putchar_fd.c \
		  utils/ft_putstr_fd.c \
		  utils/ft_putnbr_fd.c \
		  utils/is_only_digits.c \
		  utils/ft_atoi_strict.c

OBJS_SERVER	= ${SRC_SERVER:.c=.o}
OBJS_CLIENT	= ${SRC_CLIENT:.c=.o}

CC		= cc
CFLAGS		= -Wall -Wextra -Werror -Iincludes

# =============================================

all: ${NAME_SERVER} ${NAME_CLIENT}

${NAME_SERVER}: ${OBJS_SERVER}
	${CC} ${CFLAGS} ${OBJS_SERVER} -o ${NAME_SERVER}
	@echo "✅ Server compiled"

${NAME_CLIENT}: ${OBJS_CLIENT}
	${CC} ${CFLAGS} ${OBJS_CLIENT} -o ${NAME_CLIENT}
	@echo "✅ Client compiled"

%.o: %.c
	${CC} ${CFLAGS} -c $< -o $@

clean:
	@rm -f ${OBJS_SERVER} ${OBJS_CLIENT}
	@echo "🧹 Clean done"

fclean: clean
	@rm -f ${NAME_SERVER} ${NAME_CLIENT}
	@echo "🗑️  Full clean done"

re: fclean all

.PHONY: all clean fclean re