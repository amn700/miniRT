#ifndef PARSING_H
#define PARSING_H

#include <stdint.h>
// # include "../MLX42/include/MLX42/MLX42.h"

typedef struct s_matrix
{
    float   mtrx[4][4];
    int     size;
}           t_matrix;

typedef struct s_propo
{
	float	xy;
	float	xz;
	float	yx;
	float	yz;
	float	zx;
	float	zy;
}	t_propo;

typedef struct s_tuple
{
	float	x;
	float	y;
	float	z;
	float	w;
}			t_tuple;

typedef struct s_ray
{
    t_tuple origin;//point
    t_tuple direction;//vector
}   		t_ray;
////////////////////////////////////////////////
typedef enum e_obj_type
{
    OBJ_SPHERE,
    OBJ_PLANE,
    OBJ_CYLINDER
}		t_obj_type;

typedef struct s_material
{
    t_tuple			color;
    float           ambient;
    float           diffuse;
    float           specular;
    float           shininess;
}			t_material;

typedef struct s_sphere
{
	t_tuple	center;
	float	diam;
	t_matrix trans;
	t_material material;
}			t_sphere;

typedef struct s_plane
{
	t_tuple	point;
	t_tuple	normal;
	t_matrix trans;
	t_material material;
}			t_plane;

typedef struct s_cylinder
{
	t_tuple	center;
	t_tuple	axis;
	float	diameter;
	float	height;
	t_matrix trans;
	t_material material;

	float minimum;
	float maximum;

	// bool closed;
}			t_cylinder;

typedef union u_shape
{
	t_sphere    sp;
	t_plane     pl;
	t_cylinder  cy;
} t_shapes;

typedef struct s_object
{
    t_obj_type		type;
    t_shapes		shape;
    struct s_object	*next;
}   				t_object;

// typedef struct s_rgb
// {
// 	uint8_t	red;
// 	uint8_t	green;
// 	uint8_t	blue;
// 	uint8_t	alpha;
// }			t_rgba;

typedef struct s_light
{
	t_tuple			origin;
	t_tuple			color;
	float			brightness;
	struct s_light	*next;
}			t_light;

typedef struct s_inters
{
    float               t;
    t_object            *object;
    struct s_inters     *next;
}                       t_inters;
///////////////////////////////////////////////
t_plane		plane(void);
t_cylinder	cylinder(void);
char		**ft_split_rt(char const *s, char *charset);
t_tuple		plane_normal_at(t_plane pl);
void	ft_add_object(t_object **lst, t_object *new);
void	ft_add_light(t_light **lst, t_light *new);
void	errors_map(int code);


// typedef struct s_Color_duo
// {
// 	uint32_t		color1;
// 	uint32_t		color2;
// }					t_Color_duo;


// typedef struct s_Camera
// {
// 	t_tuple	coord;
// 	t_tuple	orient_v;
// 	int		fov;
// }			t_Camera;

// typedef struct s_Ambient_light
// {
// 	float	l_ratio;
// 	t_tuple	color;
// }			t_Ambient_light;

// typedef struct s_light
// {
// 	t_tuple			origin;
// 	float			b_ratio;
// 	t_tuple			color; // bonus only
// 	struct s_light	*next;
// }			t_light;



//square-pyramid
//Octahedron
// Dodecahedron
// Icosahedron
//Hexagonal Pyramid
//cuboid
//Ellipsoid
//trio-pyramid
//torus
//paraboloid
//hyperboloid
//cone
// Triangular Prism
// Hexagonal Prism
//cube

// typedef struct s_data
// {
// 	t_Ambient_light	ambl;
// 	t_Camera		cam;
// 	t_light			*light;
// 	// t_object		*object;


// 	// mlx_t			*ptr;
// 	// mlx_image_t		*img;
// }   				t_data;

typedef struct s_Ambient_light
{
	float	l_ratio;
	t_tuple	color;
}			t_Ambient_light;


typedef struct s_camera
{
	double		pixel_size;
	double 		h_view;
	double 		v_view;
	double		fov;
	t_matrix	transform;

	double		half_width;
	double		half_height;

	t_tuple		from;
	t_tuple		to;
	t_tuple		up;
}			t_camera;


typedef struct s_data
{
	t_Ambient_light	ambl;
	t_camera		cam;
	t_light			*light;
	t_object		*object;


	mlx_t			*ptr;
	mlx_image_t		*img;
}   				t_data;

bool	extract_data(char *file, t_data *data);
void	check_parsed_data(t_data *data);
bool	complete_parsing(char *file, t_data *data);
void	apply_ambient_to_objects(t_data *data);

#endif




// <R,G,B>


//objects sphere/plane/cylinder
//sp <x,y,z> <diameter> <R,G,B> 

// <coordinates (x,y,z)>

//  <diameter>  must be positive
// ratio float (0.0 <=> 1.0)
// float

//pl <x,y,z> <orientation x,y,z> <R,G,B>
//Orientation vector (x,y,z) → normalized direction vector (must be in [-1,1] and not zero).
// <FOV [0, 180]>
// unsigned int
// A <lighting ratio float (0.0 <=> 1.0)>		<R,G,B>
// C <coordinates (x,y,z)>						<orientation vector (x,y,z)> 				<FOV>

// L <coordinates (x,y,z)>						<brightness ratio float (0.0 <=> 1.0)>		<R,G,B>

//cy <x,y,z> <orientation x,y,z> <diameter> <height> <R,G,B>
// A union of t_sphere, t_plane, t_cylinder inside a generic t_object, plus an enum telling which type it is.