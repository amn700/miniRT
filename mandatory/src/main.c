#include "../includes/miniRT.h"

void	ft_add_object(t_object **lst, t_object *new);
void	ft_add_light(t_light **lst, t_light *new);
t_world new_world(void);

t_tuple shade_hit1(t_world world, t_comps *comp)
{
	return li	return lighting(comp->obj->shape->material, world.lights, comp->point, comp->eyev, comp->normalv);
ghting(comp->obj->shape->material, world.lights, comp->point, comp->eyev, comp->normalv);
}

int main()
{
	t_world world = new_world();
	t_sphere sp = sphere();
	t_ray ray1 = {(t_tuple){0, 0, -5, 1}, (t_tuple){0, 0, 1, 0}};

	ft_add_object(&world.objects, &sp);

	t_inters *intersections;
	intersect(&world.objects,ray1, &intersections);
	t_comps *comp = prepare_computations(intersections, ray1);
	t_tuple color = shade_hit1(w, comp);
	printf("{%f, %f, %f, %f}\n", color.x, color.y, color.z, color.w);
	// t_sphere sp1 = sphere();
	// t_inters *intersections = NULL;
	// intersect(&sp1, ray1, &intersections);
	// t_comps *comps = prepare_computations(intersections, ray1);
	// printf("inside: %s\n", comps->inside ? "true": "false");
	// printf("comps.point: {%f, %f, %f, %f}\n", comps->point.x, comps->point.y,comps->point.z, comps->point.w);

	// printf("comps.eyev: {%f, %f, %f, %f}\n", comps->eyev.x, comps->eyev.y,comps->eyev.z, comps->eyev.w);	
	// printf("comps.normalv: {%f, %f, %f, %f}\n", comps->normalv.x, comps->normalv.y,comps->normalv.z, comps->normalv.w);

	// printf("%f\n", hit(intersections));
}
// int main(void)
// {
// 	printf("Starting ray tracer...\n");
// 	mlx_t *ptr = mlx_init(800, 800, "red sphere", false);
// 	if (!ptr)
// 	{
// 		printf("Failed to initialize MLX\n");
// 		return -1;
// 	}
	
// 	mlx_image_t *img = mlx_new_image(ptr, 800, 800);
// 	if (!img)
// 	{
// 		printf("Failed to create image\n");
// 		return -1;
// 	}
	
// 	printf("MLX initialized successfully\n");

// 	t_sphere s1 = sphere();
	// s1.material.color = (t_tuple){0.8, 1, 0.6, 0};
	// s1.material.diffuse = 0.7;
	// s1.material.specular = 0.2;
	// t_sphere s2 = sphere();
	// s2.trans = scaling(0.5,0.5,0.5);
	// t_light light = point_light((t_tuple){-10, 10, -10, 1}, (t_tuple){1, 1, 1, 1});
	// t_world world = new_world();
	
	// ft_add_light(&(world.lights), new_light((t_tuple){-10, 10, -10, 1}, (t_tuple){1, 1, 1, 1}));
	
	// ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)s1));
	// ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)s2));
	// t_inters *inters = intersect_world(world, (t_ray){(t_tuple){0,0,-5,1}, (t_tuple){0,0,1,0}});
	// for(t_inters *ptr = inters; ptr != NULL; ptr = ptr->next)
	// {
		// 	printf("%f\n", ptr->t);
		// }
// 		t_ray ray = (t_ray){(t_tuple){0,0,-5,1}, (t_tuple){0,0,1,0}};
// 		t_inters *inters = NULL;
// 		// puts("here");
// 		intersect(&s1,ray,&inters); 
// 		t_comps *comp = prepare_computations(inters, ray);
		
// 		printf("%f\n",comp->t);

// 		printf("%i\n",comp->obj->type);
// 		printf("%f %f %f\n", comp->point.x, comp->point.y, comp->point.z);
// 	printf("%f %f %f\n", comp->eyev.x, comp->eyev.y, comp->eyev.z);
// 	printf("%f %f %f\n", comp->normalv.x, comp->normalv.y, comp->normalv.z);
// 		printf("%d\n",comp->inside);


