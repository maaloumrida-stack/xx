/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:32:10 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:32:48 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

int	read_line(char *buf, int max)
{
	int		i;
	int		r;
	char	c;

	i = 0;
	r = read(0, &c, 1);
	while (r > 0 && c != '\n')
	{
		if (i >= max - 1)
			return (-1);
		buf[i] = c;
		i = i + 1;
		r = read(0, &c, 1);
	}
	buf[i] = '\0';
	if (r < 0)
		return (-1);
	return (r > 0 || i > 0);
}

static int	same_op(const char *s, const char *name)
{
	int	i;

	i = 0;
	while (name[i] != '\n' && s[i] == name[i])
		i = i + 1;
	return (name[i] == '\n' && s[i] == '\0');
}

int	op_from_str(const char *s)
{
	int	op;

	op = 0;
	while (op < OP_COUNT)
	{
		if (same_op(s, op_name((t_op)op)))
			return (op);
		op = op + 1;
	}
	return (-1);
}

static void	apply_op(t_ps *ps, int op)
{
	if (op == OP_SA)
		sa(ps);
	else if (op == OP_SB)
		sb(ps);
	else if (op == OP_SS)
		ss(ps);
	else if (op == OP_PA)
		pa(ps);
	else if (op == OP_PB)
		pb(ps);
	else if (op == OP_RA)
		ra(ps);
	else if (op == OP_RB)
		rb(ps);
	else if (op == OP_RR)
		rr(ps);
	else if (op == OP_RRA)
		rra(ps);
	else if (op == OP_RRB)
		rrb(ps);
	else
		rrr(ps);
}

int	run_checker(t_ps *ps)
{
	char	buf[8];
	int		r;
	int		op;

	r = read_line(buf, 8);
	while (r > 0)
	{
		op = op_from_str(buf);
		if (op < 0)
			return (-1);
		apply_op(ps, op);
		r = read_line(buf, 8);
	}
	if (r < 0)
		return (-1);
	return (ps->b.size == 0 && is_sorted(&ps->a));
}
