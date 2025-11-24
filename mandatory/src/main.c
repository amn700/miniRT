#include "../includes/miniRT.h"

void	ft_add_object(t_object **lst, t_object *new);
void	ft_add_light(t_light **lst, t_light *new);
t_world new_world(void);
t_inters *intersect_world(t_world world, t_ray ray);


bool is_shadowed(t_world world, t_tuple point, t_light *light)
{
	t_tuple v = substract_tuple(light->origin, point);
	float distance = vector_magnitude(v);
	t_tuple direction = normalizing_vector(v);

	t_ray r = {point, direction};
	t_inters *intersections = intersect_world(world, r);
	float h = hit(intersections);
	
	// Free the intersection list
	while (intersections)
	{
		t_inters *next = intersections->next;
		free(intersections);
		intersections = next;
	}
	
	if (h >= 0 && h < distance)
		return true;
	else
		return false;
}

t_tuple shade_hit(t_world world, t_comps *comp)
{
	t_tuple final_color = (t_tuple){0, 0, 0, 0};
	t_light *light = world.lights;

	//loop through all lights in the world
	while (light)
	{
		//add color from each light
		bool in_shadow = is_shadowed(world, comp->over_point, light);
		// Use over_point to avoid shadow acne
		t_tuple light_contribution;
		if (comp->obj->type == OBJ_SPHERE)
		{
			 light_contribution = lighting(comp->obj->shape.sp.material, *light, comp->point, comp->eyev, comp->normalv, in_shadow);		}
		else if (comp->obj->type == OBJ_PLANE)
		{
			 light_contribution = lighting(comp->obj->shape.pl.material, *light, comp->point, comp->eyev, comp->normalv, in_shadow);
		}
		else if (comp->obj->type == OBJ_CYLINDER)
		{
			light_contribution = (t_tuple) {0,0,0,0};
		}
		final_color = add_tuple(final_color, light_contribution);
		light = light->next;
	}
	final_color.w = 0; // Ensure w is 0 for colors
	return final_color;
}


t_tuple color_at(t_world world, t_ray ray)
{
	t_inters *intersections = intersect_world(world, ray);
	if (!intersections)
		return (t_tuple){0, 0, 0, 0}; // Black for no hit
	
	float hit_t = hit(intersections);
	if (hit_t < 0)
	{
		// Clean up and return black
		t_inters *cur = intersections;
		while (cur)
		{
			t_inters *tmp = cur->next;
			if (cur->object)
				free(cur->object);
			free(cur);
			cur = tmp;
		}
		return (t_tuple){0, 0, 0, 0};
	}
	
	// Find the intersection matching the hit t
	// first positive intersection
	t_inters *hit_i = intersections;
	while (hit_i && !f_equal(hit_i->t, hit_t))
		hit_i = hit_i->next;
	
	t_comps *comp = prepare_computations(hit_i, ray);
	t_tuple color = shade_hit(world, comp);
	
	// Clean up
	free(comp);
	t_inters *cur = intersections;
	while (cur)
	{
		t_inters *tmp = cur->next;
		if (cur->object)
			free(cur->object);
		free(cur);
		cur = tmp;
	}
	
	return color;
}



t_object *new_object(t_obj_type type, t_shapes shape);
t_light *new_light(t_tuple point, t_tuple color);

t_matrix orientation(t_tuple left, t_tuple true_up, t_tuple forward)
{
	t_matrix ort;
	ort.mtrx[0][0] = left.x;
	ort.mtrx[0][1] = left.y;
	ort.mtrx[0][2] = left.z;
	ort.mtrx[0][3] = 0;

	ort.mtrx[1][0] = true_up.x;
	ort.mtrx[1][1] = true_up.y;
	ort.mtrx[1][2] = true_up.z;
	ort.mtrx[1][3] = 0;

	ort.mtrx[2][0] = -forward.x;
	ort.mtrx[2][1] = -forward.y;
	ort.mtrx[2][2] = -forward.z;
	ort.mtrx[2][3] = 0;

	ort.mtrx[3][0] = 0;
	ort.mtrx[3][1] = 0;
	ort.mtrx[3][2] = 0;
	ort.mtrx[3][3] = 1;
	return ort;
}

