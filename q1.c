#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Dot {
    int type;
    float x, y;
};

struct Line {
    int type;
    float x1, y1, x2, y2;
};

struct Triangle {
    int type;
    float x1, y1, x2, y2, x3, y3;
};

struct Square {
    int type;
    float x, y, side;
};

struct Rectangle {
    int type;
    float x, y, width, height;
};

float dist(float x1, float y1, float x2, float y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;

    switch (type) {
        case 0: {
            struct Dot *d = (struct Dot *)shapePtr;
            if (propertyType == 0) return 0.0;
            if (propertyType == 1) return 0.0;
            return dist(0, 0, d->x, d->y);
        }
        case 1: {
            struct Line *l = (struct Line *)shapePtr;
            if (propertyType == 0) return 0.0;
            if (propertyType == 1) return dist(l->x1, l->y1, l->x2, l->y2);
            return dist(0, 0, l->x1, l->y1);
        }
        case 2: {
            struct Triangle *t = (struct Triangle *)shapePtr;
            if (propertyType == 0) {
                return fabs(t->x1 * (t->y2 - t->y3) + t->x2 * (t->y3 - t->y1) + t->x3 * (t->y1 - t->y2)) / 2.0;
            }
            if (propertyType == 1) {
                float a = dist(t->x1, t->y1, t->x2, t->y2);
                float b = dist(t->x2, t->y2, t->x3, t->y3);
                float c = dist(t->x3, t->y3, t->x1, t->y1);
                return a + b + c;
            }
            return dist(0, 0, t->x1, t->y1);
        }
        case 3: {
            struct Square *s = (struct Square *)shapePtr;
            if (propertyType == 0) return s->side * s->side;
            if (propertyType == 1) return 4 * s->side;
            return dist(0, 0, s->x, s->y);
        }
        case 4: {
            struct Rectangle *r = (struct Rectangle *)shapePtr;
            if (propertyType == 0) return r->width * r->height;
            if (propertyType == 1) return 2 * (r->width + r->height);
            return dist(0, 0, r->x, r->y);
        }
    }
    return 0.0;
}

int main() {
    void *shapes[5];

    struct Dot *d = (struct Dot *)malloc(sizeof(struct Dot));
    d->type = 0; d->x = 3; d->y = 4;
    shapes[0] = d;

    struct Line *l = (struct Line *)malloc(sizeof(struct Line));
    l->type = 1; l->x1 = 1; l->y1 = 1; l->x2 = 4; l->y2 = 5;
    shapes[1] = l;

    struct Triangle *t = (struct Triangle *)malloc(sizeof(struct Triangle));
    t->type = 2; t->x1 = 0; t->y1 = 0; t->x2 = 4; t->y2 = 0; t->x3 = 0; t->y3 = 3;
    shapes[2] = t;

    struct Square *s = (struct Square *)malloc(sizeof(struct Square));
    s->type = 3; s->x = 2; s->y = 2; s->side = 5;
    shapes[3] = s;

    struct Rectangle *r = (struct Rectangle *)malloc(sizeof(struct Rectangle));
    r->type = 4; r->x = 1; r->y = 2; r->width = 4; r->height = 6;
    shapes[4] = r;

    char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    for (int i = 0; i < 5; i++) {
        printf("%s -> Area: %.2f, Perimeter/Length: %.2f, Dist from Origin: %.2f\n",
               names[i],
               calculateProperty(shapes[i], 0),
               calculateProperty(shapes[i], 1),
               calculateProperty(shapes[i], 2));
        free(shapes[i]);
    }

    return 0;
}
