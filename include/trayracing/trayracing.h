#ifndef TRAYRACING_H
#define TRAYRACING_H

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#define _USE_MATH_DEFINES
#include <math.h>
#include <time.h>
#include <stdlib.h>

#ifndef TRAYRACING_DECL
#ifdef TRAYRACING_STATIC
#define TRAYRACING_DECL static
#else
#define TRAYRACING_DECL extern
#endif
#endif

#define BIT(n) (1ULL << (n))

#ifndef FRAME_WIDTH
#define FRAME_WIDTH 600
#endif

#ifndef FRAME_HEIGHT
#define FRAME_HEIGHT 600
#endif

typedef union Vec2 {
    float coords[2];

    struct { float x, y; };
    struct { float r, g; };
    struct { float s, t; };
    struct { float u, v; };
} Vec2;

typedef union Vec3 {
    float coords[3];

    struct { float x, y, z; };
    struct { float r, g, b; };
    struct { float s, t, u; };

    struct { Vec2 xy; };
    struct { Vec2 rg; };
    struct { Vec2 st; };
    struct { float _x; Vec2 yz; };
    struct { float _r; Vec2 gb; };
    struct { float _s; Vec2 tu; };
} Vec3;

typedef enum LightType {
    LT_DIRECTIONAL,
    LT_POINT
} LightType;

typedef struct Light {
    LightType type;
    Vec3 exitance;
    union {
        Vec3 position;
        Vec3 direction;
    };
} Light;

typedef struct Camera {
    Vec3 eye;
    Vec3 forward;
    Vec3 right;
    Vec3 up;
    float tanHalfFovY;
} Camera;

typedef enum MaterialType
{
    MT_ROUGH = BIT(0),
    MT_REFLECTIVE = BIT(1),
    MT_REFRACTIVE = BIT(2),
} MaterialType;

typedef struct Material
{
    Vec3 ambient;
    Vec3 diffuse;
    Vec3 specular;
    float shininess;

    Vec3 minReflectance;
    Vec3 refrIdx;
    Vec3 absorpCoeff;

    uint8_t flags;
} Material;

typedef struct Sphere {
    Vec3 center;
    float radius;
    Material const *material;
} Sphere;

typedef enum Values {
    MAX_MATERIAL_COUNT = 10,
    MAX_SPHERE_COUNT = 128,
    MAX_LIGHT_COUNT = 4,
    GLYPH_DATA_SIZE = 12,
    SAMPLES_PER_PIXEL = 4
} Values;

typedef struct ResourcePool {
    uint8_t currentMaterialCount;
    Material materials[MAX_MATERIAL_COUNT];
} ResourcePool;

typedef struct Scene {
    uint8_t currentSphereCount;
    uint8_t currentLightCount;
    Sphere spheres[MAX_SPHERE_COUNT];
    Light lights[MAX_LIGHT_COUNT];
    Camera camera;
    Vec3 ambientLight;
    uint8_t maxRayDepth;
} Scene;

typedef struct Frame {
    double frameTimeInSec;
    Vec3 data[FRAME_WIDTH * FRAME_HEIGHT];
} Frame;

