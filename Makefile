# **************************************************************************** #
#                                   MAKEFILE                                   #
# **************************************************************************** #

NAME        = get_next_line.a
EXTRA       = get_next_line_extra.a

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -D BUFFER_SIZE=42
AR          = ar
ARFLAGS     = rcs
RM          = rm -f

SRCS        = get_next_line.c get_next_line_utils.c
EXTRA_SRCS  = get_next_line_extra.c get_next_line_utils_extra.c

OBJS        = $(SRCS:.c=.o)
EXTRA_OBJS  = $(EXTRA_SRCS:.c=.o)

# -------------------------------------------------------------------------- #
# Mandatory
# -------------------------------------------------------------------------- #

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(ARFLAGS) $(NAME) $(OBJS)

%.o: %.c get_next_line.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

# -------------------------------------------------------------------------- #
# Extra (multi-FD)
# -------------------------------------------------------------------------- #

extra: $(EXTRA)

$(EXTRA): $(EXTRA_OBJS)
	$(AR) $(ARFLAGS) $(EXTRA) $(EXTRA_OBJS)

%.o: %.c get_next_line_extra.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

# -------------------------------------------------------------------------- #
# Cleanup
# -------------------------------------------------------------------------- #

clean:
	$(RM) $(OBJS) $(EXTRA_OBJS)

fclean: clean
	$(RM) $(NAME) $(EXTRA)

re: fclean all

.PHONY: all clean fclean re extra