t_matrix view_transformation(t_tuple from, t_tuple to, t_tuple up)
{
	t_tuple forward = normalizing_vector(substract_tuple(to, from));
	t_tuple left = vecs_cross_product(forward, normalizing_vector(up));
	t_tuple true_up = vecs_cross_product(left, forward);
	t_matrix orient = orientation(left, true_up, forward);
	orient.size = 4;
	//construct the orientation matrix
	return (multiply_matrix(orient, translation(-from.x, -from.y, -from.z)));
}

typedef struct s_camera
{
	double		pixel_size;
	double 		h_view;
	double 		v_view;
	double		fov;
	t_matrix	transform;

	double		half_width;
	double		half_height;
}			t_camera;

t_camera	camera(double hsize, double vsize, double field_of_view)
{
	t_camera cam;
	cam.h_view = hsize;
	cam.v_view = vsize;
	cam.fov = field_of_view;
	// cam.pixel_size = 0;
	cam.transform = identity();
	cam.transform.size = 4;
	// cam.pixel_size = 2 * tan(field_of_view / 2) / hsize;
	double half_view = tan(field_of_view / 2);
	double aspect = hsize / vsize;
	if (aspect >= 1)
	{
		cam.half_width = half_view;
		cam.half_height = half_view / aspect;
	}
	else
	{
		cam.half_width = half_view * aspect;
		cam.half_height = half_view;
	}
	cam.pixel_size = (cam.half_width * 2) / cam.h_view;
	return cam;
}

t_ray	ray_for_pixel(t_camera cam, double px, double py)
{
	//the offset from the edge of the canvas to the pixel's center
	double xoffset = (px + 0.5) * cam.pixel_size;
	double yoffset = (py + 0.5) * cam.pixel_size;

	//the untransformed coordinates of the pixel in world space
	double world_x = cam.half_width - xoffset;
	double world_y = cam.half_height - yoffset;

	//using the camera matrix, transform the canvas point and the origin,
	//and then compute the ray's direction vector
	//remember that the canvas is at z = -1
	t_matrix inv = inverse_matrix(cam.transform);
	t_tuple pixel = multiply_matrix_by_tuple(inv, (t_tuple){world_x, world_y, -1, 1});
	t_tuple origin = multiply_matrix_by_tuple(inv, (t_tuple){0, 0, 0, 1});
	t_tuple direction = normalizing_vector(substract_tuple(pixel, origin));
	return (t_ray){origin, direction};
}

mlx_image_t *render(t_camera cam, t_world world)
{
	mlx_t *mlx = mlx_init((int)cam.h_view, (int)cam.v_view, "miniRT", false);
	if (!mlx)
		return NULL;
	mlx_image_t *img = mlx_new_image(mlx, (int)cam.h_view, (int)cam.v_view);
	if (!img)
		return NULL;
	int i = 0;
	int j = 0;
	while (j < (int)cam.v_view)
	{
		i = 0;
		while (i < (int)cam.h_view)
		{
			t_ray ray = ray_for_pixel(cam, (double)i, (double)j);

			t_tuple color = color_at(world, ray);
			uint8_t r = (uint8_t)(fmin(color.x, 1.0) * 255);
			uint8_t g = (uint8_t)(fmin(color.y, 1.0) * 255);
			uint8_t b = (uint8_t)(fmin(color.z, 1.0) * 255);
			uint32_t pixel_color = (r << 24) | (g << 16) | (b << 8) | 0xFF;
			// printf("Pixel (%d, %d): Color R:%d G:%d B:%d\n", i, j, r, g, b);
			mlx_put_pixel(img, i, j, pixel_color);
			i++;
		}
		j++;
	}
	return img;
}

 t_plane plane(void);

