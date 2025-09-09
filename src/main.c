#include "tuple.h"
#include <stdbool.h>

void settings(int* w, int* h);
void manual_dimensions(int* w, int* h);

int main(void) {
        printf("The Ray Tracer Challenge\n");
        int width = 100;
        int heigth = 100;
        settings(&width, &heigth);
        printf("Canvas size:\n%dx%d px\n", width, heigth);
}

void settings(int* w, int* h) {
        char input = 0;
        printf("Use default settings? (y/n): ");
        scanf_s(" %c", &input);

        if(input == 'y')
                return;

        manual_dimensions(w, h);
}

void manual_dimensions(int* w, int* h) {
        char confirmed = 0;
        do {
                printf("Enter canvas heigth: ");
                scanf_s("%d", h);
                printf("Confirm %d px (y/n): ", *h);
                scanf_s(" %c", &confirmed);
        } while(confirmed != 'y');
        confirmed = 0;
        do {
                printf("Enter canvas width: ");
                scanf_s("%d", w);
                printf("Confirm %d px (y/n): ", *w);
                scanf_s(" %c", &confirmed);
        } while(confirmed != 'y');
}
