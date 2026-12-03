#include <stdio.h>
#include "minirt.h"

/*
** Not part of the project: checks hit_scene and in_shadow.
** Scene: one cylinder, center (0,0,0), axis y, diameter 2, height 4
** (side x^2 + z^2 = 1, caps at y = -2 and y = 2), and one light.
*/

static t_object	g_cy = {OBJ_CYLINDER, {0, 0, 0}, {0, 1, 0}, 2, 4,
	{1, 0, 0}, NULL};

static t_scene	scene_with_light(t_vec3 light)
{
	t_scene	s;

	s.ambient.ratio = 0.2;
	s.ambient.color = vec_new(1, 1, 1);
	s.camera.pos = vec_new(0, 0, -10);
	s.camera.dir = vec_new(0, 0, 1);
	s.camera.fov = 70;
	s.light.pos = light;
	s.light.ratio = 0.7;
	s.light.color = vec_new(1, 1, 1);
	s.objects = &g_cy;
	return (s);
}

/* A point on some surface, with its normal */
static t_hit	at(t_vec3 point, t_vec3 normal)
{
	t_hit	h;

	h.t = 0;
	h.point = point;
	h.normal = normal;
	h.color = vec_new(1, 1, 1);
	return (h);
}

static int	check(const char *name, t_vec3 light, t_hit h, bool want)
{
	t_scene	s;
	bool	got;

	s = scene_with_light(light);
	got = in_shadow(&s, &h);
	printf("%-5s %-44s shadow=%d\n", got == want ? "OK" : "FAIL", name, got);
	return (got != want);
}

static int	scene_tests(void)
{
	t_scene	s;
	t_ray	r;
	t_hit	h;
	int		err;

	err = 0;
	s = scene_with_light(vec_new(0, 10, 0));
	r.origin = vec_new(0, 0, -5);
	r.dir = vec_new(0, 0, 1);
	h.t = INFINITY;
	err += !(hit_scene(&s, r, &h) && fabs(h.t - 4) < 1e-9);
	printf("%-5s %-44s t=%g\n", err ? "FAIL" : "OK",
		"hit_scene: closest hit on the cylinder", h.t);
	r.origin = vec_new(5, 0, -5);
	h.t = INFINITY;
	err += hit_scene(&s, r, &h);
	printf("%-5s %-44s\n", h.t == INFINITY ? "OK" : "FAIL",
		"hit_scene: ray that misses everything");
	return (err);
}

int	main(void)
{
	int	err;

	err = scene_tests();
	err += check("floor under the cylinder, light above",
			vec_new(0, 10, 0), at(vec_new(0, -5, 0), vec_new(0, 1, 0)), true);
	err += check("floor far from the cylinder",
			vec_new(0, 10, 0), at(vec_new(5, -5, 0), vec_new(0, 1, 0)), false);
	err += check("top cap facing the light (no self-shadow)",
			vec_new(0, 10, 0), at(vec_new(0, 2, 0), vec_new(0, 1, 0)), false);
	err += check("side facing away from the light",
			vec_new(-10, 0, 0), at(vec_new(1, 0, 0), vec_new(1, 0, 0)), true);
	err += check("side facing the light",
			vec_new(10, 0, 0), at(vec_new(1, 0, 0), vec_new(1, 0, 0)), false);
	err += check("cylinder behind the light: no shadow",
			vec_new(0, -10, 0), at(vec_new(0, -20, 0), vec_new(0, 1, 0)),
			false);
	err += check("light between point and cylinder",
			vec_new(0, 5, 0), at(vec_new(0, 8, 0), vec_new(0, -1, 0)), false);
	printf("%d test falliti\n", err);
	return (err != 0);
}
