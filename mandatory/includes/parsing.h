#ifndef PARSING_H
#define PARSING_H

#include <stdint.h>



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
typedef struct
{
    float   mtrx[4][4];
    int     size;
}           t_matrix;

typedef struct s_rgb
{
	uint8_t	red;
	uint8_t	green;
	uint8_t	blue;
	uint8_t	alpha;
}			t_rgba;

typedef struct s_Color_duo
{
	uint32_t		color1;
	uint32_t		color2;
}					t_Color_duo;

typedef struct s_tuple
{
	float	x;
	float	y;
	float	z;
	float	w;
}			t_tuple;

typedef struct s_Ambient_light
{
	float	l_ratio;
	t_tuple	color;
}			t_Ambient_light;

typedef struct s_Camera
{
	t_tuple	coord;
	t_tuple	orient_v;
	int		fov;
}			t_Camera;

typedef struct s_light
{
	t_tuple			coord;
	float			b_ratio;
	t_tuple			color; // bonus only
	struct s_light	*next;
}			t_light;

typedef struct s_sphere
{
	t_tuple	center;
	float	diam;
	t_rgba	color;
}			t_sphere;

typedef struct s_plane
{
	t_tuple	point;
	t_tuple	normal;
	t_rgba	color;
}			t_plane;

typedef struct s_cylinder
{
	t_tuple	center;
	t_tuple	axis;
	float	diameter;
	float	height;
	t_rgba	color;
}			t_cylinder;

typedef enum e_obj_type
{
    OBJ_SPHERE,
    OBJ_PLANE,
    OBJ_CYLINDER
}		t_obj_type;

typedef struct s_object
{
    t_obj_type		type;
    union
    {
        t_sphere    sp;
        t_plane     pl;
        t_cylinder  cy;
    } shape;
    struct s_object	*next;
}   				t_object;

// typedef struct s_data
// {
// 	t_Ambient_light	ambl;
// 	t_Camera		cam;
// 	t_light			*light;
// 	t_object		*object;


// 	mlx_t			*ptr;
// 	mlx_image_t		*img;
// }   				t_data;

// Function declarations
// bool	complete_parsing(char *file, t_data *data);
// bool	extract_data(char *file, t_data *data);
bool	check_extension(char *file);
void	errors_map(int code);

#endif