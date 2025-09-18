/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extraction.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchaib <mohchaib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 00:53:04 by mohchaib          #+#    #+#             */
/*   Updated: 2025/09/17 03:00:38 by mohchaib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"


void	skip_spaces(char *line, int *i)
{
	while (line[*i] == 32 || (line[*i]>= 9 && line[*i]<= 13))
		(*i)++;
}

bool	extract_ambient_light(char *line, t_data *data)
{
	int  i = 0;
	skip_spaces(line, &i);
	// A floating-point value between 0.0 and 1.0.
	data->ambl.l_ratio = 0;
	// Each component must be in the range 0–255
	data->ambl.color = (t_tuple){0,0,0,2};
	return (true);
}

bool	extract_camera(char *line, t_data *data)
{
	int  i = 0;
	skip_spaces(line, &i);
	data->cam.coord = (t_cords){0,0,0,1};
	// A normalized direction vector that shows where the camera looks
	//Each component is a float, in the range [-1, 1].
	// Must not be the zero vector (0,0,0).
	data->cam.orient_v= (t_cords){0,0,0,0};
	//A positive integer, in degrees.
	// Must be in the range [0, 180].
	data->cam.fov = 0;
	return (true);
}

bool	extract_light(char *line, t_data *data)
{
	int  i = 0;
	skip_spaces(line, &i);
	data->light->coord = (t_cords){0,0,0,1};
	// A floating-point value between 0.0 and 1.0
	data->light->b_ratio = 0;
	// Each component must be in the range 0–255
	data->light->color = (t_tuple){0,0,0,2};
	return (true);
}

bool	duplication_check(char *line)
{
	int i = 0;
	skip_spaces(line, &i);
	if (line[i])
		return (false);
	return (true);
}

bool	extract_data(char *file, t_data *data)
{
	char	*line;
	int		fd;

	(void)data;  // Mark as intentionally unused for now
	fd = open (file, O_RDONLY , 0644);
	if (fd < 0)
		return (false);
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
	}
	return (true);
}
