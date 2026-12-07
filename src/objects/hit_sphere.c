#include "minirt.h"

/*
** Keep t only if it is a closer hit (contract). The normal goes from the
** center to the point; if the ray started inside the sphere it points
** the same way as the ray (D . N > 0) and we flip it, like the cylinder.
*/
static bool	try_hit(t_ray ray, t_object *obj, double t, t_hit *hit)
{
	if (t <= EPSILON || t >= hit->t)
		return (false);
	hit->t = t;
	hit->point = vec_add(ray.origin, vec_scale(ray.dir, t));
	hit->normal = vec_norm(vec_sub(hit->point, obj->pos));
	if (vec_dot(ray.dir, hit->normal) > 0)
		hit->normal = vec_scale(hit->normal, -1);
	hit->color = obj->color;
	return (true);
}

bool	hit_sphere(t_ray ray, t_object *obj, t_hit *hit)
{
	t_vec3	oc;
	double	r;
	double	b;
	double	disc;

	r = obj->diameter / 2.0;
	oc = vec_sub(ray.origin, obj->pos);
	b = vec_dot(oc, ray.dir);
	disc = b * b - (vec_dot(oc, oc) - r * r);
	if (disc < 0)
		return (false);
	if (try_hit(ray, obj, -b - sqrt(disc), hit))
		return (true);
	return (try_hit(ray, obj, -b + sqrt(disc), hit));
}
