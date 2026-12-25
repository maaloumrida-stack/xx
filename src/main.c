/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:33:00 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:33:22 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	set_labels(t_ps *ps)
{
	if (ps->chosen == ST_SIMPLE)
		ps->cplx = "O(n^2)";
	else if (ps->chosen == ST_MEDIUM)
		ps->cplx = "O(n*sqrt(n))";
	else
		ps->cplx = "O(n log n)";
	if (ps->mode == ST_SIMPLE)
		ps->name = "Simple";
	else if (ps->mode == ST_MEDIUM)
		ps->name = "Medium";
	else if (ps->mode == ST_COMPLEX)
		ps->name = "Complex";
	else
		ps->name = "Adaptive";
}

static void	dispatch(t_ps *ps)
{
	if (ps->mode == ST_ADAPTIVE)
		sort_adaptive(ps);
	else if (ps->mode == ST_SIMPLE)
	{
		ps->chosen = ST_SIMPLE;
		sort_simple(ps);
	}
	else if (ps->mode == ST_MEDIUM)
	{
		ps->chosen = ST_MEDIUM;
		sort_medium(ps);
	}
	else
	{
		ps->chosen = ST_COMPLEX;
		sort_complex(ps);
	}
}

static int	finish(t_ps *ps, int status)
{
	stack_free(&ps->a);
	stack_free(&ps->b);
	if (status)
		put_error();
	return (status);
}

int	main(int argc, char **argv)
{
	t_ps	ps;

	zero_ps(&ps);
	if (!parse_args(argc, argv, &ps))
		return (finish(&ps, 1));
	if (ps.a.size == 0)
		return (finish(&ps, 0));
	init_ranks(&ps);
	ps.disorder = compute_disorder(&ps.a);
	dispatch(&ps);
	set_labels(&ps);
	if (ps.bench)
		print_bench(&ps);
	return (finish(&ps, 0));
}
