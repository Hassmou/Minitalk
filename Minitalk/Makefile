NAME_SERV = server
NAME_CLIENT = client

CC = cc -g

CFLAGS = -Wall -Wextra -Werror

SRC_SERV = server.c
SRC_CLIENT = client.c client_utils.c

LIBFT_DIR = libft/
PRINTF_DIR = ft_printf/

OBJ_SERV = $(SRC_SERV:.c=.o)
OBJ_CLIENT = $(SRC_CLIENT:.c=.o)

LIBFT = $(LIBFT_DIR)libft.a
PRINTF = $(PRINTF_DIR)libftprintf.a

INC = -I. -I$(LIBFT_DIR) -I$(PRINTF_DIR)

all : $(NAME_SERV) $(NAME_CLIENT)

%.o : %.c
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(NAME_SERV) : $(OBJ_SERV)
	make -C $(LIBFT_DIR)
	make -C $(PRINTF_DIR)
	$(CC) $(CFLAGS) $(OBJ_SERV) $(LIBFT) $(PRINTF) -o $(NAME_SERV)

$(NAME_CLIENT) : $(OBJ_CLIENT)
	make -C $(LIBFT_DIR)
	make -C $(PRINTF_DIR)
	$(CC) $(CFLAGS) $(OBJ_CLIENT) $(LIBFT) $(PRINTF) -o $(NAME_CLIENT)

clean :
	rm -f $(OBJ_SERV) $(OBJ_CLIENT)
	make clean -C $(LIBFT_DIR)
	make clean -C $(PRINTF_DIR)

fclean : clean
	rm -f $(NAME_SERV) $(NAME_CLIENT)
	make fclean -C $(LIBFT_DIR)
	make fclean -C $(PRINTF_DIR)

re : fclean all

.PHONY: all clean fclean re