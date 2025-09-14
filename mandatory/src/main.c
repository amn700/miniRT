/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/01 00:00:00 by amn700            #+#    #+#             */
/*   Updated: 2025/09/14 21:08:23 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

bool	check_extension(char *file)
{
	int i = 0;
	while (file[i] && file[i] != '.')
		i++;
	if (!file[i])
		return (false);
	i++;
	if (ft_strcmp(&file[i], "rt") == 0)
		return (true);
	return (false);
}

bool extract_data(char *file)
{
	int fd = open (file, O_RDONLY , 0644);
	if (fd < 0)
		return (false);
}

int	main(int argc, char **argv)
{
	printf("miniRT - 42 Project\n");
	if (argc < 2)
	{
		printf("Usage: %s <scene_file.rt>\n", argv[0]);
		return (1);
	}
	if (!check_extension(argv[1]))
		return (1);
	if (!extract_data())
		return (1);
	printf("Scene file: %s\n", argv[1]);
	return (0);
}
