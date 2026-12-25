/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:39:15 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:39:24 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	bit_count(int n)
{
	int	bits;

	bits = 0;
	while (((n - 1) >> bits) != 0)
		bits = bits + 1;
	return (bits);
}

static void	radix_pass(t_ps *ps, int bit, int n)
{
	int	i;
	int	rank;

	i = 0;
	while (i < n)
	{
		rank = ps->a.data[0];
		if (((rank >> bit) & 1) == 0)
			pb(ps);
		else
			ra(ps);
		i = i + 1;
	}
	while (ps->b.size > 0)
		pa(ps);
}

void	sort_complex(t_ps *ps)
{
	int	n;
	int	bit;
	int	bits;

	if (ps->a.size <= 5)
	{
		sort_simple(ps);
		return ;
	}
	n = ps->a.size;
	bits = bit_count(n);
	bit = 0;
	while (bit < bits && !is_sorted(&ps->a))
	{
		radix_pass(ps, bit, n);
		bit = bit + 1;
	}
}
