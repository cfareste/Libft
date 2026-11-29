/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cfidalgo <cfidalgo@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/02 12:19:59 by cfidalgo          #+#    #+#             */
/*   Updated: 2024/02/17 01:11:47 by cfidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <errno.h>
#include <stdarg.h>
#include <unistd.h>

static int	handle_parameter(char const *str, int *pos, va_list *args,
		t_ft_printf_flags *flags, int is_long)
{
	char	specifier;

	specifier = str[*pos];
	if (specifier == 'c')
		return (print_character(va_arg(*args, int), flags));
	else if (specifier == 's')
		return (print_string(va_arg(*args, char *), flags));
	else if (specifier == 'p')
		return (print_pointer(va_arg(*args, void *), flags));
	else if (specifier == 'd' || specifier == 'i')
	{
		if (is_long)
			return (print_number(va_arg(*args, long), flags));
		return (print_number(va_arg(*args, int), flags));
	}
	else if (specifier == 'u')
	{
		if (is_long)
			return (print_unsigned_number(va_arg(*args, unsigned long), flags));
		return (print_unsigned_number(va_arg(*args, unsigned int), flags));
	}
	else if (specifier == 'x' || specifier == 'X')
		return (print_hex_nbr(va_arg(*args, unsigned int), specifier, flags));
	else if (specifier == '%')
		return (print_character('%', flags));
	else
		return (print_raw_char(flags->fd, specifier));
}

static int	handle_flag(char const *str, int *pos, va_list *args, t_ft_printf_flags *flags)
{
	int	is_long;

	*pos = *pos + 1;
	reset_flags(flags);
	if (count_flags(str, pos, flags) == -1)
		return (-1);
	is_long = (str[*pos] == 'l' && (str[*pos + 1] == 'd'
				|| str[*pos + 1] == 'i' || str[*pos + 1] == 'u'));
	if (is_long)
		*pos = *pos + 1;
	return (handle_parameter(str, pos, args, flags, is_long));
}

static int print_format(int fd, const char *str, va_list *args)
{
    t_ft_printf_flags flags;
    int length = 0;
    int i = 0;

    flags.fd = fd;
    reset_flags(&flags);
    while (str[i])
    {
        int written;
        if (str[i] == '%')
        {
            written = handle_flag(str, &i, args, &flags);
            i++;
        }
        else
        {
            int start = i;
            while (str[i] && str[i] != '%')
                i++;
            written = ft_output_write(fd, str + start, i - start);
        }
        if (written < 0)
            return -1;
        length += written;
    }
    return length;
}

int ft_printf(const char *str, ...)
{
    va_list args;
    va_start(args, str);
    int length = print_format(STDOUT_FILENO, str, &args);
    va_end(args);
    return length;
}

int ft_fprintf(int fd, const char *str, ...)
{
    if (fd == STDERR_FILENO)
    {
        int saved_errno = errno;
        ft_output_flush();
        errno = saved_errno;
    }
    va_list args;
    va_start(args, str);
    int length = print_format(fd, str, &args);
    va_end(args);
    return length;
}
