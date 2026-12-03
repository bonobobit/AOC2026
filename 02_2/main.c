#include <stdio.h>
#include <string.h>
# define PSIZE 1000

int main(void) {
    char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    long long distance = 0;
    int position = 0;
    char program[PSIZE] = {};
    char next = 'x';
    char tmp = 'x';
    int i = 0;
    int used = 0;

    // take all input
    printf(">> ");
    for (i=0; i < PSIZE; i++) {
        if ((next = fgetc(stdin)) != '\n') {
            program[i] = next;
            used++;
        } else {
            break;
        }
    }
    printf("input: %d characters\n"
           "input program: \n", used);
    for (i=0; i < used; i++) {
        printf("%c", program[i]);
    }
    puts("");

    // sort program
    for (i = 0; i < used-1; i++) {
        // look for best letter
        //debug: printf("i=%d\n", i);
        int found = 0;
        for (int l=6; l >= 0; l--) { // loop letters from best to worst
            //debug: printf("\tl=%d\n", l);
            // what's the best letter?
            // the same of position, then the one on its left, etc.
            for (int j = i; j < used; j++) { // look for letter among remaining
                //debug: printf("\t\tj=%d\n", j);
                //debug: printf("\t\t\t(waypoints[(position+l)%6] == program[j], %c == %c\n", waypoints[(position+l)%6], program[j]);
                if (waypoints[(position+l)%6] == program[j]) { // swap if found
                    tmp = program[j];
                    program[j] = program[i];
                    program[i] = tmp;
                    position = (position+l)%6;
                    found = 1;
                    break;
                }
            }
            if (found) break;
        }
    }
    // print sorted program
    puts("sorted program:");
    for (i=0; i < used; i++) {
        printf("%c", program[i]);
    }
    puts("");


    position = 0;
    // use in order
    for (i = 0; i <= used; i++) {
        // calc distance and new position
        for (int j = 1; j <= 6; j++) {
            if (waypoints[(position+j)%6] == program[i]) {
                distance += j;
                position = (position+j)%6;
                break;
            }
        }
    }
    printf("distance : %lld\n", distance);
}