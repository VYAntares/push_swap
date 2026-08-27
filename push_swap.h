/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eahmeti <eahmeti@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 21:10:16 by eahmeti           #+#    #+#             */
/*   Updated: 2025/01/08 23:10:44 by eahmeti          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <limits.h>
# include <stdbool.h>
# include <unistd.h>
# include <stdio.h>

typedef struct s_stack_node
{
	int						value;
	int						current_position;
	int						push_price;
	bool					above_median;
	bool					cheapest;
	struct s_stack_node		*target_node;
	struct s_stack_node		*next;
	struct s_stack_node		*prev;
}						t_stack_node;

// Handle errors-free
void				error_free(t_stack_node **a);
void				free_stack(t_stack_node **stack);
int					error_syntax(char *str);
int					error_repetition(t_stack_node *a, int nbr);

// stack creation
void				init_nodes(t_stack_node *a, t_stack_node *b);
void				stack_init(t_stack_node **a, char **av);
void				set_current_position(t_stack_node *stack);
void				set_current_position(t_stack_node *stack);
void				set_price(t_stack_node *a, t_stack_node *b);
void				set_cheapest(t_stack_node *b);

// linked list utils
void				append_node(t_stack_node **stack, int value);
void				finish_rotation(t_stack_node **s, t_stack_node *n, char c);
void				move_nodes(t_stack_node **a, t_stack_node **b);
t_stack_node		*find_last_node(t_stack_node *head);
t_stack_node		*find_highest(t_stack_node *stack);
t_stack_node		*find_smallest(t_stack_node *stack);
t_stack_node		*return_cheapest(t_stack_node *stack);
bool				stack_sorted(t_stack_node *stack);
int					stack_len(t_stack_node *stack);

// algo
void				tiny_sort(t_stack_node **a);
void				handle_five(t_stack_node **a, t_stack_node **b);
void				big_destroyer(t_stack_node **a, t_stack_node **b);

// commands
void				sa(t_stack_node **a, bool checker);
void				sb(t_stack_node **b, bool checker);
void				ss(t_stack_node **a, t_stack_node **b, bool checker);
void				ra(t_stack_node **a, bool checker);
void				rb(t_stack_node **b, bool checker);
void				rr(t_stack_node **a, t_stack_node **b, bool checker);
void				rra(t_stack_node **a, bool checker);
void				rrb(t_stack_node **b, bool checker);
void				rrr(t_stack_node **a, t_stack_node **b, bool checker);
void				pa(t_stack_node **a, t_stack_node **b, bool checker);
void				pb(t_stack_node **b, t_stack_node **a, bool checker);

#endif
