/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:37:40 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:37:53 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	zero_ps(t_ps *ps)
{
	int	i;

	ps->a.data = NULL;
	ps->a.size = 0;
	ps->b.data = NULL;
	ps->b.size = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		ps->cnt[i] = 0;
		i = i + 1;
	}
	ps->mode = ST_ADAPTIVE;
	ps->chosen = ST_ADAPTIVE;
	ps->name = "";
	ps->cplx = "";
	ps->bench = 0;
	ps->quiet = 0;
	ps->disorder = 0.0;
}

void	stack_free(t_stack *stack)
{
	free(stack->data);
	stack->data = NULL;
	stack->size = 0;
}

int	init_stacks(t_ps *ps, int count)
{
	ps->a.data = NULL;
	ps->a.size = 0;
	ps->b.data = NULL;
	ps->b.size = 0;
	ps->a.data = malloc(sizeof(int) * count);
	ps->b.data = malloc(sizeof(int) * count);
	if (ps->a.data == NULL || ps->b.data == NULL)
	{
		stack_free(&ps->a);
		stack_free(&ps->b);
		return (0);
	}
	return (1);
}

static int	rank_of(int value, const int *values, int n)
{
	int	smaller;
	int	i;

	smaller = 0;
	i = 0;
	while (i < n)
	{
		if (values[i] < value)
			smaller = smaller + 1;
		i = i + 1;
	}
	return (smaller);
}

void	init_ranks(t_ps *ps)
{
	int	i;

	i = 0;
	while (i < ps->a.size)
	{
		ps->b.data[i] = ps->a.data[i];
		i = i + 1;
	}
	i = 0;
	while (i < ps->a.size)
	{
		ps->a.data[i] = rank_of(ps->b.data[i], ps->b.data, ps->a.size);
		i = i + 1;
	}
}
