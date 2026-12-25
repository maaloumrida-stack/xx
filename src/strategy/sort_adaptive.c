/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:39:48 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:39:54 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptive(t_ps *ps)
{
	if (ps->disorder < 0.2)
	{
		ps->chosen = ST_SIMPLE;
		sort_simple(ps);
	}
	else if (ps->disorder < 0.5)
	{
		ps->chosen = ST_MEDIUM;
		sort_medium(ps);
	}
	else
	{
		ps->chosen = ST_COMPLEX;
		sort_complex(ps);
	}
}