static float font[][GLYPH_DATA_SIZE] =
{
    { 0.0f,0.0f, 0.5f,1.0f, 1.0f,0.0f, 0.75f,0.5f, 0.25f,0.5f, 0.25f,0.5f }, //A
    { 0.0f,0.0f, 0.0f,1.0f, 1.0f,0.75f, 0.0f,0.5f, 1.0f,0.25f, 0.0f,0.0f },
    { 1.0f,1.0f, 0.25f,1.0f, 0.0f,0.75f, 0.0f,0.25f, 0.25f,0.0f, 1.0f,0.0f },
    { 0.0f,1.0f, 1.0f,0.5f, 1.0f,0.25f, 0.75f,0.0f, 0.0f,0.0f, 0.0f,1.0f },
    { 1.0f,1.0f, 0.0f,0.5f, 1.0f,0.5f, 0.0f,0.5f, 0.0f,0.0f, 1.0f,0.0f },
    { 1.0f,1.0f, 0.0f,1.0f, 0.0f,0.5f, 1.0f,0.5f, 0.0f,0.5f, 0.0f,0.0f },
    { 1.0f,1.0f, 0.0f,1.0f, 0.0f,0.0f, 1.0f,0.0f, 1.0f,0.5f, 0.5f,0.5f },
    { 1.0f,1.0f, 1.0f,0.0f, 1.0f,0.5f, 0.0f,0.5f, 0.0f,1.0f, 0.0f,0.0f },
    { 0.4f,1.0f, 0.6f,1.0f, 0.5f,1.0f, 0.5f,0.0f, 0.4f,0.0f, 0.6f,0.0f },
    { 0.5f,1.0f, 1.0f,1.0f, 1.0f,0.25f, 0.75f,0.0f, 0.25f,0.0f, 0.0f,0.25f },
    { 1.0f,1.0f, 0.0f,0.5f, 0.0f,1.0f, 0.0f,0.0f, 0.0f,0.5f, 1.0f,0.0f },
    { 0.0f,1.0f, 0.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f },
    { 0.0f,0.0f, 0.0f,1.0f, 0.5f,0.0f, 1.0f,1.0f, 1.0f,0.0f, 1.0f,0.0f },
    { 0.0f,0.0f, 0.0f,1.0f, 1.0f,0.0f, 1.0f,1.0f, 1.0f,1.0f, 1.0f,1.0f },
    { 0.0f,0.0f, 0.0f,1.0f, 1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f, 0.0f,0.0f },
    { 0.0f,0.0f, 0.0f,1.0f, 1.0f,1.0f, 1.0f,0.5f, 0.0f,0.5f, 0.0f,0.5f },
    { 1.0f,0.0f, 0.0f,0.0f, 0.0f,1.0f, 1.0f,1.0f, 1.0f,0.0f, 0.75f,0.25f },
    { 0.0f,0.0f, 0.0f,1.0f, 1.0f,1.0f, 1.0f,0.5f, 0.0f,0.5f, 1.0f,0.0f },
    { 1.0f,1.0f, 0.0f,0.8f, 0.0f,0.7f, 1.0f,0.3f, 1.0f,0.2f, 0.0f,0.0f },
    { 0.0f,1.0f, 1.0f,1.0f, 0.5f,1.0f, 0.5f,0.0f, 0.5f,0.0f, 0.5f,0.0f },
    { 0.0f,1.0f, 0.0f,0.25f, 0.25f,0.0f, 0.75f,0.0f, 1.0f,0.25f, 1.0f,1.0f },
    { 0.0f,1.0f, 0.5f,0.0f, 1.0f,1.0f, 1.0f,1.0f, 1.0f,1.0f, 1.0f,1.0f },
    { 0.0f,1.0f, 0.25f,0.0f, 0.5f,0.5f, 0.75f,0.0f, 1.0f,1.0f, 1.0f,1.0f },
    { 0.0f,1.0f, 1.0f,0.0f, 0.5f,0.5f, 1.0f,1.0f, 0.0f,0.0f, 0.0f,0.0f },
    { 0.0f,1.0f, 0.5f,0.5f, 1.0f,1.0f, 0.5f,0.5f, 0.5f,0.0f, 0.5f,0.0f },
    { 0.0f,1.0f, 1.0f,1.0f, 0.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f }, //Z
    { 0.0f,0.0f, 0.0f,1.0f, 1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f, 1.0f,1.0f }, // 0
    { 0.0f,0.5f, 1.0f,1.0f, 1.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f, 1.0f,0.0f },
    { 0.0f,0.75f, 0.25f,1.0f, 0.75f,1.0f, 1.0f,0.75f, 0.0f,0.0f, 1.0f,0.0f },
    { 0.0f,1.0f, 1.0f,1.0f, 0.5f,0.6f, 0.5f,0.4f, 1.0f,0.0f, 0.0f,0.0f },
    { 1.0f,1.0f, 0.0f,0.25f, 1.0f,0.25f, 0.75f,0.25f, 0.75f,0.5f, 0.75f,0.0f },
    { 1.0f,1.0f, 0.0f,1.0f, 0.0f,0.5f, 1.0f,0.5f, 1.0f,0.0f, 0.0f,0.0f },
    { 1.0f,1.0f, 0.0f,0.5f, 1.0f,0.5f, 1.0f,0.0f, 0.0f,0.0f, 0.0f,0.5f },
    { 0.0f,1.0f, 1.0f,1.0f, 0.0f,0.0f, 0.5f,0.5f, 0.25f,0.5f, 0.75f,0.5f },
    { 0.0f,1.0f, 1.0f,1.0f, 0.0f,0.0f, 1.0f,0.0f, 0.0f,1.0f, 1.0f,0.0f },
    { 1.0f,0.5f, 0.0f,0.5f, 0.0f,1.0f, 1.0f,1.0f, 1.0f,0.5f, 0.0f,0.0f }, //9
    { 0.0f,0.5f, 1.0f,0.5f, 1.0f,0.5f, 1.0f,0.5f, 1.0f,0.5f, 1.0f,0.5f }, //-
    { 0.45f,0.0f, 0.55f,0.0f, 0.55f,0.1f, 0.45f,0.1f, 0.45f,0.0f, 0.45f,0.0f }, //.
    { 0.5f,0.465f, 0.475f,0.56f, 0.55f,0.5f, 0.45f,0.5f, 0.525f,0.56f, 0.5f,0.465f }, //*
};