int main ()
{
	t_plane floor = plane();

	// t_sphere floor = sphere();
	// floor.trans = rotation_x(M_PI / 2);
	floor.trans = multiply_matrix(translation(0, 0, 3), rotation_x(M_PI / 2));
	// floor.trans = multiply_matrix(rotation_x(M_PI / 2), translation(0, 0, 3));
	floor.material = material();
	floor.material.color = (t_tuple){1, 1, 1, 0};
	floor.material.specular = 0;
	// floor.material.diffuse = 0.9;
	
	// t_sphere left_wall = sphere();
	// left_wall.trans = multiply_matrix(translation(0, 0, 5), multiply_matrix(rotation_y(-M_PI / 4), multiply_matrix(rotation_x(M_PI / 2), scaling(10, 0.01, 10))));
	// left_wall.material = floor.material;

	// t_sphere right_wall = sphere();
	// right_wall.trans = multiply_matrix(translation(0, 0, 5), multiply_matrix(rotation_y(M_PI / 4), multiply_matrix(rotation_x(M_PI / 2), scaling(10, 0.01, 10))));
	// right_wall.material = floor.material;

	t_sphere middle = sphere();
	middle.trans = translation(-0.5, 1, 0.5);
	middle.material = material();
	middle.material.color = (t_tuple){0, 0, 1, 0};
	middle.material.diffuse = 0.7;
	middle.material.specular = 0.3;

	t_sphere right = sphere();
	right.trans = multiply_matrix(translation(1.5, 0.5, -0.5), scaling(0.5, 0.5, 0.5));
	right.material = material();
	right.material.color = (t_tuple){0, 1, 0, 0};
	right.material.diffuse = 0.7;
	right.material.specular = 0.3;

	t_sphere left = sphere();
	left.trans = multiply_matrix(translation(-1.5, 0.33, -0.75), scaling(0.33, 0.33, 0.33));
	left.material = material();
	left.material.color = (t_tuple){1, 0, 0, 0};
	left.material.diffuse = 0.7;
	left.material.specular = 0.3;

	t_world world = new_world();
	ft_add_object(&(world.objects), new_object(OBJ_PLANE, (t_shapes)floor));
	// ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)left_wall));
	// ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)right_wall));
	ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)middle));
	ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)right));
	ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)left));
	// ft_add_light(&(world.lights), new_light((t_tuple){0, 0, -10, 1}, (t_tuple){1, 1, 1, 0}));
	ft_add_light(&(world.lights), new_light((t_tuple){-10, 10, -10, 1}, (t_tuple){1, 1, 1, 0}));

	// t_ray ray =(t_ray){{0, 0, 5, 1}, {0, 0, 1, 0}};
	// t_inters * inter = intersect_world(world, ray);
	// float hit_t = hit(inter);
	// printf("Hit_t: %.2f\n", hit_t);
	// while (inter && !f_equal(inter->t, hit_t))
	// 	inter = inter->next;
	// if (!inter)
	// {
	// 	printf("No intersection found at hit t\n");
	// 	return 0;
	// }
	// t_comps * comp = prepare_computations(inter, ray);
	// t_tuple color = shade_hit(world, comp);
	// printf("Shaded color at hit: R: %.2f, G: %.2f, B: %.2f\n", color.x, color.y, color.z);
	t_camera cam = camera(400, 400, M_PI / 3);
	t_tuple from = (t_tuple){0, 1.5, -5, 1};
	t_tuple to = (t_tuple){0, 1, 0, 1};
	t_tuple up = (t_tuple){0, 1, 0, 0};
	cam.transform = view_transformation(from, to, up);
	mlx_image_t *image = render(cam, world);
	mlx_image_to_ppm(image, "output.ppm", 255);
}

// int main ()
// {
// 	// Create default_world as per specification
// 	t_world world = new_world();
	
// 	// Light at point(-10, 10, -10) with color(1, 1, 1)
// 	ft_add_light(&(world.lights), new_light((t_tuple){-10, 10, -10, 1}, (t_tuple){1, 1, 1, 0}));
	
// 	// First sphere (s1): material.color = (0.8, 1.0, 0.6), diffuse = 0.7, specular = 0.2
// 	t_sphere s1 = sphere();
// 	s1.material.color = (t_tuple){1, 0, 0, 0};
// 	s1.material.diffuse = 0.7;
// 	s1.material.specular = 0.2;
// 	ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)s1));
	
// 	// Second sphere (s2): scaled by 0.5
// 	// t_sphere s2 = sphere();
// 	// s2.trans = scaling(0.5, 0.5, 0.5);
// 	// ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)s2));
	
// 	// Camera setup as per specification: 11x11, FOV = π/2
// 	t_camera cam = camera(1920, 1080, M_PI / 2);
// 	t_tuple from = (t_tuple){0, 0, -5, 1};  // point(0, 0, -5)
// 	t_tuple to = (t_tuple){0, 0, 0, 1};     // point(0, 0, 0)
// 	t_tuple up = (t_tuple){0, 1, 0, 0};     // vector(0, 1, 0)
// 	cam.transform = view_transformation(from, to, up);
	
