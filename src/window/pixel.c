#include "minirt.h"

/* Color channel 0.0 - 1.0 -> 0 - 255, clamped (light can go over 1) */
static int	to_byte(double c)
{
	if (c <= 0.0)
		return (0);
	if (c >= 1.0)
		return (255);
	return ((int)(c * 255.0 + 0.5));
}

/*
** Write one pixel in the image. A row is line_len bytes (can be more
** than WIDTH * 4), a pixel is bpp / 8 bytes, colors packed as 0xRRGGBB.
*/
void	put_pixel(t_app *app, int x, int y, t_vec3 color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = app->addr + y * app->line_len + x * (app->bpp / 8);
	*(unsigned int *)dst = (to_byte(color.x) << 16)
		| (to_byte(color.y) << 8) | to_byte(color.z);
}

/*
** Placeholder until rays exist: a sky-like vertical gradient, white at
** the bottom and light blue at the top. Replace it with the real render:
** one ray per pixel from the camera, color = closest hit.
*/
void	draw_placeholder(t_app *app)
{
	int		x;
	int		y;
	double	k;

	y = 0;
	while (y < HEIGHT)
	{
		k = (double)y / (HEIGHT - 1);
		x = 0;
		while (x < WIDTH)
		{
			put_pixel(app, x, y, vec_add(vec_scale(rgb(128, 178, 255), 1 - k),
					vec_scale(rgb(255, 255, 255), k)));
			x++;
		}
		y++;
	}
}
