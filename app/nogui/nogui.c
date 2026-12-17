#define TRAYRACING_IMPLEMENTATION
#include "trayracing/trayracing.h"

ResourcePool resourcePool;
Frame frame;
Scene scene;

static void Init(void)
{
    resourcePool = resourcepool_create();

    resourcepool_add_material(&resourcePool, material_emerald());
    resourcepool_add_material(&resourcePool, material_gold());
    resourcepool_add_material(&resourcePool, material_glass());
    resourcepool_add_material(&resourcePool, material_silver());
    resourcepool_add_material(&resourcePool, material_diamond());
    resourcepool_add_material(&resourcePool, material_copper());

    Vec3 eye = {.x = 0.0f, .y = 2.0f, .z = 4.0f};
    Vec3 up = {.x = 0.0f, .y = 1.0f, .z = 0.0f};
    Vec3 lookat = {.x = 0.0f, .y = 0.0f, .z = 0.0f};
    float fovy = deg2rad(60.0f);
    Vec3 ambient = {.r = 0.51f, .g = 0.54f, .b = 0.58f};
    Vec3 ambientLrgb = vec3_srgb_to_linear_rgb(ambient);

    Camera camera = camera_create(eye, lookat, up, fovy);
    uint8_t const maxRayDepth = 5;
    scene = scene_create(camera, ambientLrgb, maxRayDepth);

    Vec3 lightDir = {.x = -1.0f, .y = -1.0f, .z = -1.0f};
    Light light = {.type = LT_DIRECTIONAL,
                   .exitance = {.r = 0.1f, .g = 0.1f, .b = 0.1f},
                   .direction = vec3_norm(lightDir)};
    Light redPointLight = {.type = LT_POINT,
                           .exitance = {.r = 50.0f, .g = 0.0f, .b = 0.0f},
                           .position = {.x = 2.0f, .y = 2.0f, .z = 0.0f}};
    Light bluePointLight = {.type = LT_POINT,
                            .exitance = {.r = 0.0f, .g = 0.0f, .b = 50.0f},
                            .position = {.x = -2.0f, .y = 2.0f, .z = 0.0f}};
    Light yellowPointLight = {.type = LT_POINT,
                              .exitance = {.r = 25.0f, .g = 25.0f, .b = 0.0f},
                              .position = {.x = 0.0f, .y = 2.0f, .z = -2.0f}};

    scene_add_light(&scene, light);
    scene_add_light(&scene, redPointLight);
    scene_add_light(&scene, bluePointLight);
    scene_add_light(&scene, yellowPointLight);

    float const sphereRadius = 0.5f;
    float const circleRadius = 1.5f;

    for (int i = 0; i < 6; ++i)
    {
        float const angle = 2.0f * M_PIf * i / 6.0f;
        float const x = circleRadius * cosf(angle);
        float const z = circleRadius * sinf(angle);

        Sphere const sphere = {.center = {.x = x, .y = sphereRadius, .z = z},
                               .radius = sphereRadius,
                               .material = &resourcePool.materials[i]};

        scene_add_sphere(&scene, sphere);
    }

    Vec3 center = {.x = 0.0f, .y = -100.0f, .z = 0.0f};
    float radius = 100.0f;
    Sphere sphere = {center, radius, &(resourcePool.materials[0])};
    scene_add_sphere(&scene, sphere);
}

static void Destroy(void)
{
}

static void Update(float dt)
{
    static float t = 0.0f;

    t += dt;

    scene.lights[1].position = LITERAL(Vec3){.x = 2.0f * cosf(0.1f * t),
                                             .y = 2.0f,
                                             .z = 2.0f * sinf(0.1f * t)};
    scene.lights[2].position = LITERAL(Vec3){.x = 2.0f * cosf(0.1f * t - M_PIf),
                                             .y = 2.0f,
                                             .z = 2.0f * sinf(0.1f * t - M_PIf)};
    scene.lights[3].position = LITERAL(Vec3){.x = 0.0f,
                                             .y = sinf(0.2f * t) + 2.0f,
                                             .z = -2.0f};

    Camera *const cam = &scene.camera;

    Vec3 const lookat = {.x = 0.5f * sinf(0.1f * t), .y = 0.0f, .z = 0.0f};
    Vec3 const up = {.x = 0.0f, .y = 1.0f, .z = 0.0f};
    float const fovy = deg2rad(60.0f);

    camera_set(cam, cam->eye, lookat, up, fovy);
}

static bool Draw(void)
{
    scene_render(&scene, &frame);
    frame_render_frametime(&frame);

    return frame_save_to_file(&frame);
}

int main(int argc, char **argv)
{
    Init();

    int result = EXIT_SUCCESS;

    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    while(1)
    {
        clock_gettime(CLOCK_MONOTONIC, &end);
        Update(time_diff_in_sec(&start, &end));
        if (!Draw())
        {
            result = EXIT_FAILURE;
            break;
        }

        start = end;
    }

    Destroy();

    return result;
}
