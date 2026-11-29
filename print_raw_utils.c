/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_raw_utils_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cfidalgo <cfidalgo@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/17 01:22:20 by cfidalgo          #+#    #+#             */
/*   Updated: 2024/02/17 01:23:03 by cfidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

int	print_raw_char(int fd, char c)
{
	return (ft_output_write(fd, &c, 1));
}

int	print_raw_string(int fd, char *str)
{
	if (!str)
		str = "(null)";
	return (ft_output_write(fd, str, ft_strlen(str)));
}
