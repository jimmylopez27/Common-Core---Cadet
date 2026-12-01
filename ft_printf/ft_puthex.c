/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbalayan <jbalayan@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 14:42:10 by jbalayan          #+#    #+#             */
/*   Updated: 2026/10/15 15:47:38 by jbalayan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putlhex(unsigned int nbr)
{
	int		count;
	char	*lower_hex;

	lower_hex = "0123456789abcdef";
	count = 0;
	if (nbr >= 16)
		count += ft_putlhex(nbr / 16);
	write(1, &lower_hex[nbr % 16], 1);
	count++;
	return (count);
}

static int	ft_putuhex(unsigned int nbr)
{
	int		count;
	char	*upper_hex;

	upper_hex = "0123456789ABCDEF";
	count = 0;
	if (nbr >= 16)
		count += ft_putuhex(nbr / 16);
	write(1, &upper_hex[nbr % 16], 1);
	count++;
	return (count);
}

int	ft_puthex(unsigned int nbr, char spec)
{
	if (spec == 'x')
		return (ft_putlhex(nbr));
	else
		return (ft_putuhex(nbr));
}
