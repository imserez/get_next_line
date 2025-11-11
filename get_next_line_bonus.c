/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*													+:+ +:+		 +:+	 */
/*   By: serez <marvin@42.fr>					   +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/11/11 10:24:41 by serez			 #+#	#+#			 */
/*   Updated: 2025/11/11 12:22:31 by sjuarez          ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*cl_free(char **curr_val)
{
	free(*curr_val);
	*curr_val = NULL;
	return (NULL);
}

char	*read_lines(char *curr_val, int fd)
{
	int		b_read;
	char	*tmp_buf;

	tmp_buf = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!tmp_buf)
		return (cl_free(&curr_val));
	b_read = 1;
	while (b_read > 0 && !ft_strchr(curr_val, '\n'))
	{
		b_read = read(fd, tmp_buf, BUFFER_SIZE);
		if (b_read > 0)
		{
			tmp_buf[b_read] = '\0';
			curr_val = ft_strjoin(curr_val, tmp_buf, &b_read);
		}
	}
	free(tmp_buf);
	if (b_read < 0)
		return (cl_free(&curr_val));
	return (curr_val);
}

char	*get_valid_line(char *curr_val, char *nl_pos)
{
	size_t	len;

	if (!nl_pos)
		return (ft_substr(curr_val, 0, ft_strlen(curr_val)));
	len = (nl_pos - curr_val) + 1;
	return (ft_substr(curr_val, 0, len));
}

char	*clean_rest(char *curr_val, char *nl_pos)
{
	char	*rest;

	if (!nl_pos)
		return (cl_free(&curr_val));
	++nl_pos;
	if (*nl_pos == '\0')
		rest = NULL;
	else
		rest = ft_substr(nl_pos, 0, ft_strlen(nl_pos));
	cl_free(&curr_val);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*curr_val[FOPEN_MAX];
	char		*tmp_buf;

	if (fd < 0 || fd >= FOPEN_MAX)
		return (NULL);
	if (!curr_val[fd] || (curr_val[fd] && !ft_strchr(curr_val[fd], '\n')))
		curr_val[fd] = read_lines(curr_val[fd], fd);
	if (!curr_val[fd])
		return (cl_free(&curr_val[fd]));
	tmp_buf = get_valid_line(curr_val[fd], ft_strchr(curr_val[fd], '\n'));
	if (!tmp_buf)
		return (cl_free(&curr_val[fd]));
	curr_val[fd] = clean_rest(curr_val[fd], ft_strchr(curr_val[fd], '\n'));
	return (tmp_buf);
}
