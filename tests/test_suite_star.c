#include "list.h"
#include "test_util.h"
#include "star.h"
#include <assert.h>
#include <stdlib.h>

void test_get_set_velocity() {
    // sets and gets the velocity and checks to see it changed
    const size_t num_points = 3;
    vector_t start_point = {.x = 0, .y = 100};

    star_t *star = star_init(num_points, start_point);
    vector_t expected = {.x = 600, .y = 0};
    assert(vec_equal(expected, star_get_velocity(star)));

    vector_t new_vel = {.x = 90, .y = 50};
    star_set_velocity(star, new_vel);
    assert(vec_equal(new_vel, star_get_velocity(star)));

    star_free(star);
}

void test_star_points() {
    // initializes the star and checks to see the generated star has the right number of points
    const size_t num_points = 3;
    vector_t start_point = {.x = 0, .y = 100};
    
    star_t *star = star_init(num_points, start_point);

    assert(list_size(star_get_points(star)) == num_points * 2);

    star_free(star);
}

int main(int argc, char *argv[]) {
    // Run all tests if there are no command-line arguments
    bool all_tests = argc == 1;
    // Read test name from file
    char testname[100];
    if (!all_tests) {
        read_testname(argv[1], testname, sizeof(testname));
    }

    DO_TEST(test_get_set_velocity)
    DO_TEST(test_star_points)

    puts("star_test PASS");
}