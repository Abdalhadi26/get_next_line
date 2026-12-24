*This project has been created as part of the 42 curriculum by aayasrah.*

# get_next_line

A C function that returns the next line of a file each time you call it.

```c
char	*get_next_line(int fd);
```

## How it works

`read` doesn't know about lines. It returns a fixed number of bytes, and a line can end anywhere. So the function reads until it finds a line break, returns that line, and keeps the rest in a `static` variable for the next call.

The bonus version keeps a separate rest for every open file, so several files can be read at the same time.

## How to use it

```bash
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

```c
char	*line;

while ((line = get_next_line(fd)) != NULL)
{
	/* use the line */
	free(line);
}
```

`BUFFER_SIZE` is how many bytes are read at once. The default is 5. The caller has to free every line.
