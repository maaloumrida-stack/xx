/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:34:00 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:34:12 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*op_name(t_op op)
{
	if (op == OP_SA)
		return ("sa\n");
	if (op == OP_SB)
		return ("sb\n");
	if (op == OP_SS)
		return ("ss\n");
	if (op == OP_PA)
		return ("pa\n");
	if (op == OP_PB)
		return ("pb\n");
	if (op == OP_RA)
		return ("ra\n");
	if (op == OP_RB)
		return ("rb\n");
	if (op == OP_RR)
		return ("rr\n");
	if (op == OP_RRA)
		return ("rra\n");
	if (op == OP_RRB)
		return ("rrb\n");
	return ("rrr\n");
}

void	put_op(t_ps *ps, t_op op)
{
	const char	*s;
	int			i;

	if (ps->quiet)
		return ;
	s = op_name(op);
	i = 0;
	while (s[i])
		i = i + 1;
	write(1, s, i);
	ps->cnt[op] = ps->cnt[op] + 1;
}
