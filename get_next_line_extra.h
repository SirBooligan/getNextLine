#ifndef GET_NEXT_LINE_EXTRA_H
# define GET_NEXT_LINE_EXTRA_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_fdnode
{
    int                 fd;
    char                *stash;
    struct s_fdnode     *next;
}   t_fdnode;

char	*get_next_line(int fd);
char	*ft_strjoin_gnl(char *s1, char *s2);
char	*ft_strchr_gnl(const char *s, int c);
size_t	ft_strlen_gnl(const char *s);

#endif
