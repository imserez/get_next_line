/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*													+:+ +:+		 +:+	 */
/*   By: serez <marvin@42.fr>					   +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/11/11 10:24:58 by serez			 #+#	#+#			 */
/*   Updated: 2025/11/11 12:23:25 by sjuarez          ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
	{
		return (NULL);
	}
	while (s[i] != '\0')
	{
		if (s[i] == (unsigned char)c)
			return ((char *) &s[i]);
		i++;
	}
	if ((unsigned char)c == '\0')
		return ((char *) &s[i]);
	return (NULL);
}

char	*ft_strjoin(char *s1, char *s2, int *b_read)
{
	size_t		i;
	char		*new;
	size_t		j;

	if (!s1)
		new = malloc(sizeof(char) * (ft_strlen(s2) + 1));
	else
		new = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!new)
	{
		*b_read = -1;
		return ((cl_free(&s1)));
	}
	i = 0;
	j = -1;
	while (s1 && s1[i] != '\0')
	{
		new[i] = s1[i];
		i++;
	}
	while (s2[++j] != '\0')
		new[i++] = s2[j];
	new[i] = '\0';
	cl_free(&s1);
	return (new);
}

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s && s[len] != '\0')
		len++;
	return (len);
}

char	*ft_strdup(const char *src)
{
	size_t	len;
	char	*dup;

	len = 0;
	while (src[len] != '\0')
		len++;
	dup = (char *)malloc(sizeof(char) * (len + 1));
	if (!dup)
		return (NULL);
	len = 0;
	while (src[len] != '\0')
	{
		dup[len] = src[len];
		len++;
	}
	dup[len] = '\0';
	return (dup);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*new;
	size_t	i;
	size_t	slen;

	if (!s)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
		return (ft_strdup(""));
	if (len > slen - start)
		len = slen - start;
	i = 0;
	new = (char *)malloc(sizeof(char) * (len + 1));
	if (!new)
		return (NULL);
	while (s[start] != '\0' && i < len)
		new[i++] = s[start++];
	new[i] = '\0';
	return (new);
}