#ifdef __cplusplus
extern "C" {
#endif

TRAYRACING_DECL Vec2 vec2_inv(Vec2 a);
TRAYRACING_DECL Vec2 vec2_add(Vec2 a, Vec2 b);
TRAYRACING_DECL Vec2 vec2_sub(Vec2 a, Vec2 b);
TRAYRACING_DECL Vec2 vec2_scale(float f, Vec2 a);
TRAYRACING_DECL Vec2 vec2_mul(Vec2 a, Vec2 b);
TRAYRACING_DECL float vec2_dot(Vec2 a, Vec2 b);
TRAYRACING_DECL float vec2_length_sqr(Vec2 a);
TRAYRACING_DECL float vec2_length(Vec2 a);
TRAYRACING_DECL Vec2 vec2_norm(Vec2 a);
TRAYRACING_DECL float vec2_dist(Vec2 a, Vec2 b);
TRAYRACING_DECL Vec2 vec2_lerp(Vec2 a, Vec2 b, float t);

TRAYRACING_DECL Vec3 vec3_inv(Vec3 a);
TRAYRACING_DECL Vec3 vec3_add(Vec3 a, Vec3 b);
TRAYRACING_DECL Vec3 vec3_sub(Vec3 a, Vec3 b);
TRAYRACING_DECL Vec3 vec3_scale(float f, Vec3 a);
TRAYRACING_DECL Vec3 vec3_mul(Vec3 a, Vec3 b);
TRAYRACING_DECL float vec3_dot(Vec3 a, Vec3 b);
TRAYRACING_DECL Vec3 vec3_cross(Vec3 a, Vec3 b);
TRAYRACING_DECL float vec3_length_sqr(Vec3 a);
TRAYRACING_DECL float vec3_length(Vec3 a);
TRAYRACING_DECL Vec3 vec3_norm(Vec3 a);
TRAYRACING_DECL float vec3_dist(Vec3 a, Vec3 b);
TRAYRACING_DECL Vec3 vec3_reflect(Vec3 n, Vec3 v);
TRAYRACING_DECL Vec3 vec3_refract(Vec3 n, Vec3 i, Vec3 refrIdx);
TRAYRACING_DECL Vec3 vec3_lerp(Vec3 a, Vec3 b, float t);
TRAYRACING_DECL Vec3 vec3_tonemap_hejl_dawson(Vec3 in);
TRAYRACING_DECL Vec3 vec3_srgb_to_linear(Vec3 in);

TRAYRACING_DECL Camera camera_create(Vec3 eye, Vec3 lookat, Vec3 up, float fovy);
TRAYRACING_DECL void camera_set(Camera *const camera, Vec3 eye, Vec3 lookat, Vec3 up, float fovy);

TRAYRACING_DECL Material material_create(Vec3 ambient, Vec3 diffuse, Vec3 specular, float shininess, Vec3 refrIdx, Vec3 absorption, uint8_t flags);

TRAYRACING_DECL ResourcePool resourcepool_create(void);
TRAYRACING_DECL void resourcepool_add_material(ResourcePool *const pResourcePool, Material material);

TRAYRACING_DECL bool frame_save_to_stdout(Frame const *const frame);
TRAYRACING_DECL bool frame_save_to_file(Frame const *const frame);
TRAYRACING_DECL void frame_render_frametime(Frame *const frame);

TRAYRACING_DECL void line_render(Frame *const frame, Vec2 start, Vec2 end, Vec3 color, uint8_t thickness);

TRAYRACING_DECL void text_render(Frame *const frame, char const *text, Vec2 position, uint8_t size, Vec3 color);

TRAYRACING_DECL double time_diff_in_sec(struct timespec* start, struct timespec* end);

TRAYRACING_DECL Scene scene_create(Camera cam, Vec3 La, uint8_t maxRayDepth);
TRAYRACING_DECL void scene_add_sphere(Scene *const scene, Sphere sphere);
TRAYRACING_DECL void scene_add_light(Scene *const scene, Light light);
TRAYRACING_DECL void scene_render(Scene const *const scene, Frame *const frame);

#ifdef __cplusplus
}
#endif

#endif // TRAYRACING_H

#ifdef TRAYRACING_IMPLEMENTATION


#ifndef PRECISION
#define PRECISION 1e-4f
#endif

#ifndef M_PIf
#define M_PIf 3.141593f
#endif

#ifdef __cplusplus
#define LITERAL(x) x
#else
#define LITERAL(x) (x)
#endif

typedef struct Ray {
    Vec3 origin;
    Vec3 direction;
} Ray;

typedef struct Hit {
    float t;
    Vec3 position;
    Vec3 normal;
    Material const *material;
} Hit;

static inline float rand_float(float lowerBound, float upperBound)
{
    return (upperBound - lowerBound) * ((float)rand() / RAND_MAX) + lowerBound;
}

static inline int rand_int(int lowerBound, int upperBound)
{
    return rand() % (upperBound - lowerBound + 1) + lowerBound;
}

static inline float clamp(float v, float lowerBound, float upperBound)
{
    return v < lowerBound ? lowerBound : v > upperBound ? upperBound : v;
}

static inline float deg2rad(float f)
{
    return f * (M_PIf / 180.0f);
}

static inline float rad2deg(float f)
{
    return f * (180.0f / M_PIf);
}

static inline float tonemap_hejl_dawson(float x)
{
    x = fmaxf(0.0f, x - 0.004f);
    return (x * (6.2f * x + 0.5f)) / (x * (6.2f * x + 1.7f) + 0.06f);
}

static inline float srgb_to_linear(float x)
{
    return powf(x, 2.2f);
}

static inline Vec2 vec2_zero(void)
{
    return LITERAL(Vec2){.x = 0.0f, .y = 0.0f};
}

static inline Vec2 vec2_one(void)
{
    return LITERAL(Vec2){.x = 1.0f, .y = 1.0f};
}

static inline Vec2 vec2_unit_x(void)
{
    return LITERAL(Vec2){.x = 1.0f, .y = 0.0f};
}

static inline Vec2 vec2_unit_y(void)
{
    return LITERAL(Vec2){.x = 0.0f, .y = 1.0f};
}

static inline Vec2 vec2_negative_unit_x(void)
{
    return LITERAL(Vec2){.x = -1.0f, .y = 0.0f};
}

static inline Vec2 vec2_negative_unit_y(void)
{
    return LITERAL(Vec2){.x = 0.0f, .y = -1.0f};
}

Vec2 vec2_inv(Vec2 a)
{
    return LITERAL(Vec2){.x = -a.x, .y = -a.y};
}

Vec2 vec2_add(Vec2 a, Vec2 b)
{
    return LITERAL(Vec2){.x = a.x + b.x, .y = a.y + b.y};
}

