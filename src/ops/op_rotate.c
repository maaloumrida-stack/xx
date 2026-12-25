/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_rotate.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:35:56 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:36:02 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_ps *ps)
{
	int	tmp;
	int	i;

	if (ps->a.size < 2)
		return ;
	tmp = ps->a.data[0];
	i = 0;
	while (i < ps->a.size)
	{
		if (i == ps->a.size - 1)
			ps->a.data[i] = tmp;
		else
			ps->a.data[i] = ps->a.data[i + 1];
		i = i + 1;
	}
	put_op(ps, OP_RA);
}

void	rb(t_ps *ps)
{
	int	tmp;
	int	i;

	if (ps->b.size < 2)
		return ;
	tmp = ps->b.data[0];
	i = 0;
	while (i < ps->b.size)
	{
		if (i == ps->b.size - 1)
			ps->b.data[i] = tmp;
		else
			ps->b.data[i] = ps->b.data[i + 1];
		i = i + 1;
	}
	put_op(ps, OP_RB);
}

static void	rotate_up_silent(t_stack *s)
{
	int	tmp;
	int	i;

	if (s->size < 2)
		return ;
	tmp = s->data[0];
	i = 0;
	while (i < s->size - 1)
	{
		s->data[i] = s->data[i + 1];
		i = i + 1;
	}
	s->data[s->size - 1] = tmp;
}

void	rr(t_ps *ps)
{
	if (ps->a.size < 2 && ps->b.size < 2)
		return ;
	rotate_up_silent(&ps->a);
	rotate_up_silent(&ps->b);
	put_op(ps, OP_RR);
}
