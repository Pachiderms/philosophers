NAME = philo


GREEN = \033[0;32m
RED = \033[0;31m
RESET = \033[0m

GCC = gcc
SRC = main.c utils.c init.c threads.c check.c others.c

SRC_OBJS = ${SRC:.c=.o}

CC = gcc
C_FLAGS = -Wall -Wextra -Werror -O3 -pthread

.c.o:
	${GCC} ${C_FLAGS} -c $< -o ${<:.c=.o}

all: ${NAME}

${NAME}: ${SRC_OBJS}
	${CC} ${C_FLAGS} ${SRC_OBJS} ${INCLUDES} -o ${NAME}
	@echo "\n${GREEN} compiled: ${NAME} ${RESET}\n"

valgrind:
	valgrind --tool=helgrind ./${NAME} 5 800 200 100 7

clean:
	rm -rf ${SRC_OBJS}
	@echo "\n${RED}removed: ${SRC_OBJS} ${RESET}\n"

fclean: clean
	rm -rf ${NAME}
	@echo "${RED} removed: ${NAME} ${RESET}\n"

re: fclean all

.PHONY: all valgrind clean fclean re
