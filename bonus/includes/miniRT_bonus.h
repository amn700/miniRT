/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: codespace <codespace@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/01 00:00:00 by amn700            #+#    #+#             */
/*   Updated: 2025/12/07 08:04:55 by codespace        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_BONUS_H
# define MINIRT_BONUS_H

# include <unistd.h>
# include <float.h>
# include <stdbool.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <math.h>
# include "../MLX42/include/MLX42/MLX42.h"
# include "../get_next_line/get_next_line.h"
# include "../libft/libft.h"
# include "types_bonus.h"
# include "math_ops_bonus.h"
# include "geometry_bonus.h"
# include "core_bonus.h"
# include "lighting_bonus.h"
# include "parsing_bonus.h"
# include "rendering_bonus.h"
# include "utils_bonus.h"

void	free_objects_and_lights(t_data *data);
// # define M_PI		3.14159265358979323846

typedef struct s_data
{
	t_ambient_light	ambl;
	t_camera		cam;
	t_light			*light;
	t_object		*object;
	t_world			world;
	mlx_t			*ptr;
	mlx_image_t		*img;
}	t_data;

#endif
