/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchaib <mohchaib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/01 00:00:00 by amn700            #+#    #+#             */
/*   Updated: 2025/09/15 02:39:57 by mohchaib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"
/*
	⚠️ Things to keep in mind for parsing:

	Identifiers (A, C, L, sp, pl, cy) must be followed by the right number of arguments.

	Values (coords, colors, FOV, ratios) should be valid and within range.
*/


/*
Your program must take as its first argument a scene description file with the .rt
extension.
◦ Each type of element can be separated by one or more line breaks.
◦ Each type of information from an element can be separated by one or more
spaces.
◦ Each type of element can be set in any order in the file.
◦ Elements defined by a capital letter can only be declared once in the scene.
The first piece of information for each element is the type identifier (composed
of one or two characters), followed by all specific information for each object
in a strict order
*/
void	errors_map(int code)
{
	if (code == 1)
		printf("Error:\nwrong file extension. needed (*.rt)\n");
	if (code == 2)
		printf("");
}

bool	check_extension(char *file)
{
	int	i;

	i = 0;
	while (file[i] && file[i] != '.')
		i++;
	if (!file[i])
		return (false);
	i++;
	if (ft_strcmp(&file[i], "rt") == 0)
		return (true);
	return (false);
}

bool	complete_parsing(char *file, t_data *data)
{
	if (!check_extension(file))
		return (errors_map(1), false);
	if (!extract_data(file, data))
		return (false);
	
}
