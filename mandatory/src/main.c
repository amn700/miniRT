#include "../includes/miniRT.h"

typedef struct s_world
{
	t_object    *objects;
	t_light     *lights;
}   t_world;

t_world new_world(void)
{ 
	t_world world;

	world.objects = NULL;
	world.lights = NULL;
	return world;
}

void	ft_add_object(t_object **lst, t_object *new)
{
	t_object	*ptr;

	if (!new || !lst)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	ptr = *lst;
	while (ptr->next)
		ptr = ptr->next;
	ptr->next = new;
}

void	ft_add_light(t_light **lst, t_light *new)
{
	t_light	*ptr;

	if (!new || !lst)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	ptr = *lst;
	while (ptr->next)
		ptr = ptr->next;
	ptr->next = new;
}

t_light *new_light(t_tuple point, t_tuple color)
{
	t_light *light = malloc (sizeof(t_light));
	if (!light)
		return NULL;
	light->origin = point;
	light->color = color;
	light->next = NULL;
	return light;
}

t_object *new_object(t_obj_type type, t_shapes shape)
{
	t_object *obj = malloc (sizeof(t_object));
	if (!obj)
		return NULL;
	obj->type = type;
	obj->shape = shape;
	obj->next = NULL;
	return obj;
}

int main(void)
{
	printf("Starting ray tracer...\n");
	mlx_t *ptr = mlx_init(800, 800, "red sphere", false);
	if (!ptr)
	{
		printf("Failed to initialize MLX\n");
		return -1;
	}
	
	mlx_image_t *img = mlx_new_image(ptr, 800, 800);
	if (!img)
	{
		printf("Failed to create image\n");
		return -1;
	}
	
	printf("MLX initialized successfully\n");

	// Create two spheres
	t_sphere red_sphere = sphere();
	red_sphere.material.color = (t_tuple){1, 0, 0, 0};  // Red sphere
	red_sphere.material.diffuse = 0.7;
	red_sphere.material.specular = 0.2;
	red_sphere.trans = translation(-2, 2, 0);  // Upper left position
	
	t_sphere blue_sphere = sphere();
	blue_sphere.material.color = (t_tuple){0, 0, 1, 0};  // Blue sphere
	blue_sphere.material.diffuse = 0.7;
	blue_sphere.material.specular = 0.2;
	blue_sphere.trans = translation(2, -2, 0);  // Lower right position

	t_light light = point_light((t_tuple){-10, 10, -10, 1}, (t_tuple){1, 1, 1, 0});
	
	// Camera setup - corrected coordinates
	t_tuple camera_pos = (t_tuple){0, 0, -4, 1};
	float wall_z = 0.0;  // Wall at z=0, camera at z=-5
	float wall_size = 7.0;
	float pixel_size = wall_size / 800.0;
	float half = wall_size / 2.0;

	for (int y = 0; y < 800; y++)
	{
		for (int x = 0; x < 800; x++)  
		{
			// Convert screen coordinates to world coordinates
			float world_x = -half + pixel_size * x;
			float world_y = half - pixel_size * y;
			
			// Point on the wall in front of the camera
			t_tuple target = (t_tuple){world_x, world_y, wall_z, 1};
			
			// Ray from camera to the target point
			t_tuple direction = normalizing_vector(substract_tuple(target, camera_pos));
			t_ray ray = {camera_pos, direction};
			
			t_inters *intersections = NULL;
			t_tuple final_color = (t_tuple){0, 0, 0, 0};  // Black background
			float closest_t = INFINITY;
			bool hit_something = false;
			
			// Test intersection with red sphere (transformed)
			t_ray red_ray = transform_ray(ray, inverse_matrix(red_sphere.trans));
			if (intersect(&red_sphere, red_ray, &intersections) && intersections)
			{
				float t = hit(intersections);
				if (t > 0 && t < closest_t)  // Valid hit and closer
				{
					closest_t = t;
					t_tuple point = position(ray, t);
					final_color = lighting(red_sphere.material, light, point, 
										  negate_tuple(ray.direction), normal_at(red_sphere, point));
					hit_something = true;
				}
			}
			
			// Test intersection with blue sphere (transformed)
			t_ray blue_ray = transform_ray(ray, inverse_matrix(blue_sphere.trans));
			if (intersect(&blue_sphere, blue_ray, &intersections) && intersections)
			{
				float t = hit(intersections);
				if (t > 0 && t < closest_t)  // Valid hit and closer
				{
					closest_t = t;
					t_tuple point = position(ray, t);
					final_color = lighting(blue_sphere.material, light, point, 
										  negate_tuple(ray.direction), normal_at(blue_sphere, point));
					hit_something = true;
				}
			}
			
			if (hit_something)
			{
				uint32_t c = convert_color(final_color);
				mlx_put_pixel(img, x, y, c);
			}
			
			// Clean up intersections for this pixel
			t_inters *current = intersections;
			while (current)
			{
				t_inters *temp = current;
				current = current->next;
				if (temp->object)
					free(temp->object);
				free(temp);
			}
		}
	}
	
	printf("Rendering complete, displaying image...\n");
	mlx_image_to_window(ptr, img, 0, 0);
	mlx_loop(ptr);    
	return 0;
}


