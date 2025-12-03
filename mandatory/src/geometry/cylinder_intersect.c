/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_intersect.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amn <amn@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 00:00:00 by amn               #+#    #+#             */
/*   Updated: 2025/12/02 22:48:42 by amn              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/miniRT.h"

static void	swap_floats(float *a, float *b)
{
	float	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

static bool	add_cylinder_intersection(t_cylinder *cyl, float t, float y, \
	t_inters **intersections)
{
	t_object	*obj;
	t_inters	*inters;

	if (y <= cyl->minimum || y >= cyl->maximum)
		return (false);
	obj = malloc(sizeof(t_object));
	if (!obj)
		return (false);
	obj->type = OBJ_CYLINDER;
	obj->shape.cy = *cyl;
	obj->next = NULL;
	inters = new_intersection(t, obj);
	if (!inters)
	{
		free(obj);
		return (false);
	}
	ft_add_intersection(intersections, inters);
	return (true);
}

bool	intersect_cylinder(t_cylinder *cyl, t_ray ray, t_inters **intersections)
{
	float	a;
	float	b;
	float	c;
	float	discriminant;
	float	t[2];
	float	y[2];

	a = ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z;
	if (fabs(a) < 1e-6)
		return (true);
	b = 2 * (ray.origin.x * ray.direction.x + ray.origin.z * ray.direction.z);
	c = ray.origin.x * ray.origin.x + ray.origin.z * ray.origin.z - 1;
	discriminant = b * b - 4 * a * c;
	if (discriminant < 0)
		return (true);
	t[0] = (-b - sqrt(discriminant)) / (2 * a);
	t[1] = (-b + sqrt(discriminant)) / (2 * a);
	if (t[0] > t[1])
		swap_floats(&t[0], &t[1]);
	y[0] = ray.origin.y + t[0] * ray.direction.y;
	y[1] = ray.origin.y + t[1] * ray.direction.y;
	add_cylinder_intersection(cyl, t[0], y[0], intersections);
	add_cylinder_intersection(cyl, t[1], y[1], intersections);
	return (true);
}
