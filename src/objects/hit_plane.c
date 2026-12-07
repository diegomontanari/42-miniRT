#include "minirt.h"

/*
** Infinite plane through point Q (obj->pos) with normal N (obj->dir,
** normalized by the parser). A point P is on the plane when
** (P - Q) . N = 0. With P = O + t * D:
**   t = ((Q - O) . N) / (D . N)
** D . N = 0: the ray is parallel to the plane, no hit.
** The normal is turned toward the ray, so a plane is lit and shadowed
** the same way from both sides (camera above or below it).
*/
bool	hit_plane(t_ray ray, t_object *obj, t_hit *hit)
{
	double	denom;
	double	t;

	denom = vec_dot(ray.dir, obj->dir);
	if (denom == 0.0)
		return (false);
	t = vec_dot(vec_sub(obj->pos, ray.origin), obj->dir) / denom;
	if (t <= EPSILON || t >= hit->t)
		return (false);
	hit->t = t;
	hit->point = vec_add(ray.origin, vec_scale(ray.dir, t));
	hit->normal = obj->dir;
	if (denom > 0)
		hit->normal = vec_scale(obj->dir, -1);
	hit->color = obj->color;
	return (true);
}
