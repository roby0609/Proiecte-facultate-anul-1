#include <stdio.h>
#include <stdlib.h>

extern void fix_lap_times(unsigned int *in_times, char *errors, 
                          int num_drivers, unsigned int *out_times, 
                          int *error_count);

int main() {
    int num_drivers;
    
    if (scanf("%d", &num_drivers) != 1) {
        return 1;
    }

    unsigned int *in_times = (unsigned int *)malloc(num_drivers * sizeof(unsigned int));
    unsigned int *out_times = (unsigned int *)malloc(num_drivers * sizeof(unsigned int));
    char *errors = (char *)malloc(num_drivers * sizeof(char));
    int error_count = 0;

    if (in_times == NULL || out_times == NULL || errors == NULL) {
        printf("Eroare la alocarea memoriei!\n");
        return -1;
    }

    for (int i = 0; i < num_drivers; ++i) {
        scanf("%u", &in_times[i]);
    }

    for (int i = 0; i < num_drivers; ++i) {
        int val;
        scanf("%d", &val);
        errors[i] = (char)val;
    }

    fix_lap_times(in_times, errors, num_drivers, out_times, &error_count);

    printf("Error count: %d\n", error_count);
    printf("Fixed lap times: ");
    for (int i = 0; i < num_drivers; ++i) {
        printf("%u ", out_times[i]);
    }
    printf("\n");

    free(in_times);
    free(out_times);
    free(errors);

    return 0;
}