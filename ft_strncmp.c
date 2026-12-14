#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;
	unsigned char	a;
	unsigned char	b;

	i = 0;
	while (i < n)
	{
		a = s1[i];
		b = s2[i];
		if (a != b)
			return (a - b);
		if (a == '\0')
			return (0);
		i++;
	}
	return (0);
}
