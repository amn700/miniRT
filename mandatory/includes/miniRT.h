/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchaib <mohchaib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/01 00:00:00 by amn700            #+#    #+#             */
/*   Updated: 2025/09/17 22:22:09 by mohchaib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <unistd.h>
# include <float.h>
# include <stdbool.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <math.h>
// # include "../MLX42/include/MLX42/MLX42.h"
// # include "../get_next_line/get_next_line.h"
// # include "../libft/libft.h"
# include "parsing.h"
# include "execution.h"


float	vector_magnitude(t_tuple v);
t_tuple	normalizing_vector(t_tuple v);
float	vecs_dot_product(t_tuple va, t_tuple vb);
t_tuple	vecs_cross_product(t_tuple va, t_tuple vb);
t_tuple Hadamard_product(t_tuple a, t_tuple b);

bool	f_equal(float a, float b);

bool	tuple_comparison(t_tuple a, t_tuple b);
t_tuple add_tuple(t_tuple a, t_tuple b);
t_tuple substract_tuple(t_tuple a, t_tuple b);
t_tuple negate_tuple(t_tuple a);
t_tuple tuple_scalar_mult(t_tuple a, float scalar);
t_tuple tuple_scalar_divide(t_tuple a, float scalar);
#endif
