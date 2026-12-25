/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:38:26 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:38:41 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_ps *ps)
{
	int	x;
	int	y;
	int	z;

	if (ps->a.size == 2 && ps->a.data[0] > ps->a.data[1])
		sa(ps);
	if (ps->a.size < 3)
		return ;
	x = ps->a.data[0];
	y = ps->a.data[1];
	z = ps->a.data[2];
	if (x > y && x > z)
		ra(ps);
	else if (y > x && y > z)
		rra(ps);
	if (ps->a.data[0] > ps->a.data[1])
		sa(ps);
}

int	find_min_index(const t_stack *a)
{
	int	i;
	int	pos;

	pos = 0;
	i = 1;
	while (i < a->size)
	{
		if (a->data[i] < a->data[pos])
			pos = i;
		i = i + 1;
	}
	return (pos);
}

void	sort_simple(t_ps *ps)
{
	int	pos;

	while (ps->a.size > 3 && !is_sorted(&ps->a))
	{
		pos = find_min_index(&ps->a);
		rotate_to_top(ps, pos);
		pb(ps);
	}
	sort_three(ps);
	while (ps->b.size > 0)
		pa(ps);
}
