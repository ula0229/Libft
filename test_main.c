#include "libft.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

static int	g_run = 0;
static int	g_ok = 0;

# define CHECK(desc, cond) do { \
	g_run++; \
	if (cond) { g_ok++; printf("[OK]   %s\n", desc); } \
	else printf("[FAIL] %s\n", desc); \
} while (0)

static void	free_split_result(char **sp)
{
	int	i;

	if (!sp)
		return ;
	i = 0;
	while (sp[i])
	{
		free(sp[i]);
		i++;
	}
	free(sp);
}

char	test_upper(unsigned int i, char c)
{
	(void)i;
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

void	test_star(unsigned int i, char *c)
{
	if (i % 2 == 0)
		*c = '*';
}

int	main(void)
{
	char	buf1[100];
	char	buf2[100];
	char	*s;
	char	**split;

	printf("=== TIPO DE CARACTER ===\n");
	CHECK("isalpha('a')", ft_isalpha('a') != 0);
	CHECK("isalpha('5')", ft_isalpha('5') == 0);
	CHECK("isdigit('5')", ft_isdigit('5') != 0);
	CHECK("isdigit('a')", ft_isdigit('a') == 0);
	CHECK("isalnum('a')", ft_isalnum('a') != 0);
	CHECK("isalnum('!')", ft_isalnum('!') == 0);
	CHECK("isascii(65)", ft_isascii(65) != 0);
	CHECK("isascii(-1)", ft_isascii(-1) == 0);
	CHECK("isprint('A')", ft_isprint('A') != 0);
	CHECK("isprint('\\n')", ft_isprint('\n') == 0);
	CHECK("toupper('a')==A", ft_toupper('a') == 'A');
	CHECK("tolower('A')==a", ft_tolower('A') == 'a');

	printf("=== STRINGS / MEMORIA BASICA ===\n");
	CHECK("strlen(hola)", ft_strlen("hola") == strlen("hola"));
	CHECK("strlen(vacio)", ft_strlen("") == 0);

	memset(buf1, 'x', 10);
	ft_memset(buf2, 'x', 10);
	CHECK("memset", memcmp(buf1, buf2, 10) == 0);

	memset(buf1, 'z', 10);
	ft_bzero(buf1, 10);
	CHECK("bzero", buf1[0] == 0 && buf1[9] == 0);

	strcpy(buf1, "testeo");
	ft_memcpy(buf2, buf1, 7);
	CHECK("memcpy", strcmp(buf1, buf2) == 0);

	strcpy(buf1, "123456789");
	memmove(buf1 + 2, buf1, 5);
	strcpy(buf2, "123456789");
	ft_memmove(buf2 + 2, buf2, 5);
	CHECK("memmove overlap", memcmp(buf1, buf2, 9) == 0);

	s = ft_strchr("hola mundo", 'm');
	CHECK("strchr encuentra", s && *s == 'm');
	s = ft_strchr("hola", 'z');
	CHECK("strchr no encuentra", s == NULL);
	s = ft_strchr("hola", '\0');
	CHECK("strchr busca \\0", s && *s == '\0');

	s = ft_strrchr("hola hola", 'h');
	CHECK("strrchr ultima ocurrencia", s && strcmp(s, "hola") == 0);

	CHECK("strncmp iguales", ft_strncmp("abc", "abc", 3) == 0);
	CHECK("strncmp difieren", ft_strncmp("abc", "abd", 3) < 0);
	CHECK("strncmp n=0", ft_strncmp("abc", "xyz", 0) == 0);

	memset(buf1, '\0', 100);
	buf1[0] = 'F';
	buf1[1] = 'o';
	buf1[2] = 'o';
	CHECK("strlcpy basico",
		ft_strlcpy(buf2, "Hola", 20) == 4 && strcmp(buf2, "Hola") == 0);
	CHECK("strlcpy truncado",
		ft_strlcpy(buf2, "Hola Mundo", 5) == 10 && strcmp(buf2, "Hola") == 0);

	strcpy(buf1, "Foo");
	CHECK("strlcat basico",
		ft_strlcat(buf1, "Bar", 20) == 6 && strcmp(buf1, "FooBar") == 0);

	printf("=== BUSQUEDA / COMPARACION ===\n");
	s = (char *)ft_memchr("hola mundo", 'm', 10);
	CHECK("memchr encuentra", s && *s == 'm');
	s = (char *)ft_memchr("hola", 'z', 4);
	CHECK("memchr no encuentra", s == NULL);

	CHECK("memcmp iguales", ft_memcmp("abc", "abc", 3) == 0);
	CHECK("memcmp difieren", ft_memcmp("abc", "abd", 3) < 0);

	s = ft_strnstr("hola mundo", "mun", 10);
	CHECK("strnstr encuentra", s && strcmp(s, "mundo") == 0);
	s = ft_strnstr("hola mundo", "mun", 5);
	CHECK("strnstr fuera de limite", s == NULL);
	s = ft_strnstr("hola", "", 4);
	CHECK("strnstr little vacio", s != NULL && strcmp(s, "hola") == 0);

	CHECK("atoi positivo", ft_atoi("42") == 42);
	CHECK("atoi negativo", ft_atoi("-42") == -42);
	CHECK("atoi espacios", ft_atoi("   123") == 123);
	CHECK("atoi con texto despues", ft_atoi("42abc") == 42);
	CHECK("atoi solo texto", ft_atoi("abc") == 0);

	printf("=== MEMORIA DINAMICA ===\n");
	s = (char *)ft_calloc(5, sizeof(char));
	CHECK("calloc no NULL", s != NULL);
	CHECK("calloc en cero", s[0] == 0 && s[4] == 0);
	free(s);

	s = ft_strdup("hola");
	CHECK("strdup copia correcta", strcmp(s, "hola") == 0);
	free(s);

	printf("=== PARTE 2 ===\n");
	s = ft_substr("hola mundo", 5, 5);
	CHECK("substr basico", strcmp(s, "mundo") == 0);
	free(s);
	s = ft_substr("hola", 10, 5);
	CHECK("substr start fuera de rango", strcmp(s, "") == 0);
	free(s);

	s = ft_strjoin("hola ", "mundo");
	CHECK("strjoin", strcmp(s, "hola mundo") == 0);
	free(s);

	s = ft_strtrim("   hola mundo!!!", " !");
	CHECK("strtrim", strcmp(s, "hola mundo") == 0);
	free(s);
	s = ft_strtrim("!!!", "!");
	CHECK("strtrim todo recortado", strcmp(s, "") == 0);
	free(s);

	split = ft_split("hola  mundo   feliz", ' ');
	CHECK("split cantidad palabras",
		split[0] && split[1] && split[2] && !split[3]);
	CHECK("split contenido",
		strcmp(split[0], "hola") == 0 && strcmp(split[1], "mundo") == 0
		&& strcmp(split[2], "feliz") == 0);
	free_split_result(split);
	split = ft_split("", ' ');
	CHECK("split string vacio", split[0] == NULL);
	free_split_result(split);

	s = ft_itoa(0);
	CHECK("itoa(0)", strcmp(s, "0") == 0);
	free(s);
	s = ft_itoa(-123);
	CHECK("itoa(-123)", strcmp(s, "-123") == 0);
	free(s);
	s = ft_itoa(INT_MIN);
	CHECK("itoa(INT_MIN)", strcmp(s, "-2147483648") == 0);
	free(s);
	s = ft_itoa(INT_MAX);
	CHECK("itoa(INT_MAX)", strcmp(s, "2147483647") == 0);
	free(s);

	s = ft_strmapi("hola", test_upper);
	CHECK("strmapi", strcmp(s, "HOLA") == 0);
	free(s);

	strcpy(buf1, "hola");
	ft_striteri(buf1, test_star);
	CHECK("striteri", strcmp(buf1, "*o*a") == 0);

	printf("\n--- salida visual de las _fd (revisar a ojo) ---\n");
	ft_putstr_fd("putstr_fd: hola\n", 1);
	ft_putnbr_fd(-2147483648, 1);
	ft_putchar_fd('\n', 1);
	ft_putendl_fd("putendl_fd: deberia tener salto de linea", 1);

	printf("\n=== RESULTADO: %d/%d pruebas pasaron ===\n", g_ok, g_run);
	return (g_run != g_ok);
}
