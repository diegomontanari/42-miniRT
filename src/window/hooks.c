#include <mlx.h>
#include "minirt.h"

/* ESC: ask mlx_loop to return; main then frees everything */
static int	on_key(int key, t_app *app)
{
	if (key == KEY_ESC)
		mlx_loop_end(app->mlx);
	return (0);
}

/* Red cross of the window frame */
static int	on_close(t_app *app)
{
	mlx_loop_end(app->mlx);
	return (0);
}

/*
** The window must be redrawn when it is uncovered or restored after a
** minimize: the image is still in memory, we only show it again.
*/
static int	on_expose(t_app *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
	return (0);
}

/* Link each X event to its function; app is passed to all of them */
void	set_hooks(t_app *app)
{
	mlx_hook(app->win, EV_KEYPRESS, MASK_KEYPRESS, on_key, app);
	mlx_hook(app->win, EV_DESTROY, 0, on_close, app);
	mlx_hook(app->win, EV_EXPOSE, MASK_EXPOSE, on_expose, app);
}
