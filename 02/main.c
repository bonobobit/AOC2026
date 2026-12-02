#include <stdio.h>

int main(void) {
    char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    long long distance = 0;
    int position = 0;

    char next = 'x';
    while ((next = fgetc(stdin)) != EOF) {
        for (int i = 1; i <= 6; i++) {
            if (waypoints[(position+i)%6] == next) {
                distance += i;
                position = (position+i)%6;
                break;
            }
        }
    }
    printf("distance : %lld\n", distance);
}