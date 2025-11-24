#include "../../includes/miniRT.h"

// typedef struct s_cylinder
// {
// 	t_tuple	center;
// 	t_tuple	axis;
// 	float	diameter;
// 	float	height;
// 	t_matrix trans;
// 	t_material material;
// }			t_cylinder;

t_cylinder cylinder(void)
{
    return (t_cylinder){
        .center = (t_tuple){0,0,0,1},
        .axis = (t_tuple){0,0,0,1},
        .diameter = 2,
        .height = 0,
        .trans = identity(),
        .material = material(),
    };
}

