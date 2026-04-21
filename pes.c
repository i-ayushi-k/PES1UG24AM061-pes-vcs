// pes.c — CLI entry point for PES-VCS

#include "pes.h"
#include "index.h"
#include "commit.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

// ─────────────────────────────────────────────
// Create .pes structure
static int cmd_init(void) {
    mkdir(".pes", 0755);
    mkdir(".pes/objects", 0755);
    mkdir(".pes/refs", 0755);
    mkdir(".pes/refs/heads", 0755);

    FILE *f = fopen(".pes/HEAD", "w");
    if (!f) return -1;
    fprintf(f, "ref: refs/heads/main\n");
    fclose(f);

    FILE *ref = fopen(".pes/refs/heads/main", "w");
    if (!ref) return -1;
    fclose(ref);

    printf("Initialized empty PES repository\n");
    return 0;
}

// ─────────────────────────────────────────────
// ADD command
static int cmd_add(int argc, char **argv) {
    Index index;
    index_load(&index);

    for (int i = 0; i < argc; i++) {
        if (index_add(&index, argv[i]) != 0) {
            fprintf(stderr, "Failed to add %s\n", argv[i]);
            return -1;
        }
    }

    if (index_save(&index) != 0) {
        fprintf(stderr, "Failed to save index\n");
        return -1;
    }

    return 0;
}

// ─────────────────────────────────────────────
// STATUS command
static int cmd_status(void) {
    Index index;
    index_load(&index);

    index_status(&index);
    return 0;
}

// ─────────────────────────────────────────────
// COMMIT command
static int cmd_commit(const char *msg) {
    ObjectID id;

    if (commit_create(msg, &id) != 0) {
        fprintf(stderr, "Commit failed\n");
        return -1;
    }

    printf("Committed successfully\n");
    return 0;
}

// ─────────────────────────────────────────────
// MAIN
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: pes <command>\n");
        return 1;
    }

    if (strcmp(argv[1], "init") == 0) {
        return cmd_init();
    }

    if (strcmp(argv[1], "add") == 0) {
        return cmd_add(argc - 2, &argv[2]);
    }

    if (strcmp(argv[1], "status") == 0) {
        return cmd_status();
    }

    if (strcmp(argv[1], "commit") == 0) {
        if (argc < 4 || strcmp(argv[2], "-m") != 0) {
            fprintf(stderr, "Usage: pes commit -m <message>\n");
            return 1;
        }
        return cmd_commit(argv[3]);
    }

    printf("Unknown command: %s\n", argv[1]);
    return 1;
}