/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:36:44 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:36:52 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] && a[i] == b[i])
		i = i + 1;
	return ((unsigned char)a[i] - (unsigned char)b[i]);
}

int	is_flag(const char *str)
{
	if (!ft_strcmp(str, "--simple") || !ft_strcmp(str, "--medium")
		|| !ft_strcmp(str, "--complex") || !ft_strcmp(str, "--adaptive")
		|| !ft_strcmp(str, "--bench"))
		return (1);
	return (0);
}

static int	read_sign(const char *str, int *i, int *sign)
{
	*sign = 1;
	*i = 0;
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
			*sign = -1;
		*i = *i + 1;
	}
	return (str[*i] != '\0');
}

int	parse_value(const char *str, int *output)
{
	long	value;
	int		sign;
	int		i;

	if (!read_sign(str, &i, &sign))
		return (0);
	value = 0;
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > 2147483648L)
			return (0);
		i = i + 1;
	}
	if (sign == 1 && value > 2147483647L)
		return (0);
	*output = (int)(sign * value);
	return (1);
}

int	has_duplicate(const t_stack *a, int value)
{
	int	i;

	i = 0;
	while (i < a->size)
	{
		if (a->data[i] == value)
			return (1);
		i = i + 1;
	}
	return (0);
}
