*This project has been created as part of the 42 curriculum by dmontana, ligharbi.*

# miniRT

## Description

miniRT is a small ray tracer written in C with the MiniLibX graphics library.
It reads a scene description file (`.rt`) and draws the scene, as seen from
a camera, in a window.

For every pixel of the window the program shoots a ray from the camera,
finds the closest object the ray hits, and computes its color:

- **Objects:** spheres, planes and cylinders (with their two caps). Each
  object has a position, a color and its own sizes (diameter, height) and
  orientation (normal of a plane, axis of a cylinder), read from the file.
- **Ambient light:** every point gets a minimum amount of light, so objects
  are never completely black.
- **Diffuse light:** a point is brighter when its surface faces the light
  (dot product between the surface normal and the direction to the light).
- **Hard shadows:** before adding the diffuse light, a second ray is shot
  from the point toward the light; if any object is in between, the point
  only gets the ambient light.
- **Inside the objects:** if the camera is inside a sphere or a cylinder,
  the normal is turned toward the camera, so the inside is lit correctly.

The window can be covered, minimized and restored (the image is redrawn),
and it closes cleanly with **ESC** or with the **red cross**. Any error in
the scene file prints `Error` followed by an explicit message, and the
program exits without leaks.

## Instructions

Requirements: Linux with the X11 development files (`libx11-dev`,
`libxext-dev`), `cc` and `make`. The MiniLibX sources are in
`minilibx-linux/` and are built by the Makefile, like the `libft/`.

```sh
make            # builds libft, MiniLibX and ./miniRT
./miniRT scenes/demo.rt
make clean      # removes the object files
make fclean     # also removes ./miniRT and libft.a
make re         # fclean + all
```

Useful scenes in `scenes/`:

| Scene | What it shows |
| --- | --- |
| `demo.rt` | two spheres and a cylinder, ambient and diffuse light |
| `piano.rt` | a plane with the shadow of a sphere |
| `ombre.rt` | sphere, cylinder and floor: hard shadow on the floor |
| `subject.rt` | the example of the subject (the camera looks along z) |
| `errors/*.rt` | broken files: each one must print `Error` |

Scene file format (one element per line, any order, `A`, `C` and `L` only
once):

```
A  0.2                 255,255,255             ambient: ratio, color
C  -50,0,20  1,0,0  70                         camera: position, direction, FOV
L  -40,50,0  0.6       255,255,255             light: position, brightness
sp 0,0,20    20        255,0,0                 sphere: center, diameter, color
pl 0,-10,0   0,1,0     255,0,225               plane: point, normal, color
cy 50,0,20.6 0,0,1  14.2  21.42  10,0,255      cylinder: center, axis, diameter, height, color
```

Tests: `./tests/run_tests.sh` builds the project, runs the unit tests in
`tests/` (vectors, sphere, plane, cylinder, closest hit, shadows, light),
checks that every file in `scenes/errors/` is rejected with `Error`, opens
the valid scenes (when a display is available) and runs valgrind on the
error paths.

## Resources

- *Ray Tracing in One Weekend*, Peter Shirley:
  https://raytracing.github.io/books/RayTracingInOneWeekend.html
- Scratchapixel, ray-sphere, ray-plane and ray-cylinder intersections:
  https://www.scratchapixel.com/
- Lambert's cosine law (diffuse light):
  https://en.wikipedia.org/wiki/Lambert%27s_cosine_law
- Turner Whitted, *An Improved Illumination Model for Shaded Display*
  (1980), the paper that introduced recursive ray tracing.
- MiniLibX documentation: the man pages in `minilibx-linux/man/`.

### How AI was used

We used Claude (Anthropic) as a tutor and pair programmer:

- **Explanations:** the vector math (dot and cross product, normalization,
  orthogonal projection), the ray-sphere, ray-plane and ray-cylinder
  equations, diffuse light and shadow rays were explained step by step
  with worked numeric examples, which we wrote down in our study notes.
- **Code:** Claude wrote first versions of parts of the code (the `.rt`
  parser, the cylinder intersection with caps, `hit_scene`, `in_shadow`,
  the lighting in `render/light.c`, `hit_plane`) and of the unit tests in
  `tests/`. Every function was then read, tested and explained by us, and
  we can explain each line during the evaluation.
- **Review:** checking the Norm, finding leaks with valgrind and merging
  our two branches.

The design of the project (structures, the intersection contract, the
split of the work between the two of us) was decided by us.
