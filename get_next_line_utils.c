#include "get_next_line.h"

char	*ft_join(const char *s1, int s1_size,
		const char *s2, int s2_size)
{
	char	*new_str;
	int		i;
	int		j;

	if (!s1)
	{
		new_str = NULL;
		s1_size = 0;
	}
	new_str = malloc (s1_size + s2_size);
	if (!new_str)
		return (NULL);
	i = 0;
	j = 0;
	while (s1 != NULL && i < s1_size)
	{
		new_str[i] = s1[i];
		i++;
	}
	while (s2 != NULL && j < s2_size)
		new_str[i++] = s2[j++];
	return (new_str);
}

int	ft_find_newline(const char *buff, int buff_size)
{
	int	i;

	i = 0;
	if (buff == NULL)
		return (-1);
	while (i < buff_size)
	{
		if (buff[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}