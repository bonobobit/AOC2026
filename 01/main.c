#include <stdio.h>
#include <stdlib.h>

# define MAX_IDS 1000

typedef struct Crate {
    long id;
    int count;
} TCrate;

int main(void) {
    char line[34];
    TCrate crate[MAX_IDS] = {0};
    int uniques = 0;
    /* to correctly insert input:
     * paste input into terminal,
     * then press enter to put a \n
     * after the last number,
     * then press ctrl+D to insert EOF
     */
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *endptr;
        long num = strtol(line, &endptr, 10);

        // skip empty lines
        if (endptr == line) {
            continue;
        }

        int found = 0;
        for (int i = 0; i < uniques; i++) {
            if (crate[i].id == num) {
                crate[i].count++;
                found = 1;
                break;
            }
        }
        if (!found && uniques < MAX_IDS) {
            crate[uniques].id = num;
            crate[uniques].count = 1;
            uniques++;
        }
    }

    // after taking all inputs
    // assign maxes
    TCrate *max_1 = NULL;
    TCrate *max_2 = NULL;
    TCrate *max_3 = NULL;
    for (int i = 0; i < uniques; i++) {
        if (max_1 == NULL || crate[i].count > max_1->count) {
            max_3 = max_2;
            max_2 = max_1;
            max_1 = &crate[i];
        } else if (max_2 == NULL || crate[i].count > max_2->count) {
            max_3 = max_2;
            max_2 = &crate[i];
        } else if (max_3 == NULL || crate[i].count > max_3->count) {
            max_3 = &crate[i];
        }
    }

    printf("Uniques read: %d\n", uniques);
    if (uniques >= 3) {
        printf("Result: %lld\n", (long long)max_1->id * max_2->id * max_3->id);
    }
}
