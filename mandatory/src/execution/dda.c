/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohchaib <mohchaib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 20:25:06 by mohchaib          #+#    #+#             */
/*   Updated: 2025/09/17 03:43:37 by mohchaib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int convert_color(t_tuple c)
{
    uint8_t r = (uint8_t)(c.x * 255);
    uint8_t g = (uint8_t)(c.y * 255);
    uint8_t b = (uint8_t)(c.z * 255);
    uint8_t a = (uint8_t)(c.w * 255);

    return ((uint32_t)r << 24) | ((uint32_t)g << 16) | ((uint32_t)b << 8) | a;
}

float	ft_step(t_screen *d)
{
	if (fabs(d->x) > fabs(d->y))
		return (fabs(d->x));
	return (fabs(d->y));
}

void	draw_line(t_screen one, t_screen two, mlx_image_t *img, int color)
{
	t_screen	screen;
	t_screen	d;
	float		step;
	float		i;

	screen.x = one.x;
	screen.y = one.y;
	d.x = two.x - one.x;
	d.y = two.y - one.y;
	step = ft_step(&d);
	d.x /= step;
	d.y /= step;
	i = 0;
	while (i <= step)
	{
		if (screen.x >= 0 && screen.y >= 0 && screen.x < img->width
			&& screen.y < img->height)
			mlx_put_pixel(img, (int)screen.x, (int)screen.y, color);
		screen.x += d.x;
		screen.y += d.y;
		i++;
	}
}
