
#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Required for clock_gettime and struct timespec

int main(int argc, char *argv[]) {
    struct timespec start, end;

    // 1. Record the starting time
    // CLOCK_MONOTONIC represents steady, real-world time that cannot go backwards
    clock_gettime(CLOCK_MONOTONIC, &start);

    char message[100];

    printf("Copying files:\n");
    
    snprintf(message, sizeof(message), "%s %s %s", argv[1], argv[2], argv[3]);
    // 2. Run your system command
    // (Replacing this with a 2-second sleep command to test it)
    printf("Running command...\n");
    system(message); 

    // 3. Record the ending time
    clock_gettime(CLOCK_MONOTONIC, &end);

    // 4. Calculate the difference in seconds
    double seconds = (end.tv_sec - start.tv_sec);
    double nanoseconds = (end.tv_nsec - start.tv_nsec);
    double total_time = seconds + (nanoseconds / 1e9);

    // 5. Print the result
    printf("Command finished!\n");
    printf("Elapsed time: %.6f seconds\n", total_time);

    return 0;
}
