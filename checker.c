/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eahmeti <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 23:58:24 by eahmeti           #+#    #+#             */
/*   Updated: 2025/01/08 23:58:26 by eahmeti          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

int	strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	while (i < n && s1[i] != '\0' && s2[i] != '\0')
	{
		if (s1[i] != s2[i])
			return ((unsigned char)(s1[i]) - (unsigned char)(s2[i]));
		i++;
	}
	if (i < n)
		return ((unsigned char)(s1[i]) - (unsigned char)(s2[i]));
	return (0);
}

static int	execute_instruction(char *line, t_stack_node **a, t_stack_node **b)
{
	if (!strncmp(line, "sa\n", 3))
		sa(a, true);
	else if (!strncmp(line, "sb\n", 3))
		sb(b, true);
	else if (!strncmp(line, "ss\n", 3))
		ss(a, b, true);
	else if (!strncmp(line, "pa\n", 3))
		pa(a, b, true);
	else if (!strncmp(line, "pb\n", 3))
		pb(b, a, true);
	else if (!strncmp(line, "ra\n", 3))
		ra(a, true);
	else if (!strncmp(line, "rb\n", 3))
		rb(b, true);
	else if (!strncmp(line, "rr\n", 3))
		rr(a, b, true);
	else if (!strncmp(line, "rra\n", 4))
		rra(a, true);
	else if (!strncmp(line, "rrb\n", 4))
		rrb(b, true);
	else if (!strncmp(line, "rrr\n", 4))
		rrr(a, b, true);
	else
		return (0);
	return (1);
}

static void	process_instructions(t_stack_node **a, t_stack_node **b)
{
	char	*line;

	while (1)
	{
		line = get_next_line(0);
		if (!line)
			break ;
		if (!execute_instruction(line, a, b))
		{
			free(line);
			error_free(a);
			if (*b)
				free_stack(b);
			exit(1);
		}
		free(line);
	}
}

int	main(int ac, char **av)
{
	t_stack_node	*a;
	t_stack_node	*b;

	a = NULL;
	b = NULL;
	if (ac == 1 || (ac == 2 && !av[1][0]))
		return (0);
	stack_init(&a, av + 1);
	process_instructions(&a, &b);
	if (stack_sorted(a) && !b)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(&a);
	if (b)
		free_stack(&b);
	return (0);
}
