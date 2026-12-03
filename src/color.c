#include <stdlib.h>
#include <time.h>

#include "color.h"

Vec3 random_color(void) {
    return (Vec3){
        rand() / (float)RAND_MAX,
        rand() / (float)RAND_MAX,
        rand() / (float)RAND_MAX,
    };
}