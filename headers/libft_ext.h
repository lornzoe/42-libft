/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_ext.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lyanga <lyanga@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 16:31:16 by lyanga            #+#    #+#             */
/*   Updated: 2026/08/07 19:53:09 by lyanga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFTEXT_H

#include <stddef.h>

typedef struct s_strbuf
{
    char    *data;
    size_t  len;    // length of string, excluding \0
    size_t  cap;    // max current malloc'd size of data, not accounting for \0
                    // when resizing, resize to cap * 2 + 1 to account for \0
}   t_strbuf;

/// @brief Creates a new, empty t_strbuf object. Returns void on malloc failure.
/// @param
/// @return pointer to new t_strbuf object, or void on failure.
t_strbuf    *ft_sb_new(void);

/// @brief Appends a char c to the string buffer sb.
/// @param sb string buffer object to append char c to.
/// @param c character to append.
/// @return 1 on success, 0 on failure.
int         ft_sb_appendc(t_strbuf *sb, char c);

/// @brief Appends const char *s to the string buffer sb.
/// @param sb string buffer object to append to.
/// @param s string to append.
/// @return 1 on success, 0 on failure.
int         ft_sb_append(t_strbuf *sb, const char *s);

/// @brief Appends n bytes of const char *s to the string buffer sb. Use when s may not be null-terminated. 
/// @param sb string buffer object will append to.
/// @param s string to append.
/// @param n number of bytes(chars) to append from s.
/// @return 1 on success, 0 on failure.
int         ft_sb_appendn(t_strbuf *sb, const char *s, size_t n);

/// @brief Hands back a malloc'd char * (that is NULL-terminated), and frees the t_strbuf wrapper. sb is invalid after.
/// @param sb string buffer object to finish and free.
/// @return pointer to malloc'd char * containing the string buffer contents, or NULL on failure.
char        *ft_sb_finish(t_strbuf *sb);

/// @brief Frees the t_strbuf object and its internal data. sb is invalid after.
/// @param sb string buffer object to free.
void        ft_sb_free(t_strbuf *sb);

#define LIBFTEXT_H
#endif