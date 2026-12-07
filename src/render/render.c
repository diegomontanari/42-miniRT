#include <mlx.h>
#include "minirt.h"

/* Color vector (0.0 - 1.0 per channel) to the 0xRRGGBB int of the image */
int	color_to_int(t_vec3 c)
{
	int	r;
	int	g;
	int	b;

	r = (int)(fmin(fmax(c.x, 0.0), 1.0) * 255.0);
	g = (int)(fmin(fmax(c.y, 0.0), 1.0) * 255.0);
	b = (int)(fmin(fmax(c.z, 0.0), 1.0) * 255.0);
	return ((r << 16) | (g << 8) | b);
}

/*
** Color of pixel (x, y): shoot a ray from the camera, black if it hits
** nothing. hit.t starts at INFINITY: any hit is closer than nothing.
** Then shade() adds ambient, diffuse light and shadows.
*/
static int	pixel_color(t_app *app, int x, int y)
{
	t_ray	ray;
	t_hit	hit;

	ray = build_ray(&app->scene->camera, x, y);
	hit.t = INFINITY;
	if (!hit_scene(app->scene, ray, &hit))
		return (0);
	return (color_to_int(shade(app->scene, &hit)));
}

/* Compute every pixel into the image, then show the image */
void	render(t_app *app)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_H)
	{
		x = 0;
		while (x < WIN_W)
		{
			put_pixel(&app->img, x, y, pixel_color(app, x, y));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
}