Vec2 vec2_sub(Vec2 a, Vec2 b)
{
    return LITERAL(Vec2){.x = a.x - b.x, .y = a.y - b.y};
}

Vec2 vec2_scale(float f, Vec2 a)
{
    return LITERAL(Vec2){.x = f * a.x, .y = f * a.y};
}

Vec2 vec2_mul(Vec2 a, Vec2 b)
{
    return LITERAL(Vec2){.x = a.x * b.x, .y = a.y * b.y};
}

float vec2_dot(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

float vec2_length_sqr(Vec2 a)
{
    return a.x * a.x + a.y * a.y;
}

float vec2_length(Vec2 a)
{
    return sqrtf(vec2_length_sqr(a));
}

Vec2 vec2_norm(Vec2 a)
{
    float const len = vec2_length(a);

    return (len > PRECISION) ? vec2_scale(1.0f / len, a) : vec2_zero();
}

float vec2_dist(Vec2 a, Vec2 b)
{
    return vec2_length(vec2_sub(b, a));
}

Vec2 vec2_lerp(Vec2 a, Vec2 b, float t)
{
    return vec2_add(vec2_scale(1.0f - t, a), vec2_scale(t, b));
}

static inline Vec3 vec3_zero(void)
{
    return LITERAL(Vec3){.x = 0.0f, .y = 0.0f, .z = 0.0f};
}

static inline Vec3 vec3_one(void)
{
    return LITERAL(Vec3){.x = 1.0f, .y = 1.0f, .z = 1.0f};
}

static inline Vec3 vec3_unit_x(void)
{
    return LITERAL(Vec3){.x = 1.0f, .y = 0.0f, .z = 0.0f};
}

static inline Vec3 vec3_unit_y(void)
{
    return LITERAL(Vec3){.x = 0.0f, .y = 1.0f, .z = 0.0f};
}

static inline Vec3 vec3_unit_z(void)
{
    return LITERAL(Vec3){.x = 0.0f, .y = 0.0f, .z = 1.0f};
}

static inline Vec3 vec3_negative_unit_x(void)
{
    return LITERAL(Vec3){.x = -1.0f, .y = 0.0f, .z = 0.0f};
}

static inline Vec3 vec3_negative_unit_y(void)
{
    return LITERAL(Vec3){.x = 0.0f, .y = -1.0f, .z = 0.0f};
}

static inline Vec3 vec3_negative_unit_z(void)
{
    return LITERAL(Vec3){.x = 0.0f, .y = 0.0f, .z = -1.0f};
}

Vec3 vec3_inv(Vec3 a)
{
    return LITERAL(Vec3){.x = -a.x, .y = -a.y, .z = -a.z};
}

Vec3 vec3_add(Vec3 a, Vec3 b)
{
    return LITERAL(Vec3){.x = a.x + b.x, .y = a.y + b.y, .z = a.z + b.z};
}

Vec3 vec3_sub(Vec3 a, Vec3 b)
{
    return LITERAL(Vec3){.x = a.x - b.x, .y = a.y - b.y, .z = a.z - b.z};
}

Vec3 vec3_scale(float f, Vec3 a)
{
    return LITERAL(Vec3){.x = f * a.x, .y = f * a.y, .z = f * a.z };
}

Vec3 vec3_mul(Vec3 a, Vec3 b)
{
    return LITERAL(Vec3){.x = a.x * b.x, .y = a.y * b.y, .z = a.z * b.z};
}

float vec3_dot(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 vec3_cross(Vec3 a, Vec3 b)
{
    return LITERAL(Vec3){  .x = a.y * b.z - a.z * b.y,
                    .y = a.z * b.x - a.x * b.z,
                    .z = a.x * b.y - a.y * b.x};
}

float vec3_length_sqr(Vec3 a)
{
    return a.x * a.x + a.y * a.y + a.z * a.z;
}

float vec3_length(Vec3 a)
{
    return sqrtf(vec3_length_sqr(a));
}

Vec3 vec3_norm(Vec3 a)
{
    float const len = vec3_length(a);

    return (len > PRECISION) ? vec3_scale(1.0f / len, a) : vec3_zero();
}

float vec3_dist(Vec3 a, Vec3 b)
{
    return vec3_length(vec3_sub(b, a));
}

Vec3 vec3_reflect(Vec3 n, Vec3 v)
{
    return vec3_sub(v, vec3_scale(2.0f,  vec3_scale(vec3_dot(n, v),  n)));
}

Vec3 vec3_refract(Vec3 n, Vec3 i, Vec3 refrIdx)
{
    // Use the average refractive index across channels
    float eta = (refrIdx.x + refrIdx.y + refrIdx.z) * 0.333333f;

    float cosa = vec3_dot(n, i);
    if (cosa > 0) {
        cosa = -cosa;
        eta = 1.0f / eta;
    }

    float const invEta = 1.0f / eta;
    float const discriminant = 1.0f - (1.0f - cosa * cosa) * invEta * invEta;

    if (discriminant < 0.0f) {
        return vec3_reflect(n, i);
    }

    return vec3_add(vec3_scale(invEta, i),
                    vec3_scale(invEta * cosa - sqrtf(discriminant), n));
}

Vec3 vec3_lerp(Vec3 a, Vec3 b, float t)
{
    return vec3_add(vec3_scale(1.0f - t, a), vec3_scale(t, b));
}

Vec3 vec3_tonemap_hejl_dawson(Vec3 in)
{
    return LITERAL(Vec3) {
        .r = tonemap_hejl_dawson(in.r),
        .g = tonemap_hejl_dawson(in.g),
        .b = tonemap_hejl_dawson(in.b),
    };
}

Vec3 vec3_srgb_to_linear(Vec3 in)
{
    return LITERAL(Vec3) {
        .r = srgb_to_linear(in.r),
        .g = srgb_to_linear(in.g),
        .b = srgb_to_linear(in.b),
    };
}

Camera camera_create(Vec3 eye, Vec3 lookat, Vec3 up, float fovy)
{
    Camera camera;

    camera_set(&camera, eye, lookat, up, fovy);

    return camera;
}

void camera_set(Camera *const camera, Vec3 eye, Vec3 lookat, Vec3 up, float fovy)
{
    camera->eye = eye;
    camera->forward = vec3_norm(vec3_sub(lookat, eye));
    camera->right = vec3_norm(vec3_cross(camera->forward, up));
    camera->up = vec3_norm(vec3_cross(camera->right, camera->forward));
    camera->tanHalfFovY = tanf(fovy * 0.5f);
}

static Vec3 light_intensity(Light const *const light, Hit const *const hit)
{
    switch(light->type)
    {
        case LT_DIRECTIONAL: return light->exitance;
        case LT_POINT:
        {
            Vec3 const to_light = vec3_sub(light->position, hit->position);
            return vec3_scale(1.0f / vec3_length_sqr(to_light), light->exitance);
        }
        default: return vec3_zero();
    }
}

static Vec3 light_inverse_direction(Light const *const light, Hit const *const hit)
{
    switch(light->type)
    {
        case LT_DIRECTIONAL: return vec3_norm(vec3_inv(light->direction));
        case LT_POINT:       return vec3_norm(vec3_sub(light->position, hit->position));
        default:             return vec3_zero();
    }
}

static Ray camera_get_ray(Camera const *const camera, uint32_t x, uint32_t y, uint32_t screenWidth, uint32_t screenHeight, float xOffset, float yOffset)
{
    float const aspect_ratio = (float)screenWidth / screenHeight;
    float const tan_half_fovy = camera->tanHalfFovY;
    float const half_width = tan_half_fovy * aspect_ratio;

    Vec3 const pixel_pos = vec3_add(
                vec3_add(vec3_add(camera->eye, camera->forward),
                vec3_scale((2.0f * (x + xOffset) / screenWidth - 1.0f) * half_width, camera->right)),
                vec3_scale((2.0f * (y + yOffset) / screenHeight - 1.0f) * tan_half_fovy, camera->up));

    return LITERAL(Ray){camera->eye, vec3_norm(vec3_sub(pixel_pos, camera->eye))};
}

Material material_create(Vec3 ambient, Vec3 diffuse, Vec3 specular, float shininess, Vec3 refrIdx, Vec3 absorption, uint8_t flags)
{
    Material material;

    material.flags = flags;

    if (flags & MT_ROUGH) {
        material.ambient = ambient;
        material.diffuse = diffuse;
        material.specular = specular;
        material.shininess = shininess;
    }

    if (flags & (MT_REFLECTIVE | MT_REFRACTIVE)) {
        material.refrIdx = refrIdx;
        material.absorpCoeff = absorption;

        Vec3 const refrIdxP1 = vec3_add(refrIdx, vec3_one());
        Vec3 const refrIdxM1 = vec3_sub(refrIdx, vec3_one());
        Vec3 const absorpCoeff2 = vec3_mul(material.absorpCoeff, material.absorpCoeff);
        Vec3 const num = vec3_add(vec3_mul(refrIdxM1,  refrIdxM1), absorpCoeff2);
        Vec3 const denom = vec3_add(vec3_mul(refrIdxP1,  refrIdxP1), absorpCoeff2);

        material.minReflectance = LITERAL(Vec3){.r = num.r / denom.r, .g = num.g / denom.g, .b = num.b / denom.b};
    }

    return material;
}

static Vec3 material_shade_phong_blinn(Material const *const material, Vec3 normal, Vec3 toEye, Vec3 toLight, Vec3 inRadiance)
{
    Vec3 outRadiance = vec3_zero();
    float const NdotL = vec3_dot(normal, toLight);
    if (NdotL < 0)
    {
        return outRadiance;
    }
    outRadiance = vec3_scale(NdotL, vec3_mul(inRadiance, material->diffuse));
    Vec3 const halfway = vec3_norm(vec3_add(toEye, toLight));
    float const NdotH = vec3_dot(normal, halfway);
    if (NdotH < 0)
    {
        return outRadiance;
    }

    return vec3_add(outRadiance, vec3_scale(powf(NdotH, material->shininess), vec3_mul(inRadiance, material->specular)));
}

static Vec3 material_shade_fresnel(Material const *const material, Vec3 normal, Vec3 toEye)
{
    float const cosa = fabsf(vec3_dot(normal, toEye));

    return vec3_add(material->minReflectance, vec3_scale(powf(1.0f - cosa, 5), vec3_sub(vec3_one(), material->minReflectance)));
}

static Material material_emerald(void)
{
    Vec3 const diffuse = vec3_srgb_to_linear(LITERAL(Vec3){.r = 0.07568f, .g = 0.61424f, .b = 0.07568f});
    Vec3 const specular = vec3_srgb_to_linear(LITERAL(Vec3){.r = 0.633f, .g = 0.727811f, .b = 0.633f});
    Vec3 const ambient = vec3_srgb_to_linear(LITERAL(Vec3){.r = 0.0215f, .g = 0.1745f, .b = 0.02145f});
    float const shininess = 76.8f;

    return material_create(ambient, diffuse, specular, shininess, vec3_zero(), vec3_zero(), MT_ROUGH);
}

static Material material_gold(void)
{
    Vec3 const n = {.r = 0.17055f, .g = 0.38442f, .b = 1.44250f};
    Vec3 const k = {.r = 3.61240f, .g = 2.41110f, .b = 1.83330f};

    return material_create(vec3_zero(), vec3_zero(), vec3_zero(), 0.0f, n, k, MT_REFLECTIVE);
}

static Material material_glass(void)
{
    Vec3 const n = {.r = 1.5f, .g = 1.5f, .b = 1.5f};
    Vec3 const k = {.r = 0.0f, .g = 0.0f, .b = 0.0f};

    return material_create(vec3_zero(), vec3_zero(), vec3_zero(), 0.0f, n, k, MT_REFLECTIVE | MT_REFRACTIVE);
}

static Material material_silver(void)
{
    Vec3 const n = {.r = 0.051585f, .g = 0.057345f, .b = 0.045050f};
    Vec3 const k = {.r = 4.340000f, .g = 3.493800f, .b = 2.476400f};

    return material_create(vec3_zero(), vec3_zero(), vec3_zero(), 0.0f, n, k, MT_REFLECTIVE);
}

static Material material_diamond(void)
{
    Vec3 const n = {.r = 2.410f, .g = 2.421f, .b = 2.435f};
    Vec3 const k = {.r = 0.0f, .g = 0.0f, .b = 0.0f};

    return material_create(vec3_zero(), vec3_zero(), vec3_zero(), 0.0f, n, k, MT_REFLECTIVE | MT_REFRACTIVE);
}

static Material material_copper(void)
{
    Vec3 const n = {.r = 0.27105f, .g = 0.67693f, .b = 1.31640f};
    Vec3 const k = {.r = 3.60920f, .g = 2.62480f, .b = 2.29210f};

    return material_create(vec3_zero(), vec3_zero(), vec3_zero(), 0.0f, n, k, MT_REFLECTIVE);
}

static float sphere_intersect_t(Sphere const *const sphere, Ray const *const ray)
{
    Vec3 const dist = vec3_sub(ray->origin, sphere->center);
    float const r = sphere->radius;
    float const half_b = vec3_dot(dist, ray->direction);
    float const c = vec3_length_sqr(dist) - r * r;
    float const disc = half_b * half_b - c;

    if (disc < 0.0f) {
        return -1.0f;
    }
    float const root = sqrtf(disc);
    float t = -half_b - root;
    if (t > PRECISION) {
        return t;
    }
    t = -half_b + root;

    return t > PRECISION ? t : -1.0f;
}

static Hit sphere_intersect(Sphere const *const sphere, Ray const *const ray, float t)
{
    Hit hit;

    hit.t = t;
    hit.position = vec3_add(ray->origin, vec3_scale(hit.t, ray->direction));
    hit.normal = vec3_scale(1.0f / sphere->radius, vec3_sub(hit.position, sphere->center));
    if (vec3_dot(ray->direction, hit.normal) > 0.0f) {
        hit.normal = vec3_inv(hit.normal);
    }
    hit.material = sphere->material;

    return hit;
}

ResourcePool resourcepool_create(void)
{
    ResourcePool resourcePool;

    resourcePool.currentMaterialCount = 0;

    return resourcePool;
}

void resourcepool_add_material(ResourcePool *const pResourcePool, Material material)
{
    if (pResourcePool->currentMaterialCount < MAX_MATERIAL_COUNT) {
        pResourcePool->materials[pResourcePool->currentMaterialCount++] = material;
    }
}

bool frame_save_to_stdout(Frame const *const frame)
{
    static uint32_t counter = 0;

    if (counter++ > 9999)
    {
        fprintf(stderr, "No more frames will be written to stdout in this session!\n");
        return false;
    }

    char frame_string[(FRAME_WIDTH + 1) * (FRAME_HEIGHT) + 1];
    uint32_t index = 0;

    char const ramp[] = " .:-=+*#%@";

    // Calculate ramp_max_index by ignoring the '\0' at the end of the string.
    uint8_t const ramp_max_index = sizeof(ramp) - 2;

    for (int32_t y = FRAME_HEIGHT - 1; y >= 0; --y)
    {
        for (int32_t x = 0; x < FRAME_WIDTH; ++x)
        {
            Vec3 const *const pixel = &(frame->data[y * FRAME_WIDTH + x]);

            // Use the luminosity formula to calculate brightness.
            float const brightness = 0.299f * pixel->r + 0.587f * pixel->g + 0.114f * pixel->b;

            frame_string[index++] = ramp[(uint8_t)(ramp_max_index * brightness)];
        }
        frame_string[index++] = '\n';
    }
    frame_string[index] = '\0';

    // Move the cursor back to the top-left corner (0,0)
    printf("\033[H");

    printf("%s\n", frame_string);

    fflush(stdout);

    return true;
}

bool frame_save_to_file(Frame const *const frame)
{
    // Assemble output file name.
    static uint32_t counter = 0;

    if (counter > 999)
    {
        fprintf(stderr, "No more screenshots will be written in this session!\n");
        return false;
    }

    char output_path[256];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    snprintf(output_path, sizeof(output_path), SCREENSHOTS_FOLDER"screenshot_%d%02d%02dT%02d%02d%02d_%03d.ppm",
            t->tm_year + 1900,
            t->tm_mon + 1,
            t->tm_mday,
            t->tm_hour,
            t->tm_min,
            t->tm_sec,
            counter++);

    // Open file.
    FILE* file = fopen(output_path, "wb");

    if (NULL == file)
    {
        perror(output_path);
        return false;
    }

    // Write meta data into file.
    fprintf(file, "P6\n%d %d\n255\n", FRAME_WIDTH, FRAME_HEIGHT);

    // Write pixel data into file, from the top left pixel to the bottom right pixel.
    for (int32_t y = FRAME_HEIGHT - 1; y >= 0; --y)
    {
        for (int32_t x = 0; x < FRAME_WIDTH; ++x)
        {
            Vec3 const *const pixel = &(frame->data[y * FRAME_WIDTH + x]);

            uint8_t const r = pixel->r * 255;
            uint8_t const g = pixel->g * 255;
            uint8_t const b = pixel->b * 255;

            uint8_t data[3] = { r, g, b };

            fwrite(data, 1, sizeof(data), file);
        }
    }

    // Close file.
    fclose(file);

    printf("Screenshot is saved as \'%s\'.\n", output_path);

    return true;
}

void frame_render_frametime(Frame *const frame)
{
    char text[16];
    Vec3 const lineColor = {.r = 0.5f, .g = 0.5f, .b = 0.5f};
    Vec2 const offset = {.x = 5.0f, .y = 5.0f};

    snprintf(text, sizeof(text), "%.2fms", 1000 * frame->frameTimeInSec);
    text_render(frame, text, offset, 8, lineColor);
}

void line_render(Frame *const frame, Vec2 start, Vec2 end, Vec3 color, uint8_t thickness)
{
    Vec2 const direction = vec2_norm(vec2_sub(end, start));
    Vec2 const perpendicular = {.x = -direction.y, .y = direction.x};

    for (float t = 0.0f, delta = 0.125f / vec2_dist(start, end), tend = 1.0f + delta; t < tend; t += delta)
    {
        Vec2 const p = vec2_lerp(start, end, t);
        frame->data[(int)(p.y + 0.5f) * FRAME_WIDTH + (int)(p.x + 0.5f)] = color;

        for (uint8_t i = 2; i <= thickness; ++i)
        {
            Vec2 p2 = vec2_scale(i / 2, perpendicular);

            if (i % 2 == 0) {
                p2 = vec2_add(p, p2);
            } else {
                p2 = vec2_sub(p, p2);
            }

            frame->data[(int)(p2.y + 0.5f) * FRAME_WIDTH + (int)(p2.x + 0.5f)] = color;
        }
    }
}

static inline char glyph_character_map(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0' + ('Z' - 'A' + 1);
    }
    if (c == '-') {
        return 36;
    }
    if (c == '.') {
        return 37;
    }
    if (c == ' ') {
        return -1;
    }

    // Convert character to lower case.
    c |= 0x20;

    if (c >= 'a' && c <= 'z') {
        return c - 'a';
    }

    return 38;
}

void text_render(Frame *const frame, char const *text, Vec2 position, uint8_t size, Vec3 color)
{
    uint8_t const GLYPH_POINT_COUNT = GLYPH_DATA_SIZE / 2;
    float const step = 1.5f * size;

    char c;
    while ((c = *(text++)))
    {
        char const index = glyph_character_map(c);

        if (index != -1) {
            float* glyph_normal_coords = font[index];
            Vec2 glyph_pixel_coords[GLYPH_POINT_COUNT];

            for (size_t i = 0; i < GLYPH_DATA_SIZE; i += 2)
            {
                glyph_pixel_coords[i/2] =
                    vec2_add(vec2_scale(size, LITERAL(Vec2){.x = glyph_normal_coords[i], .y = glyph_normal_coords[i+1]}), position);
            }

            for (size_t i = 0, n = GLYPH_POINT_COUNT - 1; i < n; ++i)
            {
                line_render(frame, glyph_pixel_coords[i], glyph_pixel_coords[i+1], color, 1);
            }
        }

        position = vec2_add(position, LITERAL(Vec2){.x = step, .y = 0.0f});
    }
}

double time_diff_in_sec(struct timespec* start, struct timespec* end)
{
    return (end->tv_sec - start->tv_sec) + (end->tv_nsec - start->tv_nsec) * 1.0e-9;
}

Scene scene_create(Camera cam, Vec3 La, uint8_t maxRayDepth)
{
    Scene scene;

    scene.currentSphereCount = 0;
    scene.currentLightCount = 0;
    scene.camera = cam;
    scene.ambientLight = La;
    scene.maxRayDepth = maxRayDepth;

    return scene;
}

void scene_add_sphere(Scene *const scene, Sphere sphere)
{
    if (scene->currentSphereCount < MAX_SPHERE_COUNT) {
        scene->spheres[scene->currentSphereCount++] = sphere;
    }
}

void scene_add_light(Scene *const scene, Light light)
{
    if (scene->currentLightCount < MAX_LIGHT_COUNT) {
        scene->lights[scene->currentLightCount++] = light;
    }
}

static Hit scene_raycast(Scene const *const scene, Ray const *const ray)
{
    float bestT = -1.0f;
    int bestIdx = -1;

    Sphere const *const spheres = scene->spheres;

    for (uint8_t i = 0, sphereCount = scene->currentSphereCount; i < sphereCount; ++i)
    {
        float const t = sphere_intersect_t(&spheres[i], ray);

        if (t > 0.0f && (bestT < 0.0f || t < bestT))
        {
            bestT = t;
            bestIdx = i;
        }
    }

    if (bestT < 0.0f)
    {
        Hit hit;
        hit.t = bestT;

        return hit;
    }

    return sphere_intersect(&spheres[bestIdx], ray, bestT);
}

static bool scene_shadowcast(Scene const *const scene, Ray const *const ray, Light const *const light)
{
    Sphere const *const spheres = scene->spheres;
    LightType lightType = light->type;
    float const maxDistance = vec3_dist(light->position, ray->origin);

    for (uint8_t i = 0, sphereCount = scene->currentSphereCount; i < sphereCount; ++i)
    {
        float const t = sphere_intersect_t(&spheres[i], ray);

        if (t <= 0.0f) {
            continue;
        }

        if (lightType == LT_DIRECTIONAL) {
            return true;
        }

        if (lightType == LT_POINT && t < maxDistance) {
            return true;
        }
    }

    return false;
}

static Vec3 scene_raytrace(Scene const *const scene, Ray const *const ray, uint8_t depth)
{
    if (depth >= scene->maxRayDepth)
    {
        return scene->ambientLight;
    }

    Hit const hit = scene_raycast(scene, ray);
    if (hit.t < 0)
    {
        return scene->ambientLight;
    }

    Vec3 outRadiance = vec3_zero();
    Vec3 const viewDir = vec3_inv(ray->direction);

    if (hit.material->flags & MT_ROUGH)
    {
        outRadiance = vec3_add(outRadiance, vec3_mul(hit.material->ambient, scene->ambientLight));
        for (uint8_t i = 0, lightCount = scene->currentLightCount; i < lightCount; ++i)
        {
            Vec3 const toLight = light_inverse_direction(&scene->lights[i], &hit);
            Ray const shadowRay = {vec3_add(hit.position, vec3_scale(PRECISION, hit.normal)), toLight};
            if (!scene_shadowcast(scene, &shadowRay, &scene->lights[i]))
            {
                Vec3 const intensity = light_intensity(&scene->lights[i], &hit);
                outRadiance = vec3_add(outRadiance, material_shade_phong_blinn(hit.material, hit.normal, viewDir, toLight, intensity));
            }
        }
    }
    if (hit.material->flags & (MT_REFLECTIVE | MT_REFRACTIVE))
    {
        Vec3 const reflectance = material_shade_fresnel(hit.material, hit.normal, viewDir);

        if (hit.material->flags & MT_REFLECTIVE)
        {
            Vec3 const reflectedDirection = vec3_norm(vec3_reflect(hit.normal, ray->direction));
            Ray const reflectedRay = {vec3_add(hit.position, vec3_scale(PRECISION, hit.normal)), reflectedDirection};
            outRadiance = vec3_add(outRadiance, vec3_mul(reflectance, scene_raytrace(scene, &reflectedRay, depth + 1)));
        }
        if (hit.material->flags & MT_REFRACTIVE)
        {
            Vec3 const refractedDirection = vec3_norm(vec3_refract(hit.normal, ray->direction, hit.material->refrIdx));
            Ray const refractedRay = {vec3_sub(hit.position, vec3_scale(PRECISION, hit.normal)), refractedDirection};
            outRadiance = vec3_add(outRadiance, vec3_mul(vec3_sub(vec3_one(), reflectance), scene_raytrace(scene, &refractedRay, depth + 1)));
        }
    }

    return outRadiance;
}

void scene_render(Scene const *const scene, Frame *const frame)
{
    static const Vec2 pixelSamples[SAMPLES_PER_PIXEL] =
    {
        {.x = 0.375f, .y = 0.125f },
        {.x = 0.875f, .y = 0.375f },
        {.x = 0.125f, .y = 0.675f },
        {.x = 0.675f, .y = 0.875f }
    };

    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    float const normalizingFactor = 1.0f / SAMPLES_PER_PIXEL;

    for (uint32_t y = 0; y < FRAME_HEIGHT; ++y)
    {
        for (uint32_t x = 0; x < FRAME_WIDTH; ++x)
        {
            Vec3 pixelColor = vec3_zero();
            for (uint8_t sample = 0; sample < SAMPLES_PER_PIXEL; ++sample)
            {
                Vec2 const *const pixelSample = pixelSamples + sample;
                Ray const ray = camera_get_ray(&(scene->camera), x, y, FRAME_WIDTH, FRAME_HEIGHT, pixelSample->x, pixelSample->y);
                pixelColor = vec3_add(pixelColor, scene_raytrace(scene, &ray, 0));
            }
            Vec3 const avgPixelColor = vec3_scale(normalizingFactor, pixelColor);
            Vec3 const ldrPixelColor = vec3_tonemap_hejl_dawson(avgPixelColor);
            frame->data[y * FRAME_WIDTH + x] = ldrPixelColor;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    frame->frameTimeInSec = time_diff_in_sec(&start, &end);
}

#endif // TRAYRACING_IMPLEMENTATION
