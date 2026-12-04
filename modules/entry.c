#include "../headers/entry.h"
#include <stdlib.h>
#include "../headers/queue.h"

Entry* initEntries() {
    Entry* entries = calloc(MAX_ENTRIES, sizeof(Entry));
    if (entries == NULL) return NULL;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Direction location = (Direction)i;
        entries[i].location = location;
        entries[i].queue = initQueue(location);
    }
    return entries;
}
