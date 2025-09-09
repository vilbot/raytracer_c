#include "tuple.h"
#include "ch6.c"

canvas_t* create_canvas(int width, int height);
void print_ppm(canvas_t *cnvs);
void c5challenge();
void c5tests(int part);

void c5challenge() {
    // c5tests(14);
    int canvas_size = 100;
    canvas_t* canvas = create_canvas(canvas_size, canvas_size);
    color_t c = color(point(1, 0, 0));
    sphere_t s = sphere(0); 
    ray_t r = ray(point(0, 0, -5), vector(0, 1, 0));

    double wall_z = 10;
    double wall_size = 7.0;
    double pixel_size = wall_size / canvas_size;
    double half = wall_size / 2;

    // s.transformation = m_move(1.1, -1.1, 0);
    // s.transformation = m_scale(0.5, 1, 1);
    // s.transformation = m_mult(m_rotz(PI / 8), m_scale(0.5, 1, 1));
    s.transformation = m_mult(m_skew(1, 0, 0, 0, 0, 0), m_scale(1, 1, 1));

    for(int y = 0; y < canvas_size; y++) {
        double world_y = half - pixel_size * y;
        for(int x = 0; x < canvas_size; x++) {
            double world_x = -half + pixel_size * x;
            tuple_t position = point(world_x, world_y, wall_z);
            ray_t r2 = ray(r.origin, norm(sub(position, r.origin)));
            intersections_t xs = r_intersect(s, r2);

            if(r_hit(xs).point != -0.0) {
                write_pixel(canvas, x, y, c);
            }
        }
    }
    print_ppm(canvas);
}

