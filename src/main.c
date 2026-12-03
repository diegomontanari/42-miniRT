#include "minirt.h"
#include "mlx.h"

/*
** Read the .rt file, print what was understood, then open the window.
** mlx_loop returns when ESC or the red cross calls mlx_loop_end.
*/
int	main(int argc, char **argv)
{
	t_scene	scene;
	t_app	app;

	if (argc != 2)
	{
		parse_error("usage: ./miniRT scene.rt");
		return (1);
	}
	if (!parse_file(argv[1], &scene))
		return (1);
	print_scene(&scene);
	if (!window_open(&app, &scene))
	{
		scene_free(&scene);
		return (1);
	}
	draw_placeholder(&app);
	window_show(&app);
	window_hooks(&app);
	mlx_loop(app.mlx);
	window_close(&app);
	scene_free(&scene);
	return (0);
}
