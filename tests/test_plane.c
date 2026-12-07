#include <stdio.h>
#include "minirt.h"

/*
** Not part of the project: checks hit_plane.
** Plane of the tests: through (0, -2, 0), normal (0, 1, 0), so y = -2.
*/

static t_object	g_pl = {OBJ_PLANE, {0, -2, 0}, {0, 1, 0}, 0, 0,
	{0, 1, 0}, NULL};

static t_ray	ray(t_vec3 origin, t_vec3 dir)
{
	t_ray	r;

	r.origin = origin;
	r.dir = vec_norm(dir);
	return (r);
}

/* want_t < 0: no hit expected. want_ny: y of the expected normal */
static int	check(const char *name, t_ray r, double start_t, double want_t,
		double want_ny)
{
	t_hit	h;
	bool	got;
	int		ok;

	h.t = start_t;
	got = hit_plane(r, &g_pl, &h);
	if (want_t < 0)
		ok = !got;
	else
		ok = got && fabs(h.t - want_t) < 1e-6
			&& fabs(h.normal.y - want_ny) < 1e-6;
	printf("%-5s %-40s hit=%d t=%g normal y=%g\n", ok ? "OK" : "FAIL",
		name, got, h.t, h.normal.y);
	return (!ok);
}

int	main(void)
{
	int	err;

	err = check("straight down from y = 3", ray(vec_new(0, 3, 0),
				vec_new(0, -1, 0)), INFINITY, 5, 1);
	err += check("tilted ray", ray(vec_new(0, 2, 0),
				vec_new(1, -1, 0)), INFINITY, 4 * sqrt(2), 1);
	err += check("parallel to the plane", ray(vec_new(0, 0, 0),
				vec_new(1, 0, 0)), INFINITY, -1, 0);
	err += check("going away from the plane", ray(vec_new(0, 0, 0),
				vec_new(0, 1, 0)), INFINITY, -1, 0);
	err += check("from below: normal flipped", ray(vec_new(0, -5, 0),
				vec_new(0, 1, 0)), INFINITY, 3, -1);
	err += check("closer hit already found", ray(vec_new(0, 3, 0),
				vec_new(0, -1, 0)), 2, -1, 0);
	printf("%d test falliti\n", err);
	return (err != 0);
}
