#include "tuple.h"
#include <string.h>
#include <stdlib.h>

#define TESTS 14

void test1();
void test2();
void test3();

void test1() {
    fprintf(stderr, "test 1 ran\n");
    sphere_t s = sphere(0);
    tuple_t n = normal_at(s, point(sqrt(3)/3, sqrt(3)/3, sqrt(3)/3));
    print_tuple(n);
}

void test2() {
    fprintf(stderr, "test 2 ran\n");
    sphere_t s = sphere(0);
    tuple_t n = normal_at(s, point(sqrt(3)/3, sqrt(3)/3, sqrt(3)/3));
    print_tuple(norm(n));
    print_tuple(n);
}


void test3() {
    {
    fprintf(stderr, "test 3 ran\n");
    sphere_t s = sphere(0);
    set_transformations(&s, m_move(0, 1, 0));
    tuple_t n = normal_at(s, point(0, 1.70711, -0.70711));
    print_tuple(n);
    }
    {
    sphere_t s = sphere(0);
    matrix_t* m = m_mult(m_move(1, 0.5, 1), m_rotz(PI / 5));
    set_transformations(&s, m);
    tuple_t n = normal_at(s, point(0, sqrt(2)/2, -sqrt(2)/2));
    print_tuple(n);
    }
}

void run_test(int test_num) {
    switch(test_num) {
        case 1: test1(); break;
        case 2: test2(); break;
        case 3: test3(); break;
        default: fprintf(stderr, "Test %d not found\n", test_num); break;
    }
}

void chapter_6_tests() {
    char input[256];
    fprintf(stderr, "Which test do you want to run?\n");
    for(int i = 0; i < TESTS; i++) {
        fprintf(stderr, "%d", i + 1);
        if(i < TESTS - 1) {
            fprintf(stderr, ", ");
        }
    }
    fprintf(stderr, "\n>");

    while(fgets(input, sizeof(input), stdin)) {
        if(input[0] == '0' && (input[1] == '\n' || input[1] == '\0')) {
            break;
        }

        char *token = strtok(input, " \t\n");
        while(token != NULL) {
            int test_num = atoi(token);
            if(test_num > 0) {
                run_test(test_num);
            }
            token = strtok(NULL, " \t\n");
        }

        fprintf(stderr, "\n>");
    }
}
