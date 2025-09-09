#ifndef TUPLES_H
#define TUPLES_H

#include <stdio.h> 
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define EPSILON 0.00001
#define TRIPLET_SIZE 12
#define PI 3.14159265358979323846

#define MATRIX(rows, cols, ...) \
    matrix(rows, cols, (double[]){__VA_ARGS__})

/*
    --TO-DO main--
    Lägg till tup_-prefix innan alla tuple funktioner
    och col_ framför color functioner
    return-typ är bra prefix! 
    Funktioner borde heta prefix_add, _mult, etc
    tup_
    col_
    at_
    m_
    
    Lägg till descriptions på alla funktioner

    
    --NOTES--
    Bra funktioner att ha:
        index() 
        Vet var i en array man är givet int row, col 
        Brukar se ut såhär:
        row * a->cols + col
    Är dock inte detta nästan exakt e_et() dock?
    Jag kanske behöver en e_at för canvaser?
    Undersök var jag faktiskt behöver index()
*/

// Types
typedef struct {
    double x;
    double y;
    double z;
    double w;
} tuple_t;

typedef struct {
    double r;
    double g;
    double b;
} color_t;

typedef struct {
    int width;
    int height;
    color_t* pixels;
} canvas_t;

typedef struct {
    int rows;
    int cols;
    double* grid;
} matrix_t;

typedef struct {
    tuple_t origin;
    tuple_t direction;
} ray_t;

typedef struct {
    int id;
    tuple_t position;
    matrix_t* transformation;
} sphere_t;

// Rename point to t for t-value.
// Variables of this type should be named something like "hit", "tvalues"
// to indicate that there's an array.
// 
// I think I can remove this type.
typedef struct {
    int count;
    double point[2];
} tvals_t;

// Rename point to t for t-value. Same as above.
typedef struct {
    double point;
    sphere_t object;
} intersection_t;

// TODO 
// * free intersection_t* points
//   everywhere there's a intersections_t, there's also a intersection_t that needs to be freed
typedef struct {
    int count;
    intersection_t* points;
} intersections_t;

/* #########################################
*  #    c1. Tuples, points, and vectors    #
*  #########################################
*
*  TODO
*  * Add prefix t_ to all functions.
*/ 
void print_tuple(tuple_t t);
tuple_t point(double x, double y, double z);
tuple_t vector(double x, double y, double z);
bool is_equal(tuple_t a, tuple_t b);
tuple_t add(tuple_t a, tuple_t b);
tuple_t sub(tuple_t a, tuple_t b);
tuple_t neg(tuple_t a);
tuple_t mult(tuple_t a, double s);
tuple_t divi(tuple_t a, double s);
double mag(tuple_t a);
tuple_t norm(tuple_t a);
double dot(tuple_t a, tuple_t b);
tuple_t cross(tuple_t a, tuple_t b);


/* #################################
*  #    c2. Drawing on a Canvas    #
*  #################################
*
*    TO-DO
*    * Create canvas cleanup function
*    * Add prefix c_ to color functions
*      and change x_at to at_x
*    * Add fitting prefix to canvas functions
*    * Do I have r_at and g_at forward declared?
*/ 
void print_color(color_t c);
color_t color(tuple_t a);
color_t add_c(color_t a, color_t b);
color_t sub_c(color_t a, color_t b);
color_t mult_c(color_t a, double s);
color_t hadamard(color_t a, color_t b);
canvas_t* canvas(int width, int height);
int size_canvas(canvas_t* a);
bool error_canvas(canvas_t* a);
void destroy_pixels(canvas_t* c);
void write_pixel(canvas_t* a, int x, int y, color_t b);
void write_pixel_xl(canvas_t* a, int x, int y, color_t b, int side);
color_t pixel_at(canvas_t* a, int x, int y);
double r_at(canvas_t* a, int x, int y);
double g_at(canvas_t* a, int x, int y);
double b_at(canvas_t* a, int x, int y);
char* canvas_to_ppm(canvas_t* a);
int d_to_int(double a);
bool error_ppm(char* p);

/* ######################
*  #    c3. Matrices    # 
*  ######################
*
*    TODO 
*    * Create matrix cleanup function
*    * Change x_at to at_x, OR, m_at for this and t_at for tuples and c_at for colors
*    * Add m_ to all functions related to matrices
*/
matrix_t* matrix(int rows, int cols, double* grid);
void print_matrix(matrix_t* a);
double e_at(matrix_t* a, int row, int col);
double* pe_at(matrix_t* a, int row, int col);
int m_cmp(matrix_t* a, matrix_t* b);
matrix_t* m_mult(matrix_t* a, matrix_t* b);
tuple_t m_tup_mult(matrix_t* a, tuple_t b);
matrix_t* m_id();
matrix_t* m_t(matrix_t* a);
double m_det(matrix_t* a);
matrix_t* submatrix(matrix_t* a, int row, int col);
double m_minor(matrix_t* a, int row, int col);
double m_cof(matrix_t* a, int row, int col);
bool is_invertible(matrix_t* a);
matrix_t* m_inv(matrix_t* a);


/* #############################
*  #    c4. Transformations    #
*  #############################
*/
matrix_t* m_move(double x, double y, double z);
matrix_t* m_scale(double x, double y, double z);
matrix_t* m_rotx(double r);
matrix_t* m_roty(double r);
matrix_t* m_rotz(double r);
matrix_t* m_skew(double xy, double xz, double yx, double yz, double zx, double zy);


/* ######################################
*  #    c5. Ray-Sphere Intersections    # 
*  ######################################
*/
ray_t ray(tuple_t origin, tuple_t direction); 
void print_ray(ray_t r);
tuple_t r_pos(ray_t a, double d);
sphere_t sphere(int id);
intersections_t r_intersect(sphere_t s, ray_t r);
intersection_t r_intersection(double p, sphere_t s);
intersections_t r_intersections(intersection_t a, intersection_t b);
intersection_t r_hit(intersections_t a);
ray_t r_transform(ray_t r, matrix_t* m);
void set_transformations(sphere_t* s, matrix_t* m);


/* ###################################
 * #    c6. Lighting and Shading     #
 * ###################################
 */
tuple_t normal_at(sphere_t s, tuple_t p);

#endif 