// }
	// // Create two spheres
	// t_sphere red_sphere = sphere();
	// red_sphere.material.color = (t_tuple){1, 0, 0, 0};  // Red sphere
	// red_sphere.material.diffuse = 0.7;
	// red_sphere.material.specular = 0.2;
	// // red_sphere.trans = translation(-2, 2, 0);  // Upper left position
	
	// t_sphere blue_sphere = sphere();
	// blue_sphere.material.color = (t_tuple){0, 0, 1, 0};  // Blue sphere
	// blue_sphere.material.diffuse = 0.7;
	// blue_sphere.material.specular = 0.4;
	// t_sphere red_sphere = sphere();
	// blue_sphere.material.color = (t_tuple){1, 0, 0, 0};  // Blue sphere
	// blue_sphere.material.diffuse = 0.7;
	// blue_sphere.material.specular = 0.4;

	// t_object *obj_lst;
	// ft_add_object(&obj_lst, new_object(OBJ_SPHERE, (t_shapes)blue_sphere));
	// ft_add_object(&obj_lst, new_object(OBJ_SPHERE, (t_shapes)red_sphere));

	// t_light *lt_lst;
	// ft_add_light(&lt_lst, new_light((t_tuple){-5, 1, -5, 1}, (t_tuple){1, 1, 1, 1}));
	// ft_add_light(&lt_lst, new_light((t_tuple){5, 1, 5, 1}, (t_tuple){1, 1, 1, 1}));

	// // blue_sphere.trans = translation(2, -2, 0);  // Lower right position

	// t_light light = point_light((t_tuple){-5, 1, -5, 1}, (t_tuple){1, 1, 1, 1});
	
	// // Camera setup - corrected coordinates
	// t_tuple camera_pos = (t_tuple){0, 0, -4, 1};
	// float wall_z = 0.0;  // Wall at z=0, camera at z=-5
	// float wall_size = 7.0;
	// float pixel_size = wall_size / 800.0;
	// float half = wall_size / 2.0;

	// // intersect_world(world, t_ray ray);
	// for (int y = 0; y < 800; y++)
	// {
	// 	for (int x = 0; x < 800; x++)  
	// 	{
	// 		// Convert screen coordinates to world coordinates
	// 		float world_x = -half + pixel_size * x;
	// 		float world_y = half - pixel_size * y;
			
	// 		// Point on the wall in front of the camera
	// 		t_tuple target = (t_tuple){world_x, world_y, wall_z, 1};
			
	// 		// Ray from camera to the target point
	// 		t_tuple direction = normalizing_vector(substract_tuple(target, camera_pos));
	// 		t_ray ray1 = {camera_pos, direction};
			
	// 		t_inters *intersections = NULL;
	// 		t_tuple final_color = (t_tuple){0, 0, 0, 0};  // Black background
	// 		float closest_t = INFINITY;
	// 		bool hit_something = false;
	// 		// t_comps * comp = prepare_computations();
	// 		t_ray blue_ray = transform_ray(ray1, inverse_matrix(blue_sphere.trans));


	// 		// intersections = intersect_world(world, blue_ray);


			// if (intersect(&blue_sphere, blue_ray, &intersections) && intersections)
	// 		{
	// 			float t = hit(intersections);
	// 			if (t > 0 && t < closest_t)  // Valid hit and closer
	// 			{
	// 				closest_t = t;
	// 				t_tuple point = position(ray1, t);
	// 				final_color = lighting(blue_sphere.material, light, point, 
	// 									  negate_tuple(ray1.direction), normal_at(blue_sphere, point));
	// 				hit_something = true;
	// 			}
	// 		}
			
	// 		if (hit_something)
	// 		{
	// 			uint32_t c = convert_color(final_color);
	// 			mlx_put_pixel(img, x, y, c);
	// 		}
	// 		// Clean up intersections for this pixel
	// 		t_inters *current = intersections;
	// 		while (current)
	// 		{
	// 			t_inters *temp = current;
	// 			current = current->next;
	// 			if (temp->object)
	// 				free(temp->object);
			
	// 			free(temp);
	// 		}
	// 	}
	// }
	
	// printf("Rendering complete, displaying image...\n");
	// mlx_image_to_window(ptr, img, 0, 0);
	// mlx_loop(ptr);    
// 	return 0;
// }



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


