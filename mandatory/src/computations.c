#include "miniRT.h"

// typedef struct s_computations
// {
// 	float		t;
// 	t_object	*obj;
// 	t_tuple		point;
// 	t_tuple		eyev;
// 	t_tuple		normalv;
// 	bool		inside;
// }			t_comps;

t_comps	*new_comps(void)
{
	t_comps *comp;
	comp = malloc (sizeof (t_comps));
	if (!comp)
		return NULL;
	comp->eyev = (t_tuple){0,0,0,0};
	comp->normalv = (t_tuple){0,0,0,0};
	comp->point = (t_tuple){0,0,0,1};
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
	new->t = hit(intersection);
	new->obj = intersection->object;
	new->point = position(ray, new->t);
	new->eyev = negate_tuple(ray.direction);  // Eye vector points TO the eye
	
	// Get the sphere from the object
	new->normalv = normal_at(new->obj->shape.sp, new->point);
	
	// Check if we're inside the object and flip normal if needed
	if (vecs_dot_product(new->normalv, new->eyev) < 0)
	{
		new->normalv = negate_tuple(new->normalv);  // Flip normal if inside
		new->inside = true;
	}
	
	return new;
}
