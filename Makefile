NAME = TUNNEL
CC      = gcc
CFLAGS  = -Wall -Werror -Wextra
CINCLUDES = -Lmlx_linux -lmlx_Linux -L/usr/lib -Imlx_linux -lXext -lX11 -lm -lz -g3 -O1
RM = rm -rf
SRCS = testunel.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(SRCS) -Wall -Wextra -Werror -Lmlx_linux -lmlx_Linux -L/usr/lib -Imlx_linux -lXext -lX11 -lm -lz -g3 -O1 -o $(NAME)
# 	$(CC) $(SRCS) $(OBJS) $(CFLAGS) $(CINCLUDES) -o $(NAME)


# %.o: %.cpp
# 	$(CC) $(CFLAGS) $(CINCLUDES) -c $< -o $@

clean:
	@$(RM) -r $(OBJS)
	@echo "$(MAGENTA)🧹 Cleaning objects...$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(GREEN)🗑️ Cleaning objects and executable...$(RESET)"

re: fclean clean all