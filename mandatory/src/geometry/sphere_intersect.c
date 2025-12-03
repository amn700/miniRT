/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere_intersect.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amn <amn@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 00:00:00 by amn               #+#    #+#             */
/*   Updated: 2025/12/03 04:01:39 by amn              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/miniRT.h"

static t_object	*create_sphere_object(t_sphere *sp)
{
	t_object	*obj;

	obj = malloc(sizeof(t_object));
	if (!obj)
		return (NULL);
	obj->type = OBJ_SPHERE;
	obj->shape.sp = *sp;
	obj->next = NULL;
	return (obj);
}

bool	intersect_sphere(t_sphere *sp, t_ray ray, t_inters **intersections)
{
	t_tuple		sp_to_ray;
	float		a;
	float		b;
	float		c;
	float		discriminant;
	float		xs[2];
	t_object	*obj1;
	t_object	*obj2;

	sp_to_ray = substract_tuple(ray.origin, sp->center);
	a = vecs_dot_product(ray.direction, ray.direction);
	b = 2 * vecs_dot_product(ray.direction, sp_to_ray);
	c = vecs_dot_product(sp_to_ray, sp_to_ray) - 1;
	discriminant = ((b * b) - (4 * a) * c);
	if (discriminant < 0)
		return (false);
	xs[0] = (-b - sqrt(discriminant)) / (2 * a);
	xs[1] = (-b + sqrt(discriminant)) / (2 * a);
	obj1 = create_sphere_object(sp);
	obj2 = create_sphere_object(sp);
	if (!obj1 || !obj2)
		return (free(obj1), free(obj2), false);
	ft_add_intersection(intersections, new_intersection(xs[0], obj1));
	ft_add_intersection(intersections, new_intersection(xs[1], obj2));
	sort_intersections(intersections);
	return (true);
}
