/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_global_helpers_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cfidalgo <cfidalgo@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/13 12:29:07 by cfidalgo          #+#    #+#             */
/*   Updated: 2024/02/17 04:47:24 by cfidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	print_width(int fd, int bytes, char byte_to_print)
{
    char padding[64];
    int remaining = bytes;

    if (remaining <= 0)
        return 0;
    ft_memset(padding, byte_to_print, sizeof(padding));
    while (remaining > 0)
    {
        int chunk = remaining < (int)sizeof(padding) ? remaining : (int)sizeof(padding);
        if (ft_output_write(fd, padding, chunk) < 0)
            return -1;
        remaining -= chunk;
    }
    return bytes;
}