void c5tests(int part) {
    switch(part) {

    // case 3: {
    // // Given
    // ray_t r = ray(point(0.0, 0.0, -5.0), vector(0.0, 0.0, 1.0));
    // sphere_t s = sphere(0);
    //
    // // When 
    // tvals_t xs = r_intersect(s, r);
    // // Then
    // printf("xs.count: %d\n", xs.count);
    // printf("xs.point[0]: %.1f\nxs.point[1]: %.1f\n", xs.point[0], xs.point[1]);
    // } break;
    //
    // case 4: {
    // // Given
    // ray_t r = ray(point(0.0, 1.0, -5.0), vector(0.0, 0.0, 1.0));
    // sphere_t s = sphere(0);
    //
    // // When 
    // tvals_t xs = r_intersect(s, r);
    // // Then
    // printf("xs.count: %d\n", xs.count);
    // printf("xs.point[0]: %.1f\nxs.point[1]: %.1f\n", xs.point[0], xs.point[1]);
    // } break;
    //
    // case 5: {
    // // Given
    // ray_t r = ray(point(0.0, 2.0, -5.0), vector(0.0, 0.0, 1.0));
    // sphere_t s = sphere(0);
    //
    // // When 
    // tvals_t xs = r_intersect(s, r);
    // // Then
    // printf("xs.count: %d\n", xs.count);
    // printf("xs.point[0]: %.1f\nxs.point[1]: %.1f\n", xs.point[0], xs.point[1]);
    // } break;
    //
    // case 6: {
    // // Given
    // ray_t r = ray(point(0.0, 0.0, 0.0), vector(0.0, 0.0, 1.0));
    // sphere_t s = sphere(0);
    //
    // // When 
    // tvals_t xs = r_intersect(s, r);
    // // Then
    // printf("xs.count: %d\n", xs.count);
    // printf("xs.point[0]: %.1f\nxs.point[1]: %.1f\n", xs.point[0], xs.point[1]);
    // } break;
    //
    // case 7: {
    // // Given
    // ray_t r = ray(point(0.0, 0.0, 5.0), vector(0.0, 0.0, 1.0));
    // sphere_t s = sphere(0);
    //
    // // When 
    // tvals_t xs = r_intersect(s, r);
    // // Then
    // printf("xs.count: %d\n", xs.count);
    // printf("xs.point[0]: %.1f\nxs.point[1]: %.1f\n", xs.point[0], xs.point[1]);
    // } break;

    case 8: {
    // Given
    sphere_t s = sphere(0);

    // When 
    intersection_t i = r_intersection(3.5, s);
    // Then
    printf("%.1f\n", i.point);
    print_tuple(i.object.position);
    } break;

    case 9: {
    // Given
    sphere_t s = sphere(0);
    intersection_t i1 = r_intersection(1, s);
    intersection_t i2 = r_intersection(2, s);

    // When
    intersections_t xs = r_intersections(i1, i2);
    // Then
    printf("xs.count: %d\n", xs.count);
    printf("xs.point[0]: %.1f\nxs.point[1]: %.1f\n", xs.points[0].point, xs.points[1].point);
    
    } break;

    case 10: {
    // Given
    ray_t r = ray(point(0.0, 0.0, -5.0), vector(0.0, 0.0, 1.0));
    sphere_t s = sphere(0);

    // When
    intersections_t xs = r_intersect(s, r);
    fprintf(stderr, "Test 10\n\n");
    // Then
    printf("xs.count: %d\n", xs.count);
    print_tuple(xs.points[0].object.position);
    print_tuple(xs.points[1].object.position);
    } break;

    case 11: {
    {
    printf("11.1\n");
    // Given
    sphere_t s = sphere(0);
    intersection_t i1 = r_intersection(1.0, s);
    intersection_t i2 = r_intersection(2.0, s);
    intersections_t xs = r_intersections(i2, i1);
    
    // When
    intersection_t i = r_hit(xs);
    // Then
    printf("i1: %.1f\nfirst r_hit: %.1f\n", i1.point, i.point);
    }
    {
    printf("\n11.2\n");
    // Given
    sphere_t s = sphere(0);
    intersection_t i1 = r_intersection(-1.0, s);
    intersection_t i2 = r_intersection(1.0, s);
    intersections_t xs = r_intersections(i2, i1);

    // When
    intersection_t i = r_hit(xs);
    // Then
    printf("i2: %.1f\nfirst r_hit: %.1f\n", i2.point, i.point);
    }
    {
    printf("\n11.3\n");
    // Given
    sphere_t s = sphere(0);
    intersection_t i1 = r_intersection(-2.0, s);
    intersection_t i2 = r_intersection(-1.0, s);
    intersections_t xs = r_intersections(i2, i1);
    
    // When
    intersection_t i = r_hit(xs);
    // Then
    printf("i2: %.1f\nfirst r_hit: %.1f\n", i2.point, i.point);
    }
    {
    printf("\n11.4\n");
    // Given
    sphere_t s = sphere(0);
    intersection_t i1 = r_intersection(5, s);
    intersection_t i2 = r_intersection(7, s);
    intersection_t i3 = r_intersection(-3, s);
    intersection_t i4 = r_intersection(2, s);
    intersections_t xs = r_intersections(r_hit(r_intersections(i1, i2)), r_hit(r_intersections(i3, i4)));

    // When
    intersection_t i = r_hit(xs);
    // Then
    printf("i4: %.1f\nfirst r_hit: %.1f\n", i4.point, i.point);
    }
    } break;

    case 12: {
    {
    // Given
    ray_t r = ray(point(1, 2, 3), vector(0, 1, 0));
    matrix_t* m = m_move(3, 4, 5);

    // When
    ray_t r2 = r_transform(r, m);
    // Then
    print_tuple(r2.origin);
    print_tuple(r2.direction);
    }
    {
    // Given
    ray_t r = ray(point(1, 2, 3), vector(0, 1, 0));
    matrix_t* m = m_scale(2, 3, 4);

    // When
    ray_t r2 = r_transform(r, m);
    // Then
    print_tuple(r2.origin);
    print_tuple(r2.direction);
    }
    } break;

    case 13: {
    // Given
    sphere_t s = sphere(0); 
    matrix_t* t = m_move(2, 3, 4);
    set_transformations(&s, t);
    // print_matrix(s.transformation);
    print_matrix(m_move(2, 3, 4));
        
    } break;

    case 14: {
    // Given
    ray_t r = ray(point(0, 0, -5), vector(0, 0, 1));
    sphere_t s = sphere(0);

    // When 
    set_transformations(&s, m_move(2, 2, 2));
    intersections_t xs = r_intersect(s, r);
    printf("%d\n%.1f, %.1f\n", xs.count, xs.points[0].point, xs.points[1].point);
    }
    default: return;
    }
}

canvas_t* create_canvas(int width, int height) {
    canvas_t* cnvs = canvas(width, height);
    if(error_canvas(cnvs)) {
        fprintf(stderr, "Error: Canvas could not be created\n");
        return cnvs;
    }
    return cnvs;
}

void print_ppm(canvas_t* cnvs) {
    fprintf(stderr, "print_ppm started\n");
    char* ppm = canvas_to_ppm(cnvs);
    fprintf(stderr, "canvas_to_ppm returned: %p\n", ppm);
    
    if (ppm == NULL) {
        fprintf(stderr, "canvas_to_ppm returned NULL\n");
        return;
    }
    if(error_ppm(ppm)) {
        fprintf(stderr, "error_ppm check failed\n");
        return;
    }
    fprintf(stderr, "About to printf, string length: %zu\n", strlen(ppm));
    printf("%s\n", ppm);
    fprintf(stderr, "printf completed\n");
    free(ppm);
}
