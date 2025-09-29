#include "types.h"
#include "user.h"

int main() {
    uint64 c = getcycle();
    uint64 t = gettime();
    uint64 i = getinstret();

    printf("cycle=%d, time=%d, instret=%d\n",
           (int)c, (int)t, (int)i);

    exit(0);
}
