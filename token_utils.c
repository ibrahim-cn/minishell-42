/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ican <ican@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 19:56:19 by teraslan          #+#    #+#             */
/*   Updated: 2025/08/10 14:32:41 by ican             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_operators(t_mini *mini, char *src)
{
	if (src[0] == '>' && src[1] == '>')
		return (add_token(mini, mem_absorb(ft_strdup(">>"))), 2);
	if (src[0] == '<' && src[1] == '<')
		return (add_token(mini, mem_absorb(ft_strdup("<<"))), 2);
	if (src[0] == '>')
		return (add_token(mini, mem_absorb(ft_strdup(">"))), 1);
	if (src[0] == '<')
		return (add_token(mini, mem_absorb(ft_strdup("<"))), 1);
	if (src[0] == '|')
		return (add_token(mini, mem_absorb(ft_strdup("|"))), 1);
	return (0);
}

static int	handle_quote_start_end(t_tokenizer *tk)
{
	const char	*src;
	int			*i;

	src = tk->src;
	i = &tk->i;
	if (!tk->inside_quotes)
	{
		tk->inside_quotes = 1;
		tk->char_quote = src[*i];
		(*i)++;
		return (1);
	}
	else if (src[*i] == tk->char_quote)
	{
		if (tk->j == 0)
			tk->pending_empty_token = 1;
		tk->inside_quotes = 0;
		tk->char_quote = 0;
		(*i)++;
		return (1);
	}
	return (0);
}

int	process_quotes(t_tokenizer *tk)
{
	const char	*src;
	int			*i;

	src = tk->src;
	i = &tk->i;
	if (handle_quote_start_end(tk))
		return (1);
	tk->buffer[(tk->j)++] = src[*i];
	(*i)++;
	return (1);
}

void	process_space(t_mini *mini, t_tokenizer *tk)
{
	if (tk->pending_empty_token && tk->j == 0)
	{
		tk->buffer[0] = '\0';
		add_token(mini, mem_absorb(ft_strdup(tk->buffer)));
		tk->pending_empty_token = 0;
	}
	if (tk->j > 0)
	{
		tk->buffer[tk->j] = '\0';
		add_token(mini, mem_absorb(ft_strdup(tk->buffer)));
		tk->j = 0;
	}
}

int	process_operator(t_mini *mini, t_tokenizer *tk)
{
	if (tk->pending_empty_token && tk->j == 0)
	{
		tk->buffer[0] = '\0';
		add_token(mini, mem_absorb(ft_strdup(tk->buffer)));
		tk->pending_empty_token = 0;
	}
	if (tk->j > 0)
	{
		tk->buffer[tk->j] = '\0';
		add_token(mini, mem_absorb(ft_strdup(tk->buffer)));
		tk->j = 0;
	}
	return (handle_operators(mini, (char *)&tk->src[tk->i]));
}
