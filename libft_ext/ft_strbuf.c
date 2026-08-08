/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strbuf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lyanga <lyanga@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 16:52:11 by lyanga            #+#    #+#             */
/*   Updated: 2026/08/08 15:16:45 by lyanga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_ext.h"
#include <stdlib.h>
#include <string.h>

static int resize_data(t_strbuf *sb, size_t new_len)
{
	if (sb->cap > new_len)
		return 1;

	size_t new_cap = 1;
	while (new_len > new_cap)
		new_cap <<= 1;

	char *s = malloc(sizeof(char) * new_cap);
	if (!s)
		return 0;

	if (sb->data != NULL)
	{
		for (size_t i = 0; i < sb->len; ++i)
		{
			s[i] = sb->data[i];
		}
	}
	
	char* temp = sb->data;
	sb->data = s;
	if (temp != NULL)
		free(temp);
	return 1;
}

t_strbuf    *ft_sb_new(void)
{
	t_strbuf *ret = malloc(sizeof(t_strbuf));
	if (ret == NULL)
		return NULL;

	ret->data = NULL;
	ret->len = 0;
	ret->cap = 0;

	return ret;
}

int         ft_sb_appendc(t_strbuf *sb, char c)
{
	if (!sb || sb == NULL)
		return 0;
	size_t new_len = sb->len + 1;
	if (!resize_data(sb, new_len))
		return 0;
	sb->data[sb->len] = c;
	sb->len = new_len;
	return 1;
}

int         ft_sb_append(t_strbuf *sb, const char *s)
{
	if (!sb || sb == NULL)
		return 0;
	if (!s || *s == '\0') // nothing to append to, technically a success?
		return 1;
	size_t s_len = strlen(s);
	size_t new_len = sb->len + s_len;
	if (!resize_data(sb, new_len))
		return 0;
	for (size_t i = 0; i < s_len; ++i)
		sb->data[sb->len + i] = s[i];
	sb->len = new_len;
	return 1;
}

int         ft_sb_appendn(t_strbuf *sb, const char *s, size_t n)
{
	if (!sb || sb == NULL)
		return 0;
	if (!s || n == 0)
		return 1;
	size_t new_len = sb->len + n;
	if (!resize_data(sb, new_len))
		return 0;
	for (size_t i = 0; i < n; ++i)
	{
		// if there is a null terminator early, there's risk of accessing non-malloc'd memory
		// break early before potentially going into non-malloc'd memory
		if (s[i] == '\0')
		{
			new_len = sb->len + i;
			break;
		}
		sb->data[sb->len + i] = s[i];
	}
	sb->len = new_len;
	return 1;
}

char        *ft_sb_finish(t_strbuf *sb)
{
	if (!sb || sb == NULL)
		return NULL;
	if (!resize_data(sb, sb->len + 1))
	{
		ft_sb_free(sb);
		return NULL;
	}
	sb->data[sb->len] = '\0';
	char *ret = sb->data;
	free(sb);
	return ret;
}

void        ft_sb_free(t_strbuf *sb)
{
	if (!sb || sb == NULL)
		return;
	if (sb->data != NULL)
		free(sb->data);
	free(sb);
}
