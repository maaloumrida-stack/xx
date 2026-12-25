/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:40:07 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:40:19 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	put_disorder(t_ps *ps)
{
	int	v;

	v = (int)(ps->disorder * 10000.0 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(v / 100, 2);
	write(2, ".", 1);
	if (v % 100 < 10)
		write(2, "0", 1);
	ft_putnbr_fd(v % 100, 2);
	ft_putstr_fd("%\n", 2);
}

static void	put_cnt(t_ps *ps, int op, int sep)
{
	const char	*s;
	int			i;

	s = op_name((t_op)op);
	i = 0;
	while (s[i])
		i = i + 1;
	write(2, s, i - 1);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(ps->cnt[op], 2);
	if (sep)
		write(2, " ", 1);
}

static void	put_row(t_ps *ps, int first, int last)
{
	int	op;

	ft_putstr_fd("[bench] ", 2);
	op = first;
	while (op <= last)
	{
		put_cnt(ps, op, op < last);
		op = op + 1;
	}
	write(2, "\n", 1);
}

void	print_bench(t_ps *ps)
{
	int	total;
	int	i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		total = total + ps->cnt[i];
		i = i + 1;
	}
	put_disorder(ps);
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(ps->name, 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(ps->cplx, 2);
	ft_putstr_fd("\n[bench] total_ops: ", 2);
	ft_putnbr_fd(total, 2);
	write(2, "\n", 1);
	put_row(ps, OP_SA, OP_PB);
	put_row(ps, OP_RA, OP_RRR);
}

double	compute_disorder(const t_stack *a)
{
	long long	mistakes;
	long long	pairs;
	int			i;
	int			j;

	mistakes = 0;
	pairs = (long long)a->size * (a->size - 1) / 2;
	i = 0;
	while (i < a->size)
	{
		j = i + 1;
		while (j < a->size)
		{
			if (a->data[i] > a->data[j])
				mistakes = mistakes + 1;
			j = j + 1;
		}
		i = i + 1;
	}
	if (pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)pairs);
}
