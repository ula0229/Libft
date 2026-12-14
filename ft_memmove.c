#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	if (d < s)
	{
		i = 0;
		while (i < len)
		{
			d[i] = s[i];
			i = i + 1;
		}
	}
	else
	{
		i = len;
		while (i > 0)
		{
			i = i - 1;
			d[i] = s[i];
		}
	}
	return (dst);
}
