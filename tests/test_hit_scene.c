#include <stdio.h>
#include "minirt.h"

/*
** Not part of the project: checks hit_scene with a sphere and a cylinder
** in the same scene, the sphere's inside normal and shadows between them.
** Sphere: center (0,0,10), diameter 4 (from z = 8 to z = 12).
** Cylinder: center (0,0,20), axis y, diameter 2, height 4 (z 19 to 21).
*/

static t_object	g_cy = {OBJ_CYLINDER, {0, 0, 20}, {0, 1, 0}, 2, 4,
	{0, 0, 1}, NULL};
static t_object	g_sp = {OBJ_SPHERE, {0, 0, 10}, {0, 0, 0}, 4, 0,
	{1, 0, 0}, &g_cy};

static t_ray	ray(t_vec3 origin, t_vec3 dir)
{
	t_ray	r;

	r.origin = origin;
	r.dir = vec_norm(dir);
	return (r);
}

/* want_t < 0: no hit expected. want_red: the sphere (red) must win */
static int	check(const char *name, t_scene *s, t_ray r, double want_t)
{
	t_hit	h;
	bool	got;
	int		ok;

	h.t = INFINITY;
	got = hit_scene(s, r, &h);
	if (want_t < 0)
		ok = !got;
	else
		ok = got && fabs(h.t - want_t) < 1e-6;
	printf("%-5s %-44s hit=%d t=%g color=(%g,%g,%g)\n", ok ? "OK" : "FAIL",
		name, got, h.t, h.color.x, h.color.y, h.color.z);
	return (!ok);
}

static int	shadow_check(const char *name, t_scene *s, t_vec3 light,
		bool want)
{
	t_hit	h;
	bool	got;

	h.t = 0;
	h.point = vec_new(0, 0, 19);
	h.normal = vec_new(0, 0, -1);
	h.color = vec_new(0, 0, 1);
	s->light.pos = light;
	got = in_shadow(s, &h);
	printf("%-5s %-44s shadow=%d\n", got == want ? "OK" : "FAIL", name, got);
	return (got != want);
}

static int	inside_check(t_scene *s)
{
	t_hit	h;
	bool	ok;

	h.t = INFINITY;
	ok = hit_scene(s, ray(vec_new(0, 0, 10), vec_new(0, 0, 1)), &h)
		&& fabs(h.t - 2) < 1e-6 && fabs(h.normal.z + 1) < 1e-6;
	printf("%-5s %-44s t=%g normal=(%g,%g,%g)\n", ok ? "OK" : "FAIL",
		"inside the sphere: normal flipped", h.t, h.normal.x, h.normal.y,
		h.normal.z);
	return (!ok);
}

int	main(void)
{
	t_scene	s;
	int		err;

	s.objects = &g_sp;
	err = check("sphere in front of the cylinder: sphere", &s,
			ray(vec_new(0, 0, 0), vec_new(0, 0, 1)), 8);
	err += check("from the other side: cylinder first", &s,
			ray(vec_new(0, 0, 30), vec_new(0, 0, -1)), 9);
	err += check("above both: miss", &s,
			ray(vec_new(0, 5, 0), vec_new(0, 0, 1)), -1);
	g_sp.next = NULL;
	g_cy.next = &g_sp;
	s.objects = &g_cy;
	err += check("list in the other order: still the sphere", &s,
			ray(vec_new(0, 0, 0), vec_new(0, 0, 1)), 8);
	err += inside_check(&s);
	err += shadow_check("sphere between cylinder and light", &s,
			vec_new(0, 0, 0), true);
	err += shadow_check("light between sphere and cylinder", &s,
			vec_new(0, 0, 16), false);
	printf("%d test falliti\n", err);
	return (err != 0);
}
