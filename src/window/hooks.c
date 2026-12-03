#include "minirt.h"
#include "mlx.h"

/* ESC on Linux (XK_Escape): stop the loop, main frees everything */
static int	on_key(int keycode, void *param)
{
	t_app	*app;

	app = param;
	if (keycode == KEY_ESC)
		mlx_loop_end(app->mlx);
	return (0);
}

/* Red cross of the window (DestroyNotify event): same as ESC */
static int	on_close(void *param)
{
	t_app	*app;

	app = param;
	mlx_loop_end(app->mlx);
	return (0);
}

/*
** 2 = KeyPress (mask 1L << 0), 17 = DestroyNotify (mask 1L << 17),
** MiniLibX passes our pointer back as void *, so we cast it to t_app.
** expose = the window was covered or minimized: show the image again.
*/
void	window_hooks(t_app *app)
{
	mlx_hook(app->win, 2, 1L << 0, on_key, app);
	mlx_hook(app->win, 17, 1L << 17, on_close, app);
	mlx_expose_hook(app->win, window_show, app);
}
