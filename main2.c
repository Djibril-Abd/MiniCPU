#include "memory_handler.h"

int main() {
    MemoryHandler *handler = memory_init(100);

    create_segment(handler, "code", 0, 30);
    create_segment(handler, "data", 30, 20);
    create_segment(handler, "stack", 60, 30);

    printf("Suppression du segment 'data'\n");
    remove_segment(handler, "data");
    memory_handler_destroy(handler);

    return 0;
}

