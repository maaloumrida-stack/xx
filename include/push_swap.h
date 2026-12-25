/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:33:41 by oanajbou          #+#    #+#             */
/*   Updated: 2026/12/15 10:33:46 by oanajbou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

# define OP_COUNT 11

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR
}	t_op;

typedef enum e_strategy
{
	ST_SIMPLE,
	ST_MEDIUM,
	ST_COMPLEX,
	ST_ADAPTIVE
}	t_strategy;

typedef struct s_stack
{
	int	*data;
	int	size;
}	t_stack;

typedef struct s_ps
{
	t_stack		a;
	t_stack		b;
	int			cnt[OP_COUNT];
	t_strategy	mode;
	t_strategy	chosen;
	const char	*name;
	const char	*cplx;
	int			bench;
	int			quiet;
	double		disorder;
}	t_ps;

int			parse_args(int argc, char **argv, t_ps *ps);
int			has_duplicate(const t_stack *a, int value);
int			is_flag(const char *str);
int			ft_strcmp(const char *a, const char *b);
int			parse_value(const char *str, int *output);

void		sa(t_ps *ps);
void		sb(t_ps *ps);
void		ss(t_ps *ps);
void		pa(t_ps *ps);
void		pb(t_ps *ps);
void		ra(t_ps *ps);
void		rb(t_ps *ps);
void		rr(t_ps *ps);
void		rra(t_ps *ps);
void		rrb(t_ps *ps);
void		rrr(t_ps *ps);

void		put_op(t_ps *ps, t_op op);
const char	*op_name(t_op op);

void		zero_ps(t_ps *ps);
void		stack_free(t_stack *stack);
int			init_stacks(t_ps *ps, int count);
double		compute_disorder(const t_stack *a);
void		rotate_to_top(t_ps *ps, int index);
int			find_min_index(const t_stack *a);
void		init_ranks(t_ps *ps);

void		ft_putstr_fd(const char *s, int fd);
void		ft_putnbr_fd(long long n, int fd);
int			put_error(void);
void		print_bench(t_ps *ps);

int			is_sorted(const t_stack *a);
void		sort_simple(t_ps *ps);
void		sort_medium(t_ps *ps);
void		sort_complex(t_ps *ps);
void		sort_adaptive(t_ps *ps);

int			bucket_size(int n);
void		drain_bucket(t_ps *ps, int n, int j);
void		phase_two(t_ps *ps, int n, int k);

#endif
