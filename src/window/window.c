#include "minirt.h"
#include "mlx.h"

/*
** Free everything MiniLibX created, in reverse order of creation.
** Safe to call after a partial window_open: NULL pointers are skipped.
*/
void	window_close(t_app *app)
{
	if (app->img)
		mlx_destroy_image(app->mlx, app->img);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	app->img = NULL;
	app->win = NULL;
	app->mlx = NULL;
}

/*
** Connect to the display, open a WIDTH x HEIGHT window and create an
** image of the same size. We draw in the image (fast, in memory) and
** then show it all at once, instead of one mlx_pixel_put per pixel.
*/
bool	window_open(t_app *app, t_scene *scene)
{
	app->scene = scene;
	app->win = NULL;
	app->img = NULL;
	app->mlx = mlx_init();
	if (!app->mlx)
		return (parse_error("cannot connect to the display"));
	app->win = mlx_new_window(app->mlx, WIDTH, HEIGHT, "miniRT");
	app->img = mlx_new_image(app->mlx, WIDTH, HEIGHT);
	if (!app->win || !app->img)
	{
		window_close(app);
		return (parse_error("cannot create the window"));
	}
	app->addr = mlx_get_data_addr(app->img, &app->bpp, &app->line_len,
			&app->endian);
	return (true);
}

/* Show the image in the window: called after drawing and on expose */
int	window_show(void *param)
{
	t_app	*app;

	app = param;
	mlx_put_image_to_window(app->mlx, app->win, app->img, 0, 0);
	return (0);
}
