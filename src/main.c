

/* For now: read the .rt file, print what was understood, free it
int	main(int argc, char **argv)
{
	t_scene	scene;

	if (argc != 2)
	{
		parse_error("usage: ./miniRT scene.rt");
		return (1);
	}
	if (!parse_file(argv[1], &scene))
		return (1);
	print_scene(&scene);
	scene_free(&scene);
	return (0);
}

*/
#include <mlx.h>
#include "minirt.h"

/* Read the scene, open the window, draw, wait for ESC / red cross, free */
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
	if (!app_init(&app, &scene))
	{
		scene_free(&scene);
		return (1);
	}
	render(&app);
	set_hooks(&app);
	mlx_loop(app.mlx);
	app_free(&app);
	scene_free(&scene);
	return (0);
}