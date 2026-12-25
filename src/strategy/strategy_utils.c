/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:38:01 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:38:05 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(const t_stack *a)
{
	int	i;

	i = 0;
	while (i + 1 < a->size)
	{
		if (a->data[i] > a->data[i + 1])
			return (0);
		i = i + 1;
	}
	return (1);
}

void	rotate_to_top(t_ps *ps, int index)
{
	int	forward;
	int	backward;

	if (index == 0 || ps->a.size < 2)
		return ;
	forward = index;
	backward = ps->a.size - index;
	if (forward <= backward)
	{
		while (forward > 0)
		{
			ra(ps);
			forward = forward - 1;
		}
	}
	else
	{
		while (backward > 0)
		{
			rra(ps);
			backward = backward - 1;
		}
	}
}

static int	find_max(t_ps *ps, int n, int j)
{
	int	w;
	int	i;
	int	p;
	int	best;

	w = bucket_size(n);
	p = -1;
	best = 0;
	i = 0;
	while (i < ps->b.size)
	{
		if (ps->b.data[i] / w == j && (p == -1 || ps->b.data[i] > best))
		{
			p = i;
			best = ps->b.data[i];
		}
		i = i + 1;
	}
	return (p);
}

static void	bring_max_top(t_ps *ps, int p)
{
	int	rot;

	if (p <= ps->b.size - p)
	{
		rot = p;
		while (rot > 0)
		{
			rb(ps);
			rot = rot - 1;
		}
	}
	else
	{
		rot = ps->b.size - p;
		while (rot > 0)
		{
			rrb(ps);
			rot = rot - 1;
		}
	}
}

void	drain_bucket(t_ps *ps, int n, int j)
{
	int	p;

	while (1)
	{
		p = find_max(ps, n, j);
		if (p == -1)
			return ;
		bring_max_top(ps, p);
		pa(ps);
	}
}
