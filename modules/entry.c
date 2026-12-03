#include "../headers/entry.h"
#include <stdlib.h>
#include "../headers/queue.h"

Entry* initEntries() {
    Entry* entries = malloc(sizeof(Entry) * MAX_ENTRIES);
    if (entries == NULL) return NULL;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Direction location = (Direction)i;
        entries[i].location = location;
        entries[i].queue = initQueue(location);
    }
    return entries;
}
