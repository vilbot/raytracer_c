#include "tuple.h"

// c1. Tuples, points, and vectors 

// Prints the values of a tuple_t.
void print_tuple(tuple_t t) {
    printf("tuple(%8.5f, %8.5f, %8.5f, %8.5f)\n", t.x, t.y, t.z, t.w);
}

// Creates a point (w = 1.0).
tuple_t point(double x, double y, double z) {
    tuple_t t = {x, y, z, 1.0};
    return t;
}

// Creates a vector (w = 0.0).
tuple_t vector(double x, double y, double z) {
    tuple_t t = {x, y, z, 0.0};
    return t;
}

// Compares two tuples.
bool is_equal(tuple_t a, tuple_t b) {
    if (fabs(a.x - b.x) < EPSILON && fabs(a.y - b.y) < EPSILON && fabs(a.z - b.z) < EPSILON)
        return true; 
    else 
        return false;
}

// Add (a) and (b) i.e a.x + b.x, a.y + b.y etc.
tuple_t add(tuple_t a, tuple_t b) {
    tuple_t t = {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
    return t;
}

// Subtract (b) from (a) i.e a.x - b.x, a.y - b.y etc.
tuple_t sub(tuple_t a, tuple_t b) {
    tuple_t t = {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
    return t;
}

// Invert all values in a tuple.
tuple_t neg(tuple_t a) {
    tuple_t t = {0 - a.x, 0 - a.y, 0 - a.z, 0 - a.w};
    return t; 
}

// Multiply (a) with (s).
tuple_t mult(tuple_t a, double s) {
    tuple_t t = {a.x * s, a.y * s, a.z * s, a.w * s};
    return t;
}

// Divide (a) with (s).
tuple_t divi(tuple_t a, double s) {
    s = 1.0 / s;
    tuple_t t = {a.x * s, a.y * s, a.z * s, a.w * s};
    return t;
}

// Magnitude: the lenght of a vector.
double mag(tuple_t a) {
    return sqrt(pow(a.x, 2) + pow(a.y, 2) + pow(a.z, 2));
}

// Unit vector/normalized vector: the vector scaled to magnitude == 1.
tuple_t norm(tuple_t a) {
    tuple_t t = {a.x / mag(a), a.y / mag(a), a.z / mag(a), a.w / mag(a)};
    return t;
}

// Scalar/dot product: the angle between two vectors.
double dot(tuple_t a, tuple_t b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;   
}

// Vector/cross product: the vector perpendicular to two vectors.
tuple_t cross(tuple_t a, tuple_t b) {
    tuple_t t = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    return t;
}

// c2. Drawing on a Canvas    

// Prints the RGB-value of a color_t variable.
void print_color(color_t c) {
    printf("r = %f\ng = %f\nb = %f\n", c.r, c.g, c.b);
}

color_t color(tuple_t a) {
    color_t c = {a.x, a.y, a.z};
    return c;
}

color_t add_c(color_t a, color_t b) {
    color_t c = {a.r + b.r, a.g + b.g, a.b + b.b};
    return c;
}

color_t sub_c(color_t a, color_t b) {
    color_t c = {a.r - b.r, a.g - b.g, a.b - b.b};
    return c;
}

color_t mult_c(color_t a, double s) {
    color_t c = {a.r * s, a.g * s, a.b * s};
    return c;
}

color_t hadamard(color_t a, color_t b) {
    color_t c = {a.r * b.r, a.g * b.g, a.b * b.b};
    return c;
}

canvas_t* canvas(int width, int height) {
    canvas_t* c = malloc(sizeof(canvas_t));
    c->width = width;
    c->height = height;
    c->pixels = malloc(width * height * sizeof(color_t));
    return c;
}

int size_canvas(canvas_t* a) {
    return a->width * a->height;
}

bool error_canvas(canvas_t* a) {
    if (a->pixels == NULL) {
        fprintf(stderr, "Error: canvas_t not created\n");
        return true;
    }
    return false;
}

void destroy_pixels(canvas_t* a) {
    free(a->pixels);
}

// Put a color at canvas (a) at pixel (x, y) with the color (b).
void write_pixel(canvas_t* a, int x, int y, color_t b) {
    if (!a || x < 0 || x >= a->width || y < 0 || y >= a->height) {
        return;
    }
    a->pixels[y * a->width + x] = b;
}

// Put a color at canvas (a) at pixel (x, y) with the color (b) and
// (side / 2) pixels in each direction. This creates a larger pixel.
void write_pixel_xl(canvas_t* a, int x, int y, color_t b, int side) {
    if (!a || x < 0 || x >= a->width || y < 0 || y >= a->height) {
        return;
    }
    if(side % 2 != 0) {
        side--;
    }
    int offset = side / 2;
    for(int i = y - offset; i < y + offset; i++) {
        for(int j = x - offset; j < x + offset; j++) {
            write_pixel(a, j, i, b);
        }
    }
}

// Returns the color of a pixel.
color_t pixel_at(canvas_t* a, int x, int y) {
    return a->pixels[y * a->width + x];
}

// Returns the r-value of a pixel.
double r_at(canvas_t* a, int x, int y) {
    return pixel_at(a, x, y).r;
}

// Returns the g-value of a pixel.
double g_at(canvas_t* a, int x, int y) {
    return pixel_at(a, x, y).g;
}

// Returns the b-value of a pixel.
double b_at(canvas_t* a, int x, int y) {
    return pixel_at(a, x, y).b;
}

// Creates a ppm file from a canvas (a).
char* canvas_to_ppm(canvas_t* a) {
    fprintf(stderr, "canvas_to_ppm started\n");
    fprintf(stderr, "Canvas size: %d x %d\n", a->width, a->height);

    int header_size = 50;
    int pixel_data_size = size_canvas(a) * TRIPLET_SIZE; 

    fprintf(stderr, "Calculated sizes - header: %d, pixel_data: %d\n", header_size, pixel_data_size);

    int total_size = header_size + pixel_data_size + 1e6;

    fprintf(stderr, "Total allocation size: %d bytes\n", total_size);

    char* ppm = calloc(total_size, sizeof(char));

    fprintf(stderr, "calloc completed, ppm = %p\n", ppm);

    fprintf(stderr, "About to write header\n");
    int new_size = sprintf(ppm,"P3\n%d %d\n255\n", a->width, a->height); 
    fprintf(stderr, "Header written, new_size = %d\n", new_size);
    
/*  --Dynamic col lenght capped at lenght 70-- */ 
    fprintf(stderr, "Starting pixel loop\n");
    for(int y = 0; y < a->height; y++) {
        if(y % 100 == 0) {
            fprintf(stderr, "Processing row %d\n", y);
        }

        int col_len = 0;
        for(int x = 0; x < a->width; x++) {

            char pixel_str[20];
            int pixel_len = sprintf(pixel_str, "%d %d %d ", d_to_int(r_at(a, x, y)), d_to_int(g_at(a, x, y)), d_to_int(b_at(a, x, y)));

            if (col_len + pixel_len > 70) {
                new_size += sprintf(ppm + new_size, "\n"); 
                col_len = 0;
            }
            new_size += sprintf(ppm + new_size, "%s", pixel_str);
            col_len += pixel_len;
            if (new_size >= total_size - 100) {  // Leave some safety margin
                fprintf(stderr, "APPROACHING BUFFER LIMIT at y=%d, x=%d, new_size=%d\n", y, x, new_size);
            }
        }
        new_size += sprintf(ppm + new_size, "\n"); 
    } 
    fprintf(stderr, "Pixel loop completed\n");
    
    fprintf(stderr, "Final new_size: %d, allocated: %d\n", new_size, total_size);
    fprintf(stderr, "First 100 chars: %.100s\n", ppm);

    if (new_size >= total_size) {
        fprintf(stderr, "BUFFER OVERFLOW! new_size (%d) >= total_size (%d)\n", new_size, total_size);
    }
    ppm[new_size] = '\0';  // Ensure null termination
    fprintf(stderr, "Returning ppm\n");

/*  --Cols are fixed lenght with one triplet per col-- 
    E.g: 255 255 255
         255 255   0
           1   2   3
           r   g   b
*/ 

    // for(int y = 0; y < a->height * a->width; y++) {
    //     int x_pos = y % a->width;
    //     int y_pos = y % a->height;
    //     new_size += sprintf(ppm + new_size, "%3d %3d %3d\n", d_to_int(r_at(a, x_pos, y_pos)), d_to_int(g_at(a, x_pos, y_pos)), d_to_int(b_at(a, x_pos, y_pos)));
    // }

    return ppm; 
}

int d_to_int(double a) {
    if (a > 1.0) a = 1.0;
    if (a < 0.0) a = 0.0;
    return (int)255 * a;
}

bool error_ppm(char* p) {
    if (p[0] == 0) {
        fprintf(stderr, "Error: ppm not created properly\n");
        return true;
    }
    return false;
}

// c3. Matrices

// Creates a matrix object. 
matrix_t* matrix(int rows, int cols, double* grid) {
    matrix_t* m = malloc(sizeof(matrix_t));
    m->rows = rows;
    m->cols = cols;
    m->grid = calloc(rows * cols, sizeof(double));
    memcpy(m->grid, grid, rows * cols * sizeof(double));
    return m;
}

// Prints all matrix elements in a nice way.
void print_matrix(matrix_t* a) {
    for(int y = 0; y < a->rows; y++) {
        for(int x = 0; x < a->cols; x++) {
            printf("%8.5f | ", e_at(a, y, x));
        }
        printf("\n");
    }
}

// Returns the value of element at position (row, col) in matrix (a).
double e_at(matrix_t* a, int row, int col) {
    return a->grid[row * a->cols + col];
}

// Returns a reference to the element at position (row, col) in matrix (a).
// Useful for manipulating specific elements.
double* pe_at(matrix_t* a, int row, int col) {
    return &a->grid[row * a->cols + col];
}

// Returns 0 if matrices are identical and 1 if not. Returns -1 if matrices are not the same size.  
int m_cmp(matrix_t* a, matrix_t* b) {
    if(a->cols != b->cols || a->rows != b->rows) {
        fprintf(stderr, "Error: matrices being compared are not of the same size\n");
        return -1;
    } 

    for(int i = 0; i < a->rows * a->cols; i++) {
        if(a->grid[i] != b->grid[i]) {
            return 1;
        }
    }
    return 0;
}

// Multiplies two 4x4 matrices and returns the result as a new matrix_t * variable. Returns NULL if a matrix isn't 4x4.
matrix_t* m_mult(matrix_t* a, matrix_t* b) {
    if(a->rows != 4 || a->cols != 4 || b->rows != 4 || b->cols != 4) {
        printf("Matrix has to be 4x4!\n");
        return NULL;
    }
    double grid[16] = {0};
    matrix_t* m = matrix(4, 4, grid); 

    for(int i = 0; i < 16; i++) {
        int row = i / 4;
        int col = i % 4;

        m->grid[i] = e_at(a, row, 0) * e_at(b, 0, col) +
                     e_at(a, row, 1) * e_at(b, 1, col) +
                     e_at(a, row, 2) * e_at(b, 2, col) +
                     e_at(a, row, 3) * e_at(b, 3, col);
    }
    return m;
}

// Multiplies a 4x4 matrix with a 4x1 tuple and returns the result as a new tuple_t variable.
tuple_t m_tup_mult(matrix_t* a, tuple_t b) {
    tuple_t t;
    double* tarr = &t.x;

    for(int i = 0; i < 4; i++) {
        tarr[i] = e_at(a, i, 0) * b.x +
                  e_at(a, i, 1) * b.y +
                  e_at(a, i, 2) * b.z +
                  e_at(a, i, 3) * b.w;
    }
    return t;
}

// Returns a 4x4 identity matrix as a new matrix_t * variable.
matrix_t* m_id() {
    double id[16] = {1.0, 0.0, 0.0, 0.0,
                     0.0, 1.0, 0.0, 0.0,
                     0.0, 0.0, 1.0, 0.0,
                     0.0, 0.0, 0.0, 1.0}; 
    matrix_t* m = matrix(4, 4, id);
    return m;
}

// Transposes a matrix and returns the result as a new matrix_t * variable.
matrix_t* m_t(matrix_t* a) {
    matrix_t* m = matrix(a->cols, a->rows, a->grid);
    
    for(int i = 0; i < a->rows * a->cols; i++) {
        int row = i / a->cols;
        int col = i % a->cols;
        
        *pe_at(m, col, row) = e_at(a, row, col);
    }
    return m;
}

// Returns the determinant of a matrix. 
double m_det(matrix_t* a) {
    if(a->rows == 2 && a->cols == 2) {
        return a->grid[0] * a->grid[3] - a->grid[1] * a->grid[2];
    }
    else {
        double det = 0;
        for(int i = 0; i < a->rows; i++) {
            det += e_at(a, 0, i % a->cols) * m_cof(a, 0, i % a->cols); 
        }
        return det;
    }
}

// Returns a submatrix of (a) as a new matrix_t * variable.
// (row) and (col) specify which row and col to remove.
matrix_t* submatrix(matrix_t* a, int row, int col) {
    int rows = a->rows - 1;
    int cols = a->cols - 1;
    double* grid = calloc(rows * cols, sizeof(double));
    
    matrix_t* m = matrix(rows, cols, grid);

    for(int y = 0, ym = 0; y < a->rows; y++, ym++) {
        if(y == row) {
            ym--;
            continue;
        }
        for(int x = 0, xm = 0; x < a->cols; x++, xm++) {
            if(x == col) {
                xm--;
                continue;
            }
            *pe_at(m, ym, xm) = e_at(a, y, x);
        }
    }
    return m;
}

// Returns the determinant of a submatrix specified by (row) and (col).
double m_minor(matrix_t* a, int row, int col) {
    return m_det(submatrix(a, row, col));
}

// Returns a negated determinant of a submatrix specified by (row) and (col) if (row) + (col) is odd and a non-negated if (row) + (col) is even.
double m_cof(matrix_t* a, int row, int col) {
    if((row + col) % 2) {
        return -m_det(submatrix(a, row, col));
    }  
    return m_det(submatrix(a, row, col));
}

// Returns false if determinant of matrix (a) is 0 (i.e not invertible), else returns true.
bool is_invertible(matrix_t* a) {
    if(m_det(a) == 0) {
        return false;
    }
    else return true;
}

// Inverts a matrix and returns it as a new matrix_t * variable.
matrix_t* m_inv(matrix_t* a) {
    if(!is_invertible(a)) {
        printf("Matrix not invertible!\n");
    }

    matrix_t* m = matrix(a->rows, a->cols, a->grid);
    
    for(int i = 0; i < a->rows * a->cols; i++) {
        int row = i / a->cols;
        int col = i % a->cols;
        double cof = m_cof(a, row, col);
        *pe_at(m, col, row) = cof / m_det(a);
    }
    return m;
}

// c4. Transformations

// Returns a 4x4 translation matrix as a new matrix_t * variable.
// Translation means moving. Moves every point the same distance
// in (x, y, z) direction.
matrix_t* m_move(double x, double y, double z) {
    matrix_t* m = m_id(); 
    m->grid[3]  = x;
    m->grid[7]  = y;
    m->grid[11] = z;
    return m;
}

// Returns a 4x4 scaled matrix as a new matrix_t * variable.
// Scaled means larger or smaller. Scales matrix by (x, y, z).
matrix_t* m_scale(double x, double y, double z) {
    matrix_t* m = m_id();
    m->grid[0]  = x;
    m->grid[5]  = y;
    m->grid[10] = z;
    return m;
}

// For x-axis rotation.
// Returns a 4x4 rotation matrix as a new matrix_t * variable.
// Usage: Multiply the returned matrix with a tuple to rotate it (rad) 
// radians around the x-axis.
matrix_t* m_rotx(double r) {
    matrix_t* m = m_id();
    *pe_at(m, 1, 1) =  cos(r); 
    *pe_at(m, 1, 2) = -sin(r);
    *pe_at(m, 2, 1) =  sin(r);
    *pe_at(m, 2, 2) =  cos(r);
    return m;
}

// For y-axis rotation.
// Returns a 4x4 rotation matrix as a new matrix_t * variable.
// Usage: Multiply the returned matrix with a tuple to rotate it (rad) 
// radians around the y-axis.
matrix_t* m_roty(double r) {
    matrix_t* m = m_id();
    *pe_at(m, 0, 0) =  cos(r); 
    *pe_at(m, 0, 2) =  sin(r);
    *pe_at(m, 2, 0) = -sin(r);
    *pe_at(m, 2, 2) =  cos(r);
    return m;
}

// For z-axis rotation.
// Returns a 4x4 rotation matrix as a new matrix_t * variable.
// Usage: Multiply the returned matrix with a tuple to rotate it (rad) 
// radians around the z-axis.
matrix_t* m_rotz(double r) {
    matrix_t* m = m_id();
    *pe_at(m, 0, 0) =  cos(r); 
    *pe_at(m, 0, 1) = -sin(r);
    *pe_at(m, 1, 0) =  sin(r);
    *pe_at(m, 1, 1) =  cos(r);
    return m;
}

// Returns a 4x4 shearing matrix as a new matrix_t * variable.
// Usage: Multiply the returned matrix with a tuple to change the
// tuple's position relative to the arguments used to call m_skew.
// E.g: "m_tup_mult(m_skew(2.0, 0.0, 0.0, 0.0, 0.0, 0.0), point(2.0, 3.0, 4.0))"
// will skew the point's x-coordinate 2.0 in proportion to y.
matrix_t* m_skew(double xy, double xz, double yx, double yz, double zx, double zy) {
    matrix_t* m = m_id();
    *pe_at(m, 0, 1) =  xy; 
    *pe_at(m, 0, 2) =  xz;
    *pe_at(m, 1, 0) =  yx;
    *pe_at(m, 1, 2) =  yz;
    *pe_at(m, 2, 0) =  zx;
    *pe_at(m, 2, 1) =  zy;
    return m;
}

// c5. Ray-Sphere Intersections

// Returns a ray_t variable.
ray_t ray(tuple_t origin, tuple_t direction) {
    ray_t r = {origin, direction};
    return r;
}

void print_ray(ray_t a) {
    printf("Origin(%8.5f, %8.5f, %8.5f)\n", a.origin.x, a.origin.y, a.origin.z);
    printf("Direction(%8.5f, %8.5f, %8.5f)\n", a.direction.x, a.direction.y, a.direction.z);
}

// Returns the point at distance (b) from the ray's origin.
tuple_t r_pos(ray_t r, double d) {
    return add(r.origin, (mult(r.direction, d)));
}

// Returns a sphere_t variable.
sphere_t sphere(int id) {
    sphere_t s;
    s.id = id;
    s.position = point(0.0, 0.0, 0.0);
    s.transformation = m_id();
    return s;
}

// Returns the points where a ray (r) intersects a sphere.
intersections_t r_intersect(sphere_t s, ray_t r) {
    ray_t ray = r_transform(r, m_inv(s.transformation));
    intersections_t ins = {0};
    tuple_t v = sub(ray.origin, point(0.0, 0.0, 0.0));
    double a = dot(ray.direction, ray.direction);
    double b = dot(ray.direction, v) * 2.0;
    double c = dot(v, v) - 1;
    double disc = pow(b, 2) - (4 * a * c);

    if(disc < 0) {
        return ins;
    }
    
    ins.count = 2;
    ins.points = malloc(2 * sizeof(intersection_t));
    ins.points[0].point = (-b - sqrt(disc)) / (2 * a);
    ins.points[1].point = (-b + sqrt(disc)) / (2 * a);
    ins.points[0].object = s;
    ins.points[1].object = s;
    return ins;
}

// Returns an intersection_t variable.
// An intersection is the point (s) at which some object
// (for now only a sphere (s)) is intersected.
intersection_t r_intersection(double p, sphere_t s) {
    intersection_t in;
    in.point = p;
    in.object = s;
    return in;
}

// Returns an intersections_t variable.
// IntersectionS is a list of where a ray hits and where it goes
// out of an object.
intersections_t r_intersections(intersection_t a, intersection_t b) {
    intersections_t ins;
    ins.count = 2;
    ins.points = malloc(2 * sizeof(intersection_t));
    ins.points[0] = a;
    ins.points[1] = b;
    return ins;
}

// Returns the point (p) where a ray first hits some
// object (for now only a sphere(s)).
intersection_t r_hit(intersections_t a) {
    intersection_t result;
    result.point = -0.0;  // Indicates "not found"
    bool found = false;
    
    for(int i = 0; i < a.count; i++) {
        if(a.points[i].point >= 0.0) {  // Non-negative
            if(!found || a.points[i].point < result.point) {
                result = a.points[i];  // Store the whole intersection
                found = true;
            }
        }
    }
    return result;
}

ray_t r_transform(ray_t r, matrix_t* m) {
    ray_t ray;
    ray.origin = m_tup_mult(m, r.origin);
    ray.direction = m_tup_mult(m, r.direction);
    return ray;
}

void set_transformations(sphere_t* s, matrix_t* m) {
    s->transformation = m;  
}

// c6. Light and Shading

tuple_t normal_at(sphere_t s, tuple_t p) {
    return norm(sub(p, point(0, 0, 0))); 
}
