/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:34:50 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:34:59 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	shift_right(t_stack *s)
{
	int	i;

	i = s->size;
	while (i > 0)
	{
		s->data[i] = s->data[i - 1];
		i = i - 1;
	}
	s->size = s->size + 1;
}

static void	shift_left(t_stack *s)
{
	int	i;

	i = 0;
	while (i < s->size - 1)
	{
		s->data[i] = s->data[i + 1];
		i = i + 1;
	}
	s->size = s->size - 1;
}

void	pa(t_ps *ps)
{
	if (ps->b.size == 0)
		return ;
	shift_right(&ps->a);
	ps->a.data[0] = ps->b.data[0];
	shift_left(&ps->b);
	put_op(ps, OP_PA);
}

void	pb(t_ps *ps)
{
	if (ps->a.size == 0)
		return ;
	shift_right(&ps->b);
	ps->b.data[0] = ps->a.data[0];
	shift_left(&ps->a);
	put_op(ps, OP_PB);
}
