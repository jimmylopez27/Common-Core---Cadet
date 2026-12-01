/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbalayan <jbalayan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/08 09:34:56 by jbalayan          #+#    #+#             */
/*   Updated: 2026/10/08 10:56:09 by jbalayan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

unsigned int	ft_lstsize(t_list *lst)
{
	unsigned int	node_length;
	t_list			*node_nav;

	node_nav = lst;
	node_length = 0;
	while (node_nav != NULL)
	{
		node_nav = node_nav->next;
		node_length++;
	}
	return (node_length);
}
/*
#include <stdio.h>

int	main(void)
{
	int		num1;
	int		num2;
	int		num3;
	t_list	node1;
	t_list	node2;
	t_list	node3;

	num1 = 1;
	num2 = 2;
	num3 = 3;
	node1.content = &num1;
	node1.next = NULL;
	node2.content = &num2;
	node2.next = NULL;
	node1.next = &node2;
	node3.content = &num3;
	node3.next = NULL;
	node2.next = &node3;
	printf("Address of node1.next: %p\n", (void *)node1.next);
	printf("Address of node2: %p\n", &node2);
	printf("Address of node2.next: %p\n", (void *)node2.next);
	printf("Address of node3: %p\n", &node3);
	printf("Length of Node: %d\n", ft_lstsize(&node1));
	return (0);
}
*/
