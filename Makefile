
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror
NAME    = so_long

#=== src name ===#

SRCS_DIR    = srcs
INCL_DIR    = include
MLX_DIR     = minilibx-linux
LIBFT_DIR   = libft
GNL_DIR     = get_next_line
PRINTF_DIR  = ft_printf

#=== library ===#

MLX_LIB     = $(MLX_DIR)/libmlx_Linux.a
MLX_FLAGS   = -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm -lz
PRINTF_LIB  = $(PRINTF_DIR)/libftprintf.a

#=== source ===#

SRCS		= $(SRCS_DIR)/main.c \
				$(SRCS_DIR)/map.c \
				$(SRCS_DIR)/render_map.c \
				$(SRCS_DIR)/move.c \
				$(SRCS_DIR)/check.c \
				$(SRCS_DIR)/check_path.c \
				$(SRCS_DIR)/close.c \
				$(SRCS_DIR)/free.c \
				$(SRCS_DIR)/toolbox.c \
				$(GNL_DIR)/get_next_line.c \
				$(GNL_DIR)/get_next_line_utils.c \
				$(LIBFT_DIR)/ft_strlen.c \
				$(LIBFT_DIR)/ft_split.c \
				$(LIBFT_DIR)/ft_strdup.c \
				$(LIBFT_DIR)/ft_strjoin.c \
				$(LIBFT_DIR)/ft_substr.c \
				$(LIBFT_DIR)/ft_putchar_fd.c \
				$(LIBFT_DIR)/ft_putstr_fd.c \
				$(LIBFT_DIR)/ft_strchr.c \
				$(LIBFT_DIR)/ft_itoa.c \
				$(LIBFT_DIR)/ft_strrchr.c \

OBJS        = $(SRCS:.c=.o)

INCLUDES    = -I$(INCL_DIR) -I$(MLX_DIR) -I$(GNL_DIR) -I$(LIBFT_DIR) -I$(PRINTF_DIR)

#=== rules ===

all: $(NAME)

$(NAME): $(MLX_LIB) $(PRINTF_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_LIB) $(PRINTF_LIB) -o $(NAME) $(MLX_FLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

$(PRINTF_LIB):
	$(MAKE) -C $(PRINTF_DIR)

clean:
	rm -f $(OBJS)
	$(MAKE) clean -C $(MLX_DIR)
	$(MAKE) clean -C $(PRINTF_DIR)

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C $(PRINTF_DIR)

re: fclean all

.PHONY: all clean fclean re
