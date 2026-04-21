#include "index.h"
#include "pes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// ─────────────────────────────────────────────
// Find entry
IndexEntry* index_find(Index *index, const char *path) {
    for (int i = 0; i < index->count; i++) {
        if (strcmp(index->entries[i].path, path) == 0)
            return &index->entries[i];
    }
    return NULL;
}

// ─────────────────────────────────────────────
// Load index
int index_load(Index *index) {
    FILE *f = fopen(".pes/index", "rb");

    if (!f) {
        index->count = 0;
        return 0;
    }

    fread(&index->count, sizeof(int), 1, f);
    fread(index->entries, sizeof(IndexEntry), index->count, f);

    fclose(f);
    return 0;
}
// ─────────────────────────────────────────────
// Save index
int index_save(const Index *index) {
    mkdir(".pes", 0755);

    FILE *f = fopen(".pes/index", "wb");
    if (!f) return -1;

    fwrite(&index->count, sizeof(int), 1, f);
    fwrite(index->entries, sizeof(IndexEntry), index->count, f);

    fclose(f);
    return 0;
}

// ─────────────────────────────────────────────
// Add file
int index_add(Index *index, const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;

    struct stat st;
    stat(path, &st);

    char *buf = malloc(st.st_size);
    fread(buf, 1, st.st_size, f);
    fclose(f);

    ObjectID id;
    object_write(OBJ_BLOB, buf, st.st_size, &id);

    free(buf);

    IndexEntry *e = &index->entries[index->count++];

    e->mode = 100644;
    e->hash = id;
    e->mtime_sec = st.st_mtime;
    e->size = st.st_size;
    strncpy(e->path, path, 512);

    return index_save(index);
}

// ─────────────────────────────────────────────
// Remove file
int index_remove(Index *index, const char *path) {
    for (int i = 0; i < index->count; i++) {
        if (strcmp(index->entries[i].path, path) == 0) {
            for (int j = i; j < index->count - 1; j++) {
                index->entries[j] = index->entries[j + 1];
            }
            index->count--;
            return 0;
        }
    }
    return -1;
}

// ─────────────────────────────────────────────
// Status (minimal stub)
int index_status(const Index *index) {
    printf("Staged changes:\n");
    for (int i = 0; i < index->count; i++) {
        printf("  staged: %s\n", index->entries[i].path);
    }

    printf("\nUnstaged changes:\n(nothing implemented)\n");
    printf("\nUntracked files:\n(nothing implemented)\n");

    return 0;
}