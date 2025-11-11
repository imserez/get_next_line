/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*													+:+ +:+		 +:+	 */
/*   By: serez <marvin@42.fr>					   +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/11/11 10:24:50 by serez			 #+#	#+#			 */
/*   Updated: 2025/11/11 12:24:26 by sjuarez          ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 200
# endif

# include <limits.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

//  utils
char	*ft_strchr(const char *s, int c);
char	*ft_strjoin(char *s1, char *s2, int *b_read);
char	*ft_substr(char const *s, unsigned int start, size_t len);
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *src);
//  core
char	*cl_free(char **curr_val);
char	*read_lines(char *curr_val, int fd);
char	*get_valid_line(char *curr_val, char *nl_pos);
char	*clean_rest(char *curr_val, char *nl_pos);
char	*get_next_line(int fd);

#endif