// 	// Render and test pixel(5, 5)
// 	mlx_image_t *image = render(cam, world);
// 	mlx_image_to_ppm(image, "output.ppm", 255);
	
// 	// Test: pixel_at(image, 5, 5) should be color(0.38066, 0.47583, 0.2855)
// 	t_tuple pixel_color = color_at(world, ray_for_pixel(cam, 5, 5));
// 	printf("pixel_at(5, 5) = color(%.5f, %.5f, %.5f)\n", pixel_color.x, pixel_color.y, pixel_color.z);
// 	printf("Expected:       color(0.38066, 0.47583, 0.2855)\n");
// }
	// printf("pixel_at (5,5): {x: %f, y: %f, z: %f}\n", color_at(world, ray_for_pixel(cam, 5, 5)).x,
	// 										   color_at(world, ray_for_pixel(cam, 5, 5)).y,
	// 										   color_at(world, ray_for_pixel(cam, 5, 5)).z);
	// t_camera cam = camera(201, 101, M_PI / 2);
	// t_ray ray = ray_for_pixel(cam, 100, 50);
	// printf("Ray origin: %.2f, %.2f, %.2f, %.2f\n", ray.origin.x, ray.origin.y, ray.origin.z, ray.origin.w);
	// printf("Ray direction: %.2f, %.2f, %.2f, %.2f\n", ray.direction.x, ray.direction.y, ray.direction.z, ray.direction.w);
	
	// t_camera cam = camera(201, 101, M_PI / 2);
	// t_ray ray = ray_for_pixel(cam, 0, 0);
	// printf("Ray origin: %.2f, %.2f, %.2f, %.2f\n", ray.origin.x, ray.origin.y, ray.origin.z, ray.origin.w);
	// printf("Ray direction: %.2f, %.2f, %.2f, %.2f\n", ray.direction.x, ray.direction.y, ray.direction.z, ray.direction.w);
	
	// t_camera cam = camera(201, 101, M_PI / 2);
	// cam.transform = multiply_matrix(rotation_y(M_PI / 4), translation(0, -2, 5));
	// t_ray ray = ray_for_pixel(cam, 100, 50);
	// printf("Ray origin: %.2f, %.2f, %.2f, %.2f\n", ray.origin.x, ray.origin.y, ray.origin.z, ray.origin.w);
	// printf("Ray direction: %.2f, %.2f, %.2f, %.2f\n", ray.direction.x, ray.direction.y, ray.direction.z, ray.direction.w);
	


	// t_camera cam2 = camera(125, 200, M_PI / 2);
	// printf("Camera2 pixel size: %f\n", cam2.pixel_size);
	// t_tuple from = (t_tuple){1, 3, 2, 1};//
	// t_tuple to = (t_tuple){4, -2, 8, 1};//
	// t_tuple up = (t_tuple){1, 1, 0, 0};

	// t_matrix view = view_transformation(from, to, up);
	// printf("View Transformation Matrix:\n");
	// //draw matrix
	// for (int i = 0; i < view.size; i++)
	// {
	// 	for (int j = 0; j < view.size; j++)
	// 	{
	// 		printf("%f ", view.mtrx[i][j]);
	// 	}
	// 	printf("\n");
	// }

	// t_matrix scl = translation(0, 0, -8);
	// scl.size = 4;
	// printf("Scaling Matrix:\n");
	// for (int i = 0; i < scl.size; i++)
	// {
	// 	for (int j = 0; j < scl.size; j++)
	// 	{
	// 		printf("%.2f ", scl.mtrx[i][j]);
	// 	}
	// 	printf("\n");
	// }
// int main ()
// {
// 	t_world world = new_world();
	
// 	// Create sphere with material
// 	t_sphere outer = sphere();
// 	outer.material.color = (t_tuple){0, 1, 0, 0}; // Green (normalized 0-1)
// 	outer.material.ambient = 1;
// 	outer.material.diffuse = 0.7;
// 	outer.material.specular = 0.2;
// 	outer.material.shininess = 200.0;
	
