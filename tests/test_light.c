#include <stdio.h>
#include "minirt.h"

/*
** Not part of the project: checks shade() with the numbers of the Digital
** Brain page "Luce diffusa e ombra": ambient 0.2 (white), light 0.7,
** white object, so the color is the factor k on every channel.
** A faces the light (k 0.9), B at 60 degrees (0.55), C faces away (0.2),
** D faces the light but a sphere is in between (0.2).
*/

static t_object	g_blocker = {OBJ_SPHERE, {0, 5, 0}, {0, 0, 0}, 2, 0,
	{1, 1, 1}, NULL};

static t_scene	scene(t_object *objects)
{
	t_scene	s;

	s.ambient.ratio = 0.2;
	s.ambient.color = vec_new(1, 1, 1);
	s.camera.pos = vec_new(0, 0, -10);
	s.camera.dir = vec_new(0, 0, 1);
	s.camera.fov = 70;
	s.light.pos = vec_new(0, 10, 0);
	s.light.ratio = 0.7;
	s.light.color = vec_new(1, 1, 1);
	s.objects = objects;
	return (s);
}

static int	check(const char *name, t_object *objects, t_vec3 normal,
		double want)
{
	t_scene	s;
	t_hit	h;
	t_vec3	c;
	int		ok;

	s = scene(objects);
	h.t = 0;
	h.point = vec_new(0, 0, 0);
	h.normal = vec_norm(normal);
	h.color = vec_new(1, 1, 1);
	c = shade(&s, &h);
	ok = fabs(c.x - want) < 1e-6 && fabs(c.y - want) < 1e-6
		&& fabs(c.z - want) < 1e-6;
	printf("%-5s %-44s k=%g (want %g)\n", ok ? "OK" : "FAIL", name, c.x,
		want);
	return (!ok);
}

int	main(void)
{
	int	err;

	err = check("A: faces the light", NULL, vec_new(0, 1, 0), 0.9);
	err += check("B: light at 60 degrees", NULL,
			vec_new(sqrt(3) / 2, 0.5, 0), 0.55);
	err += check("C: faces away from the light", NULL,
			vec_new(0, -1, 0), 0.2);
	err += check("D: faces the light, sphere in between", &g_blocker,
			vec_new(0, 1, 0), 0.2);
	printf("%d test falliti\n", err);
	return (err != 0);
}
