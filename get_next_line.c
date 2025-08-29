#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char			buffer[BUFFER_SIZE + 1];
	static char		*allocated_storage = NULL;
	static char		*free_mark;
	static int	total_allocated_bytes = 0;
	int	total_allocated_bytes_local;
	int				byte_read;
	static int		pos = 0;
	int				new_pos;
	char			*returned_line;
	int 			i;


	char * ret = NULL;
	total_allocated_bytes_local = total_allocated_bytes;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (1)
	{
		byte_read = read(fd, buffer, BUFFER_SIZE);
		if (byte_read == 0 && total_allocated_bytes_local == 0)
			ret = NULL;
		if (byte_read == 0 && (total_allocated_bytes_local - total_allocated_bytes) > 0) // trường hợp sau khi read ko dc gì, nhưng đã lưu dc byte trước đó và cần release
		{
			i = 0;
			returned_line = malloc(total_allocated_bytes_local - pos + 1);
			while (i < (total_allocated_bytes_local - pos))
			{
				returned_line[i] = allocated_storage[pos + i];
				i++;
			}
			returned_line[i] = '\0';
			ret = returned_line;
			break ;
		}
		if (byte_read == 0 && (total_allocated_bytes_local - total_allocated_bytes) == 0) // trường hợp sau khi read ko dc gì, nhưng đã lưu dc byte trước đó và cần release
		{
			ret = NULL;
			break ;
		}
		free_mark = allocated_storage;
		allocated_storage = ft_join(allocated_storage,
				total_allocated_bytes_local, buffer, byte_read);
		total_allocated_bytes_local += byte_read;
		if (free_mark)
			free(free_mark);
		new_pos = ft_find_newline(allocated_storage, total_allocated_bytes_local);
		if (new_pos != -1)
		{
			i = 0;
			returned_line = malloc(new_pos - pos + 2);
			while (i <= (new_pos - pos))
			{
				returned_line[i] = allocated_storage[pos + i];
				i++;
			}
			returned_line[i] = '\0';
			ret = returned_line;
			total_allocated_bytes = total_allocated_bytes_local;
			break ;
		}
		pos = new_pos + 1;
		if (new_pos == -1)
		{
			if (byte_read > 0 && byte_read <= BUFFER_SIZE)
			{
				i = 0;
				returned_line = malloc(total_allocated_bytes_local - total_allocated_bytes + 1);
				while (i <= (new_pos - pos))
				{
					returned_line[i] = allocated_storage[pos + i];
					i++;
				}
				returned_line[i] = '\0';
				ret = returned_line;
				break ;
			}
		}
	}
	return ret;
}
