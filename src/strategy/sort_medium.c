/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:38:57 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:39:04 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	bucket_count(int n)
{
	int	k;

	k = 1;
	while (k * k < n)
		k = k + 1;
	return (k);
}

int	bucket_size(int n)
{
	int	k;

	k = bucket_count(n);
	return ((n + k - 1) / k);
}

static void	phase_one(t_ps *ps, int n, int k)
{
	int	w;
	int	j;
	int	m;
	int	visited;

	w = bucket_size(n);
	j = 0;
	while (j < k)
	{
		m = ps->a.size;
		visited = 0;
		while (visited < m)
		{
			if (ps->a.data[0] / w == j)
				pb(ps);
			else
				ra(ps);
			visited = visited + 1;
		}
		j = j + 1;
	}
}

void	phase_two(t_ps *ps, int n, int k)
{
	int	j;

	j = k - 1;
	while (j >= 0)
	{
		drain_bucket(ps, n, j);
		j = j - 1;
	}
}

void	sort_medium(t_ps *ps)
{
	int	n;
	int	k;

	if (ps->a.size <= 5)
	{
		sort_simple(ps);
		return ;
	}
	if (is_sorted(&ps->a))
		return ;
	n = ps->a.size;
	k = bucket_count(n);
	phase_one(ps, n, k);
	phase_two(ps, n, k);
}
