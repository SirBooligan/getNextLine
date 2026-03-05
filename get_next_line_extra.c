#include "get_next_line_extra.h"

static void	ft_remove_fdnode(t_fdnode **head, int fd)
{
	t_fdnode	*prev;
	t_fdnode	*tmp;

	if (!head || !*head)
		return ;
	tmp = *head;
	prev = NULL;
	while (tmp)
	{
		if (tmp->fd == fd)
		{
			if (prev)
				prev->next = tmp->next;
			else
				*head = tmp->next;
			free(tmp->stash);
			free(tmp);
			return ;
		}
		prev = tmp;
		tmp = tmp->next;
	}
}

static t_fdnode	*get_fdnode(t_fdnode **head, int fd)
{
	t_fdnode	*tmp;

	if (!*head)
	{
		*head = malloc(sizeof(t_fdnode));
		if (!*head)
			return (NULL);
		(*head)->fd = fd;
		(*head)->stash = NULL;
		(*head)->next = NULL;
		return (*head);
	}
	tmp = *head;
	while (tmp)
	{
		if (tmp->fd == fd)
			return (tmp);
		if (!tmp->next)
			break ;
		tmp = tmp->next;
	}
	tmp->next = malloc(sizeof(t_fdnode));
	if (!tmp->next)
		return (NULL);
	tmp = tmp->next;
	tmp->fd = fd;
	tmp->stash = NULL;
	tmp->next = NULL;
	return (tmp);
}

static char	*ft_extract_line(char *stash)
{
	char	*line;
	int		i;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static char	*ft_new_stash(char *stash)
{
	char	*new_stash;
	int		i;
	int		j;

	i = 0;
	while (stash && stash[i] && stash[i] != '\n')
		i++;
	if (!stash || !stash[i])
	{
		free(stash);
		return (NULL);
	}
	i++;
	new_stash = malloc(ft_strlen_gnl(stash) - i + 1);
	if (!new_stash)
		return (NULL);
	j = 0;
	while (stash[i])
		new_stash[j++] = stash[i++];
	new_stash[j] = '\0';
	free(stash);
	return (new_stash);
}

static char	*ft_read_fd(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (!ft_strchr_gnl(stash, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(buffer);
			free(stash);
			return (NULL);
		}
		buffer[bytes] = '\0';
		stash = ft_strjoin_gnl(stash, buffer);
	}
	free(buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static t_fdnode	*head;
	t_fdnode		*node;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = get_fdnode(&head, fd);
	if (!node)
		return (NULL);
	node->stash = ft_read_fd(fd, node->stash);
	if (!node->stash)
	{
		ft_remove_fdnode(&head, fd);
		return (NULL);
	}
	line = ft_extract_line(node->stash);
	node->stash = ft_new_stash(node->stash);
	if (!node->stash)
		ft_remove_fdnode(&head, fd);
	return (line);
}
