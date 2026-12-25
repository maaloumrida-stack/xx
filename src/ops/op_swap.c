/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:35:16 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:35:30 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_ps *ps)
{
	int	tmp;

	if (ps->a.size < 2)
		return ;
	tmp = ps->a.data[0];
	ps->a.data[0] = ps->a.data[1];
	ps->a.data[1] = tmp;
	put_op(ps, OP_SA);
}

void	sb(t_ps *ps)
{
	int	tmp;

	if (ps->b.size < 2)
		return ;
	tmp = ps->b.data[0];
	ps->b.data[0] = ps->b.data[1];
	ps->b.data[1] = tmp;
	put_op(ps, OP_SB);
}

void	ss(t_ps *ps)
{
	int	tmp;

	if (ps->a.size < 2 && ps->b.size < 2)
		return ;
	if (ps->a.size > 1)
	{
		tmp = ps->a.data[0];
		ps->a.data[0] = ps->a.data[1];
		ps->a.data[1] = tmp;
	}
	if (ps->b.size > 1)
	{
		tmp = ps->b.data[0];
		ps->b.data[0] = ps->b.data[1];
		ps->b.data[1] = tmp;
	}
	put_op(ps, OP_SS);
}
