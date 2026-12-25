/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:37:07 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:37:17 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_values(int argc, char **argv)
{
	int	count;
	int	i;
	int	value;

	count = 0;
	i = 1;
	while (i < argc)
	{
		if (is_flag(argv[i]))
			i = i + 1;
		else if (parse_value(argv[i], &value))
		{
			count = count + 1;
			i = i + 1;
		}
		else
			return (-1);
	}
	return (count);
}

static void	parse_flags(int argc, char **argv, t_ps *ps)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (is_flag(argv[i]))
		{
			if (!ft_strcmp(argv[i], "--simple"))
				ps->mode = ST_SIMPLE;
			else if (!ft_strcmp(argv[i], "--medium"))
				ps->mode = ST_MEDIUM;
			else if (!ft_strcmp(argv[i], "--complex"))
				ps->mode = ST_COMPLEX;
			else if (!ft_strcmp(argv[i], "--adaptive"))
				ps->mode = ST_ADAPTIVE;
			else
				ps->bench = 1;
		}
		i = i + 1;
	}
}

static int	parse_values(int argc, char **argv, t_ps *ps)
{
	int	i;
	int	value;

	i = 1;
	while (i < argc)
	{
		if (!is_flag(argv[i]) && parse_value(argv[i], &value))
		{
			if (has_duplicate(&ps->a, value))
			{
				stack_free(&ps->a);
				stack_free(&ps->b);
				return (0);
			}
			ps->a.data[ps->a.size] = value;
			ps->a.size = ps->a.size + 1;
		}
		i = i + 1;
	}
	return (1);
}

int	parse_args(int argc, char **argv, t_ps *ps)
{
	int	count;

	count = count_values(argc, argv);
	if (count < 0)
		return (0);
	if (count == 0)
		return (1);
	if (!init_stacks(ps, count))
		return (0);
	parse_flags(argc, argv, ps);
	return (parse_values(argc, argv, ps));
}
