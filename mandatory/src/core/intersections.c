/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersections.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amn <amn@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 00:00:00 by amn               #+#    #+#             */
/*   Updated: 2025/12/02 22:48:42 by amn              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/miniRT.h"

t_inters	*intersect_world(t_world world, t_ray ray)
{
	t_object	*obj;
	t_inters	*all_intersections;
	t_ray		transformed_ray;

	obj = world.objects;
	all_intersections = NULL;
	while (obj)
	{
		if (obj->type == OBJ_SPHERE)
		{
			transformed_ray = transform_ray(ray, \
				inverse_matrix(obj->shape.sp.trans));
			intersect_sphere(&obj->shape.sp, transformed_ray, \
				&all_intersections);
		}
		else if (obj->type == OBJ_PLANE)
		{
			transformed_ray = transform_ray(ray, \
				inverse_matrix(obj->shape.pl.trans));
			intersect_plane(&obj->shape.pl, transformed_ray, \
				&all_intersections);
		}
		else if (obj->type == OBJ_CYLINDER)
		{
			transformed_ray = transform_ray(ray, \
				inverse_matrix(obj->shape.cy.trans));
			intersect_cylinder(&obj->shape.cy, transformed_ray, \
				&all_intersections);
		}
		obj = obj->next;
	}
	sort_intersections(&all_intersections);
	return (all_intersections);
}
