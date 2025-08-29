#ifndef GET_NEXT_LINE_H

# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 2
# endif

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>

char	*get_next_line(int fd);
int		ft_find_newline(const char *buff, int buff_size);
char	*ft_join(const char *s1, int s1_size,
		const char *s2, int s2_size);

#endif