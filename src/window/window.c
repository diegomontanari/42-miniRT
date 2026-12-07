#include <mlx.h>
#include "minirt.h"

/* Ask MiniLibX for an image and for the address of its pixels */
static bool	init_image(t_app *app)
{
	app->img.ptr = mlx_new_image(app->mlx, WIN_W, WIN_H);
	if (!app->img.ptr)
		return (false);
	app->img.addr = mlx_get_data_addr(app->img.ptr, &app->img.bpp,
			&app->img.line_len, &app->img.endian);
	return (app->img.addr != NULL);
}

/* Connection to the X server, the window, and the image we draw on */
bool	app_init(t_app *app, t_scene *scene)
{
	app->scene = scene;
	app->win = NULL;
	app->img.ptr = NULL;
	app->mlx = mlx_init();
	if (!app->mlx)
		return (parse_error("mlx_init failed (is there a display?)"));
	app->win = mlx_new_window(app->mlx, WIN_W, WIN_H, "miniRT");
	if (!app->win || !init_image(app))
	{
		app_free(app);
		return (parse_error("cannot create the window or the image"));
	}
	return (true);
}

/* Destroy in reverse order of creation; safe on a half-built app */
void	app_free(t_app *app)
{
	if (app->img.ptr)
		mlx_destroy_image(app->mlx, app->img.ptr);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
}

/*
** Write one pixel in the image (much faster than mlx_pixel_put).
** Pixel (x, y) is at y * line_len + x * bytes_per_pixel; the color
** is 0xRRGGBB. Out of the window: nothing happens.
*/
void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIN_W || y < 0 || y >= WIN_H)
		return ;
	dst = img->addr + y * img->line_len + x * (img->bpp / 8);
	*(unsigned int *)dst = color;
}
