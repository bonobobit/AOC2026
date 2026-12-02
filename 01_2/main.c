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
    // assign mins
    TCrate *min_1 = NULL;
    TCrate *min_2 = NULL;
    TCrate *min_3 = NULL;
    for (int i = 0; i < uniques; i++) {
        if (min_1 == NULL || crate[i].count < min_1->count) {
            min_3 = min_2;
            min_2 = min_1;
            min_1 = &crate[i];
        } else if (min_2 == NULL || crate[i].count < min_2->count) {
            min_3 = min_2;
            min_2 = &crate[i];
        } else if (min_3 == NULL || crate[i].count < min_3->count) {
            min_3 = &crate[i];
        }
    }

    printf("Uniques read: %d\n", uniques);
    if (uniques >= 3) {
        printf("Result: %lld\n", (long long)min_1->id * min_2->id * min_3->id);
    }
}
