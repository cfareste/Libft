#include <errno.h>
#include <unistd.h>
#include "libft.h"

static char     output_buffer[64 * 1024];
static size_t   used;
static int      buffering;
static int      output_error;

void ft_output_enable_buffering(void)
{
    buffering = 1;
}

static int write_all(int fd, const char *data, size_t length)
{
    while (length > 0)
    {
        ssize_t written = write(fd, data, length);
        if (written < 0 && errno == EINTR)
            continue;
        if (written <= 0)
        {
            if (written == 0)
                errno = EIO;
            return -1;
        }
        data += written;
        length -= written;
    }
    return 0;
}

int ft_output_flush(void)
{
    if (!output_error && write_all(STDOUT_FILENO, output_buffer, used) < 0)
        output_error = errno;
    used = 0;
    if (output_error)
    {
        errno = output_error;
        return -1;
    }
    return 0;
}

long ft_output_write(int fd, const char *data, unsigned long length)
{
    size_t remaining = length;

    if (fd != STDOUT_FILENO || !buffering)
        return write_all(fd, data, length) < 0 ? -1 : (ssize_t)length;
    if (output_error)
    {
        errno = output_error;
        return -1;
    }
    while (remaining > 0)
    {
        size_t available = sizeof(output_buffer) - used;
        size_t chunk = remaining < available ? remaining : available;

        if (used == 0 && remaining >= sizeof(output_buffer))
        {
            if (write_all(fd, data, remaining) < 0)
            {
                output_error = errno;
                return -1;
            }
            break;
        }
        ft_memcpy(output_buffer + used, data, chunk);
        data += chunk;
        remaining -= chunk;
        used += chunk;
        if (used == sizeof(output_buffer) && ft_output_flush() < 0)
            return -1;
    }
    return length;
}
