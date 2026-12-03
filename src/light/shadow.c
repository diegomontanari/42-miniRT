#include "minirt.h"

/*
** Hard shadow: is there any object between the hit point and the light?
** 1. Start the shadow ray a tiny bit above the surface (along the
**    normal), otherwise it can hit the same surface at t ~ 0 because of
**    rounding errors ("shadow acne": black dots everywhere).
** 2. Aim it at the light, normalized.
** 3. Only objects closer than the light count: an object behind the
**    light does not cast a shadow. So hit.t starts at that distance
**    instead of INFINITY, and the contract does the rest.
*/
bool	in_shadow(t_scene *scene, t_hit *hit)
{
	t_ray	shadow;
	t_vec3	to_light;
	t_hit	blocker;

	shadow.origin = vec_add(hit->point, vec_scale(hit->normal, EPSILON));
	to_light = vec_sub(scene->light.pos, shadow.origin);
	blocker.t = vec_len(to_light);
	if (blocker.t <= EPSILON)
		return (false);
	shadow.dir = vec_scale(to_light, 1.0 / blocker.t);
	return (hit_scene(scene, shadow, &blocker));
}
