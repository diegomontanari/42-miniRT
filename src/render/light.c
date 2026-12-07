#include "minirt.h"

/*
** Diffuse light reaching the hit point (Digital Brain: "Luce diffusa e
** ombra: il colore di un punto").
** d = N . L, with N the surface normal and L the unit direction from the
** point to the light: 1 when the surface faces the light, 0 or less
** when it turns its back to it. Only if d > 0 we shoot the shadow ray:
** a point facing away gets no diffuse light anyway.
** Result: light ratio * d, or 0 if something blocks the light.
*/
double	diffuse_light(t_scene *scene, t_hit *hit)
{
	t_vec3	to_light;
	double	d;

	to_light = vec_norm(vec_sub(scene->light.pos, hit->point));
	d = vec_dot(hit->normal, to_light);
	if (d <= 0 || in_shadow(scene, hit))
		return (0);
	return (scene->light.ratio * d);
}

/* Multiply two colors channel by channel, like a colored filter */
static t_vec3	color_mul(t_vec3 a, t_vec3 b)
{
	return (vec_new(a.x * b.x, a.y * b.y, a.z * b.z));
}

/*
** Final color of a hit point:
**   object color * (ambient color * ambient ratio + diffuse light)
** The ambient light is always there, so a shadow is dark but not black.
** The subject says the light's color is unused in the mandatory part:
** the diffuse light is white, the same on the three channels.
** Channels can go over 1: color_to_int clamps them.
*/
t_vec3	shade(t_scene *scene, t_hit *hit)
{
	t_vec3	light;
	double	diffuse;

	diffuse = diffuse_light(scene, hit);
	light = vec_scale(scene->ambient.color, scene->ambient.ratio);
	light = vec_add(light, vec_new(diffuse, diffuse, diffuse));
	return (color_mul(hit->color, light));
}
