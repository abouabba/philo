/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouabba <abouabba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 04:12:54 by abouabba          #+#    #+#             */
/*   Updated: 2025/05/17 04:29:46 by abouabba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

int is_valid_number(char *str)
{
    int i;

    i = 0;
    if (!str || str[0] == '\0') // Check for empty string
        return (0);
    while (str[i])
    {
        if (!ft_isdigit(str[i]))
            return (0);
        i++;
    }
    return (1);
}

int ft_atoi(const char *str)
{
    int i;
    unsigned long n;
    int sign;

    i = 0;
    n = 0;
    sign = 1;
    while (str[i] == ' ' || str[i] == '\n' || str[i] == '\t' || str[i] == '\v'
        || str[i] == '\f' || str[i] == '\r')
        i++;
    if (str[i] == '+' || str[i] == '-')
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }
    while (ft_isdigit(str[i]))
    {
        if (n > (9223372036854775807UL - (str[i] - '0')) / 10)
            return (sign == 1 ? -1 : 0); // Handle overflow
        n = n * 10 + (str[i] - '0');
        i++;
    }
    return (n * sign);
}