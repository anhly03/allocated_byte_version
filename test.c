#include "get_next_line.h"
#include <fcntl.h>   // open()
#include <stdio.h>   // printf()

int main(void)
{
	int fd;
	char *line;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		perror("Error opening file");
		return (1);
	}
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s ", line); // mỗi lần gọi trả về 1 dòng
		//free(line);
	}
    if (get_next_line(fd) == NULL)
        printf("%s\n", "Làm đúng");
	close(fd);
	return (0);
}