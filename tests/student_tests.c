#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include "forces.h"
#include "test_util.h"

list_t *make_shape() {
    list_t *shape = list_init(4, free);
    vector_t *v = malloc(sizeof(*v));
    *v = (vector_t){-1, -1};
    list_add(shape, v);
    v = malloc(sizeof(*v));
    *v = (vector_t){+1, -1};
    list_add(shape, v);
    v = malloc(sizeof(*v));
    *v = (vector_t){+1, +1};
    list_add(shape, v);
    v = malloc(sizeof(*v));
    *v = (vector_t){-1, +1};
    list_add(shape, v);
    return shape;
}

//student written test for springs maybe like bounce off the spring and calculate height?
void test_spring() {
    const double M = 10;
    const double K = 2;
    //PERIOD
    const int STEPS = 1000000;
    const double DT = 2 * M_PI * sqrt(M/K) / STEPS;
    scene_t *scene = scene_init();
    body_t *mass = body_init(make_shape(), M, (rgb_color_t){0, 0, 0});
    scene_add_body(scene, mass);
    body_t *anchor = body_init(make_shape(), INFINITY, (rgb_color_t){0, 0, 0});
    scene_add_body(scene, anchor);
    create_spring(scene, K, mass, anchor);
    vector_t original = body_get_centroid(mass);
    for (int i = 0; i < STEPS; i++){
        scene_tick(scene, DT);
    }
    assert(vec_isclose(body_get_centroid(mass), original));
    scene_free(scene);
}

//student written test for drag
void test_drag() {
    const double GAMMA = 10;
    const double M = 10;
    //PERIOD
    const double DT = 1e-6;
    const int STEPS = 1000000;
    scene_t *scene = scene_init();
    body_t *mass = body_init(make_shape(), M, (rgb_color_t){0, 0, 0});
    vector_t velocity = {.x = 1000, .y = 500};
    body_set_velocity(mass, velocity);
    scene_add_body(scene, mass);
    create_drag(scene, GAMMA, mass);
    for (int i = 0; i < STEPS; i++){
        vector_t delta = vec_multiply(-1*DT*GAMMA/M, body_get_velocity(mass));
        vector_t new_vel = vec_add(delta, body_get_velocity(mass));
        scene_tick(scene, DT);
        assert(vec_isclose(body_get_velocity(mass), new_vel));
    }
    scene_free(scene);
}

vector_t get_momentum(body_t *body) {
    return vec_multiply(body_get_mass(body), body_get_velocity(body));
}

//student written test for gravity
void test_gravity() {
    const double M1 = 1;
    const double M_EARTH = 4;
    const double G = 6.67;
    const double DT = 1e-7;
    const int STEPS = 100000;
    scene_t *scene = scene_init();
    body_t *mass = body_init(make_shape(), M1, (rgb_color_t){0, 0, 0});
    scene_add_body(scene, mass);
    body_t *earth = body_init(make_shape(), M_EARTH, (rgb_color_t){0, 0, 0});
    body_set_centroid(earth, (vector_t){10, 20});
    scene_add_body(scene, earth);
    create_newtonian_gravity(scene, G, mass, earth);
    for (int i = 0; i < STEPS; i++) {
        assert(vec_isclose(get_momentum(earth), vec_negate(get_momentum(mass))));
        scene_tick(scene, DT);
    }
    scene_free(scene);
}

int main(int argc, char *argv[]) {
    // Run all tests if there are no command-line arguments
    bool all_tests = argc == 1;
    // Read test name from file
    char testname[100];
    if (!all_tests) {
        read_testname(argv[1], testname, sizeof(testname));
    }

    DO_TEST(test_spring)
    DO_TEST(test_drag)
    DO_TEST(test_gravity)
    puts("student_test PASS");
}