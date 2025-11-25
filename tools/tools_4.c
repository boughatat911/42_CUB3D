/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nbougrin <nbougrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:35:36 by nbougrin          #+#    #+#             */
/*   Updated: 2025/11/06 15:35:37 by nbougrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static	size_t	word_len(char const *s, char c)
{
	size_t	len;

	len = 0;
	while (*s && *s++ != c)
		len++;
	return (len);
}

static	size_t	count_words(char const *s, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == c)
			in_word = 0;
		else if (!in_word)
		{
			in_word = 1;
			count++;
		}
		s++;
	}
	return (count);
}

static	char	*ft_strncpy(char *dst, const char *src, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len && src[i] != '\0')
	{
		dst[i] = src[i];
		i++;
	}
	while (i < len)
	{
		dst[i] = '\0';
		i++;
	}
	return (dst);
}

char	**ft_split(char const *s, char c)
{
	size_t		count;
	size_t		i;
	char		**res;

	i = 0;
	if (!s)
		return (NULL);
	count = count_words(s, c);
	res = (char **)ft_malloc(sizeof(char *) * (count + 1), MALLOC);
	while (i < count)
	{
		while (*s && *s == c)
			s++;
		res[i] = ft_malloc(sizeof (char) * (word_len(s, c) + 1), MALLOC);
		if (!res[i])
			ft_malloc(0, FREE);
		ft_strncpy(res[i], s, word_len(s, c));
		res[i++][word_len(s, c)] = '\0';
		s = s + word_len(s, c);
	}
	res[i] = NULL;
	return (res);
}
