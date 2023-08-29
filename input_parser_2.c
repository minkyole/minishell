#include "minishell.h"

int	count_word(char *str)
{
	int	i;
    int count;
    int flag;

	i = 0;
    count = 0;
    flag = 1;
	while (str[i] != '\0')
	{
		if (str[i + 1] != '\0' && str[i + 2] != '\0' && \
		(!(ft_memcmp(&str[i], ">>>", 3)) || !ft_memcmp(&str[i], "<<<", 3)))
		{
			ft_putstr_fd("redirection input error\n", 2);
			return (0);
		}
		if (flag != 3 && str[i] == '\'')
		{
			if (flag == 2)
			{
				count++;
				flag = 1;
                i++;
                continue ;
			}
			flag = 2;
		}
		if (flag != 2 && str[i] == '\"')
		{
			if (flag == 3)
			{
				count++;
				flag = 1;
                i++;
                continue ;
			}
			flag = 3;
		}
		if(flag == 2 || flag == 3)
		{
			i++;
			continue ;
		}
		if (str[i] == ' ') 
			flag = 1;
		else if (str[i + 1] != '\0' && (!ft_memcmp(&str[i], ">>", 2) || \
		!ft_memcmp(&str[i], "<<", 2)))
		{
			flag = 1;
			count++;
			i++;
		}
		else if (str[i] == '|' || str[i] == '>' || str[i] == '<')
		{
			flag = 1;
			count++;
		}
		else if (str[i] == '$')
		{
			flag = 0;
			count++;
		}
		else
		{
			if (flag == 1)
				count++;
			flag = 0;
		}
		i++;
	}
	if (flag == 2 || flag == 3) // 따움표 안닫힘
		return (-1);
	return (count);
}
