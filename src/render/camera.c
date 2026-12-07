#include "minirt.h"

/*
** The camera looks along cam->dir. "right" and "up" complete the three
** axes of the camera. If it looks straight up or down, the usual
** world-up (0, 1, 0) is parallel to dir, so we take another one.
*/
static void	camera_axes(t_camera *cam, t_vec3 *right, t_vec3 *up)
{
	t_vec3	world_up;

	world_up = vec_new(0, 1, 0);
	if (fabs(cam->dir.y) > 0.9999)
		world_up = vec_new(0, 0, 1);
	*right = vec_norm(vec_cross(cam->dir, world_up));
	*up = vec_cross(*right, cam->dir);
}

/*
** Ray through the middle of pixel (x, y). The image is a rectangle at
** distance 1 in front of the camera: its half-width is tan(fov / 2).
** u and v go from -1 to 1 across the window (v is flipped: y grows down).
*/
t_ray	build_ray(t_camera *cam, int x, int y)
{
	t_ray	ray;
	t_vec3	right;
	t_vec3	up;
	double	half_w;

	camera_axes(cam, &right, &up);
	half_w = tan(fmin(fmax(cam->fov, 1.0), 179.0) * M_PI / 360.0);
	ray.origin = cam->pos;
	ray.dir = vec_add(cam->dir, vec_scale(right,
				(2.0 * (x + 0.5) / WIN_W - 1.0) * half_w));
	ray.dir = vec_add(ray.dir, vec_scale(up,
				(1.0 - 2.0 * (y + 0.5) / WIN_H) * half_w * WIN_H / WIN_W));
	ray.dir = vec_norm(ray.dir);
	return (ray);
}
