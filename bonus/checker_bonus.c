/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:31:05 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:31:47 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	has_flag(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (is_flag(argv[i]))
			return (1);
		i = i + 1;
	}
	return (0);
}

static int	init_checker(t_ps *ps, int argc, char **argv)
{
	if (!parse_args(argc, argv, ps))
		return (0);
	init_ranks(ps);
	return (1);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		ok;

	if (argc < 2)
		return (0);
	zero_ps(&ps);
	ps.quiet = 1;
	if (has_flag(argc, argv))
		return (put_error());
	if (!init_checker(&ps, argc, argv))
		return (put_error());
	ok = run_checker(&ps);
	if (ok < 0)
		put_error();
	else if (ok)
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	stack_free(&ps.a);
	stack_free(&ps.b);
	return (ok < 0);
}
