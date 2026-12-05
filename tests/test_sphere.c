#include <stdio.h>
#include "minirt.h"

/*
** Not part of the project: checks hit_sphere on simple cases.
** Sphere of the tests: center (0,0,5), diameter 2 (radius 1), red.
** Rays start from the origin unless said otherwise.
*/

static t_object	g_sp = {OBJ_SPHERE, {0, 0, 5}, {0, 0, 0}, 2, 0,
	{1, 0, 0}, NULL};

static t_ray	ray(t_vec3 origin, t_vec3 dir)
{
	t_ray	r;

	r.origin = origin;
	r.dir = vec_norm(dir);
	return (r);
}

/* want_t < 0: no hit expected. want_n: expected normal (if a hit) */
static int	check(const char *name, t_ray r, double start_t, double want_t)
{
	t_hit	hit;
	bool	got;
	int		ok;

	hit.t = start_t;
	hit.color = vec_new(0, 0, 0);
	got = hit_sphere(r, &g_sp, &hit);
	if (want_t < 0)
		ok = !got && hit.t == start_t;
	else
		ok = got && fabs(hit.t - want_t) < 1e-6 && hit.color.x == 1;
	printf("%-5s %-34s hit=%d t=%g", ok ? "OK" : "FAIL", name, got, hit.t);
	if (got)
		printf(" normal (%g, %g, %g)", hit.normal.x, hit.normal.y,
			hit.normal.z);
	printf("\n");
	return (!ok);
}

static int	normal_test(void)
{
	t_hit	hit;
	int		ok;

	hit.t = INFINITY;
	hit_sphere(ray(vec_new(0, 0, 0), vec_new(0.6, 0, 4.2)), &g_sp, &hit);
	ok = fabs(hit.normal.x - 0.6) < 1e-6 && fabs(hit.normal.z + 0.8) < 1e-6
		&& fabs(vec_len(hit.normal) - 1) < 1e-6
		&& fabs(hit.point.x - 0.6) < 1e-6 && fabs(hit.point.z - 4.2) < 1e-6;
	printf("%-5s normal and point on a side hit: want n=(0.6,0,-0.8) "
		"p=(0.6,0,4.2)\n", ok ? "OK" : "FAIL");
	return (!ok);
}

int	main(void)
{
	int	err;

	err = 0;
	err += check("straight at the sphere (t=4)", ray(vec_new(0, 0, 0),
				vec_new(0, 0, 1)), INFINITY, 4);
	err += check("sphere behind the camera", ray(vec_new(0, 0, 0),
				vec_new(0, 0, -1)), INFINITY, -1);
	err += check("miss, passes beside it", ray(vec_new(2, 0, 0),
				vec_new(0, 0, 1)), INFINITY, -1);
	err += check("tangent, touches the side (t=5)", ray(vec_new(1, 0, 0),
				vec_new(0, 0, 1)), INFINITY, 5);
	err += check("off-axis ray (t=sqrt(18))", ray(vec_new(0, 0, 0),
				vec_new(0.6, 0, 4.2)), INFINITY, sqrt(18));
	err += check("camera inside: far wall (t=1)", ray(vec_new(0, 0, 5),
				vec_new(0, 0, 1)), INFINITY, 1);
	err += check("closer hit already stored (3)", ray(vec_new(0, 0, 0),
				vec_new(0, 0, 1)), 3, -1);
	err += normal_test();
	printf("%d test falliti\n", err);
	return (err != 0);
}