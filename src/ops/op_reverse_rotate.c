/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_reverse_rotate.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:36:14 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:36:25 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_ps *ps)
{
	int	tmp;
	int	i;

	if (ps->a.size < 2)
		return ;
	tmp = ps->a.data[ps->a.size - 1];
	i = ps->a.size - 1;
	while (i >= 0)
	{
		if (i == 0)
			ps->a.data[i] = tmp;
		else
			ps->a.data[i] = ps->a.data[i - 1];
		i = i - 1;
	}
	put_op(ps, OP_RRA);
}

void	rrb(t_ps *ps)
{
	int	tmp;
	int	i;

	if (ps->b.size < 2)
		return ;
	tmp = ps->b.data[ps->b.size - 1];
	i = ps->b.size - 1;
	while (i >= 0)
	{
		if (i == 0)
			ps->b.data[i] = tmp;
		else
			ps->b.data[i] = ps->b.data[i - 1];
		i = i - 1;
	}
	put_op(ps, OP_RRB);
}

static void	rotate_down_silent(t_stack *s)
{
	int	tmp;
	int	i;

	if (s->size < 2)
		return ;
	tmp = s->data[s->size - 1];
	i = s->size - 1;
	while (i > 0)
	{
		s->data[i] = s->data[i - 1];
		i = i - 1;
	}
	s->data[0] = tmp;
}

void	rrr(t_ps *ps)
{
	if (ps->a.size < 2 && ps->b.size < 2)
		return ;
	rotate_down_silent(&ps->a);
	rotate_down_silent(&ps->b);
	put_op(ps, OP_RRR);
}
