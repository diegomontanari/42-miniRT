#include "minirt.h"

/*
** Call the intersection function that matches the object's type.
** Sphere and plane are not written yet (Person A): when they exist, add
**   if (obj->type == OBJ_SPHERE) return (hit_sphere(ray, obj, hit));
**   if (obj->type == OBJ_PLANE) return (hit_plane(ray, obj, hit));
** Until then they are skipped (never hit).
*/
static bool	hit_object(t_ray ray, t_object *obj, t_hit *hit)
{
	if (obj->type == OBJ_CYLINDER)
		return (hit_cylinder(ray, obj, hit));
	return (false);
}

/*
** Closest hit over all the objects of the scene.
** Thanks to the contract every hit_xxx only accepts t < hit->t, so we
** just call all of them: at the end hit holds the closest one.
** The caller sets hit->t first: INFINITY for a camera ray, or the
** distance to the light for a shadow ray (hits behind it don't count).
*/
bool	hit_scene(t_scene *scene, t_ray ray, t_hit *hit)
{
	t_object	*obj;
	bool		found;

	found = false;
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(ray, obj, hit))
			found = true;
		obj = obj->next;
	}
	return (found);
}