t_inters *intersect_world(t_world world, t_ray ray)
{
	t_object *obj = world.objects;
	t_inters *all_intersections = NULL;

	while (obj)
	{
		if (obj->type == OBJ_SPHERE)
		{
			t_ray transformed_ray = transform_ray(ray, inverse_matrix(obj->shape.sp.trans));
			intersect(&obj->shape.sp, transformed_ray, &all_intersections);
		}
		obj = obj->next;
	}
	return all_intersections;
}
typedef struct s_computations
{
	float		t;
	t_object	*obj;
	t_tuple		point;
	t_tuple		eyev;
	t_tuple		normalv;
	bool		inside;
}			t_comps;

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
	new->t = intersection->t;
	new->obj = intersection->object;
	new->point = position(ray, new->t);
	new->eyev = negate_tuple(ray.direction);  // Eye vector points TO the eye
	
	// Get the sphere from the object
	t_sphere shape = new->obj->shape.sp;
	new->normalv = normal_at(shape, new->point);
	
	// Check if we're inside the object and flip normal if needed
	if (vecs_dot_product(new->normalv, new->eyev) < 0)
	{
		new->normalv = negate_tuple(new->normalv);  // Flip normal if inside
		new->inside = true;
	}
	
	return new;
}

// int main(void)
// {
// 	// Test both normal_at directly and through intersection
// 	t_sphere sp1 = sphere();
// 	printf("Created sphere with center: (%.1f, %.1f, %.1f, %.1f)\n", 
// 		   sp1.center.x, sp1.center.y, sp1.center.z, sp1.center.w);
	
// 	// Test 1: Normal calculation directly
// 	printf("\n=== Test 1: Direct normal calculation ===\n");
// 	t_tuple test_point = (t_tuple){0, 0, -1, 1};
// 	printf("Testing normal at point: (%.1f, %.1f, %.1f, %.1f)\n", 
// 		   test_point.x, test_point.y, test_point.z, test_point.w);
	
// 	t_tuple normal = normal_at(sp1, test_point);
// 	printf("Result normal: (%.1f, %.1f, %.1f, %.1f)\n", 
// 		   normal.x, normal.y, normal.z, normal.w);
// 	printf("Expected normal: (0, 0, -1, 0)\n");
	
// 	// Test 2: Normal calculation through intersection
// 	printf("\n=== Test 2: Normal through intersection ===\n");
// 	t_ray ray = {(t_tuple){0, 0, -5, 1}, (t_tuple){0, 0, 1, 0}};
// 	t_inters *inters = NULL;
	
// 	if (intersect(&sp1, ray, &inters) && inters != NULL)
// 	{
// 		printf("Found intersection at t=%.2f\n", inters->t);
		
// 		t_comps *comps = prepare_computations(inters, ray);
// 		if (comps)
// 		{
// 			printf("comps.point   {%.1f, %.1f, %.1f, %.1f}\n", comps->point.x, comps->point.y, comps->point.z, comps->point.w);
// 			printf("comps.normalv {%.1f, %.1f, %.1f, %.1f}\n", comps->normalv.x, comps->normalv.y, comps->normalv.z, comps->normalv.w);
// 			printf("comps.inside ? %s\n", comps->inside ? "true" : "false");
// 			free(comps);
// 		}
// 	}
// 	else
// 	{
// 		printf("No intersections found\n");
// 	}
	
// 	return 0;
// }


