#include "miniRT_bonus.h"

// typedef struct s_computations
// {
// 	float		t;
// 	t_object	*obj;
// 	t_tuple		point;
// 	t_tuple		eyev;
// 	t_tuple		normalv;
// 	bool		inside;
// }			t_comps;

t_tuple cylinder_normal_at(t_cylinder cyl, t_tuple point);
t_comps	*new_comps(void)
{
	t_comps *comp;
	comp = malloc (sizeof (t_comps));
	if (!comp)
		return NULL;
	comp->eyev = (t_tuple){0,0,0,0};
	comp->normalv = (t_tuple){0,0,0,0};
	comp->reflectv = (t_tuple){0,0,0,0};
	comp->point = (t_tuple){0,0,0,1};
	comp->over_point = (t_tuple){0,0,0,1};
	comp->t = 0.0;
	comp->obj = NULL;
	comp->inside = false;
	return comp;
}

t_comps	*prepare_computations(t_inters *intersection, t_ray ray)
{
	t_comps *new = new_comps();
	if (!new)
		return NULL;
	new->t = intersection->t;
	new->obj = intersection->object;
	new->point = position(ray, new->t);
	new->eyev = negate_tuple(ray.direction);  // Eye vector points TO the eye
	
	// Get the normal based on object type
	if (new->obj->type == OBJ_SPHERE)
		new->normalv = sphere_normal_at(new->obj->shape.sp, new->point);
	else if (new->obj->type == OBJ_PLANE)
		new->normalv = plane_normal_at(new->obj->shape.pl);
	else if (new->obj->type == OBJ_CYLINDER)
		new->normalv = cylinder_normal_at(new->obj->shape.cy, new->point);

	// Calculate over_point BEFORE flipping normal - always offset away from true surface
	// Use larger epsilon for planes to prevent shadow acne at shallow angles
	// float epsilon = /*(new->obj->type == OBJ_PLANE) ? PLANE_EPSILON : */EPSILON;
	t_tuple original_normal = new->normalv;
	
	// Check if we're inside the object and flip normal if needed
	if (vecs_dot_product(new->normalv, new->eyev) < 0)
	{
		new->inside = true;
		new->normalv = negate_tuple(new->normalv);  // Flip normal for shading
		// For inside hits, offset in opposite direction (toward eye)
		new->over_point = add_tuple(new->point, tuple_scalar_mult(new->normalv, EPSILON));
	}
	else
	{
		new->inside = false;
		// For outside hits, offset along original normal (away from surface)
		new->over_point = add_tuple(new->point, tuple_scalar_mult(original_normal, EPSILON));
	}
	new->reflectv = reflect(ray.direction, new->normalv);
	return new;
}