// 	t_sphere inner = sphere();
// 	inner.trans = scaling(0.5, 0.5, 0.5); // Scale to make it smaller/inner
// 	inner.material.color = (t_tuple){1, 0, 0, 0}; // Red (normalized 0-1)
// 	inner.material.ambient = 1;
// 	inner.material.diffuse = 0.7;
// 	inner.material.specular = 0.2;
// 	inner.material.shininess = 200.0;
// 	// Add objects and lights to world
// 	ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)outer));
// 	ft_add_object(&(world.objects), new_object(OBJ_SPHERE, (t_shapes)inner));
// 	ft_add_light(&(world.lights), new_light((t_tuple){-10, 10, -10, 1}, (t_tuple){1, 1, 1, 0}));
	
// 	t_ray ray = {(t_tuple){0, 0, 0.75, 1}, (t_tuple){0, 0, -1, 0}};
// 	t_tuple color = color_at(world, ray);
// 	printf("color: {%f, %f, %f, %f}\n", color.x, color.y, color.z, color.w);
	
// 	return 0;
// }

// int main()
// {
// 	t_world world = new_world();
// 	t_sphere sp = sphere();
// 	sp.material.color = (t_tuple){0.8, 1.0, 0.6, 0};
// 	sp.material.ambient = 0.1;
// 	sp.material.diffuse = 0.7;
// 	sp.material.specular = 0.2;
// 	sp.material.shininess = 200.0;
// 	// t_sphere sp1 = sphere();
// 	// sp1.material.color = (t_tuple){0.8, 1.0, 0.6, 0};
// 	// sp1.material.ambient = 0.1;
// 	// sp1.material.diffuse = 0.7;
// 	// sp1.material.specular = 0.2;
// 	// sp1.material.shininess = 200.0;

// 	t_ray ray = {(t_tuple){0, 0, 0, 1}, (t_tuple){0, 0, 1, 0}};
// 	t_light light = {(t_tuple){0, 0.25, 0, 1}, (t_tuple){1, 1, 1, 0}, NULL};
// 	world.lights = &light;

// 	t_inters *intersections = NULL;
// 	intersect(&sp, ray, &intersections);
// 	if (!intersections)
// 	{
// 		printf("No intersections\n");
// 		return 1;
// 	}
	
// 	// intersect(&sp1, ray, &intersections);
// 	// if (!intersections)
// 	// {
// 	// 	printf("No intersections\n");
// 	// 	return 1;
// 	// }
// 	float hit_t = hit(intersections);
// 	t_inters *hit_i = intersections;
// 	while (hit_i && !f_equal(hit_i->t, hit_t))
// 		hit_i = hit_i->next;
	
// 	t_comps *comp = prepare_computations(intersections, ray);
// 	t_tuple color = shade_hit(world, comp);
// 	printf("color: {%f, %f, %f, %f}\n", color.x, color.y, color.z, color.w);
// 	// printf("point: {%f, %f, %f, %f}\n", comp->point.x, comp->point.y, comp->point.z, comp->point.w);
// 	// printf("eyev: {%f, %f, %f, %f}\n", comp->eyev.x, comp->eyev.y, comp->eyev.z, comp->eyev.w);
// 	// printf("normalv: {%f, %f, %f, %f}\n", comp->normalv.x, comp->normalv.y, comp->normalv.z, comp->normalv.w);
// 	// printf("%s\n", comp->inside ? "true" : "false");
// 	// t_sphere sp1 = sphere();
// 	// t_inters *intersections = NULL;
// 	// intersect(&sp1, ray1, &intersections);
// 	// t_comps *comps = prepare_computations(intersections, ray1);
// 	// printf("inside: %s\n", comps->inside ? "true": "false");
// 	// printf("comps.point: {%f, %f, %f, %f}\n", comps->point.x, comps->point.y,comps->point.z, comps->point.w);

// 	// printf("comps.eyev: {%f, %f, %f, %f}\n", comps->eyev.x, comps->eyev.y,comps->eyev.z, comps->eyev.w);	
// 	// printf("comps.normalv: {%f, %f, %f, %f}\n", comps->normalv.x, comps->normalv.y,comps->normalv.z, comps->normalv.w);

// 	// printf("%f\n", hit(intersections));
// }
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


