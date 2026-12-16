/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psaldana <psaldana@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 19:00:21 by psaldana          #+#    #+#             */
/*   Updated: 2026/12/15 19:00:27 by psaldana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_digits(long nb)
{
	int	len;

	len = 1;
	while (nb >= 10)
	{
		nb /= 10;
		len++;
	}
	return (len);
}

static void	fill_digits(char *str, long nb, int len)
{
	while (len > 0)
	{
		str[len - 1] = (nb % 10) + '0';
		nb /= 10;
		len--;
	}
}

char	*ft_itoa(int n)
{
	long	nb;
	int		len;
	int		sign;
	char	*str;

	nb = n;
	sign = (nb < 0);
	if (sign)
		nb = -nb;
	len = count_digits(nb);
	str = (char *)malloc(sizeof(char) * (len + sign + 1));
	if (!str)
		return (NULL);
	str[len + sign] = '\0';
	if (sign)
		str[0] = '-';
	fill_digits(str + sign, nb, len);
	return (str);
}
