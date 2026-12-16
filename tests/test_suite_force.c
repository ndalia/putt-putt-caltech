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
    const double DT = 2 * M_PI * sqrt(M/K);
    const int STEPS = 5;
    scene_t *scene = scene_init();
    body_t *mass = body_init(make_shape(), M, (rgb_color_t){0, 0, 0});
    scene_add_body(scene, mass);
    body_t *anchor = body_init(make_shape(), INFINITY, (rgb_color_t){0, 0, 0});
    scene_add_body(scene, anchor);
    create_spring(scene, K, mass, anchor);
    vector_t original = body_get_centroid(mass);
    for (int i = 0; i < STEPS; i++){
        assert(vec_isclose(body_get_centroid(mass), original));
        scene_tick(scene, DT);
    }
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

vector_t gravity_dist(body_t *object, double DT) {
    vector_t dist = vec_add(vec_multiply(DT, body_get_velocity(object)), vec_multiply(0.5 * DT * DT / body_get_mass(object), body_get_force(object)));
    return dist;
}

//student written test for gravity
void test_gravity() {

    const double M1 = 4.5;
    const double M_EARTH = 5.9e24;
    const double G = 6.67e-11;
    const double DT = 1e-7;
    const double PRECISION_CHANGE = 5e-7;
    const int STEPS = 100000;
    scene_t *scene = scene_init();
    body_t *mass = body_init(make_shape(), M1, (rgb_color_t){0, 0, 0});
    scene_add_body(scene, mass);
    body_t *earth = body_init(make_shape(), M_EARTH, (rgb_color_t){0, 0, 0});
    body_set_centroid(earth, (vector_t){100, 100});
    scene_add_body(scene, earth);
    create_newtonian_gravity(scene, G, mass, earth);
    
    for (int i = 0; i < STEPS; i++) {
        vector_t diff = gravity_dist(mass, DT);
        vector_t new_pos = vec_add(body_get_centroid(mass), diff);
        scene_tick(scene, DT);
        assert(vec_isclose(vec_multiply(PRECISION_CHANGE,new_pos), vec_multiply(PRECISION_CHANGE,body_get_centroid(mass))));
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