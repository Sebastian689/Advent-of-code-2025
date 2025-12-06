#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"

int safe_counter[100];
int *safe_ptr = &safe_counter[50];
int password_counter = 0;

static inline void update_safe(char line[1000])
{
    char *direction_ptr = &line[0];
    char *value_ptr = &line[1];
    
    char update_value_substring[100];
    char *update_value_ptr = &update_value_substring[0];

    while (*value_ptr != '\0')
    {
        *update_value_ptr = *value_ptr; 

        ++value_ptr;
        ++update_value_ptr;
    }

    // printf("value substring: %s\n", update_value_substring);
    int update_value = atoi(update_value_substring);
    printf("line value: %i\n", update_value);
    printf("safe_ptr value: %i\n", *safe_ptr);

    if (*direction_ptr == 'L')
    {
        if (((*safe_ptr - update_value) % 100) == 0)
            password_counter++;

        for (int i = 0; i < update_value; ++i)
        {
            if (safe_ptr == &safe_counter[0])
            {
                safe_ptr = &safe_counter[99];
            }
            else
            {
                safe_ptr--;
            }
        }

        printf("safe_ptr value after updates %i\n", *safe_ptr);
    }

    if (*direction_ptr == 'R')
    {
        if (((*safe_ptr + update_value) % 100) == 0)
            password_counter++;

        for (int i = 0; i < update_value; ++i)
        {
            if (safe_ptr == &safe_counter[99])
            {
                safe_ptr = &safe_counter[0];
            }
            else
            {
                safe_ptr++;
            }
        }

        printf("safe_ptr value after updates %i\n", *safe_ptr);
    }
}

int main()
{
    // FILE *fptr = fopen("safe_directions_handmade.txt", "r");
    FILE *fptr = fopen("safe_directions.txt", "r");
    // FILE *fptr = fopen("safe_directions_test.txt", "r");

    for (int i = 0; i < 100; ++i)
        safe_counter[i] = i;

    if (fptr != NULL) {
        char line [1000];
        while(fgets(line, sizeof(line), fptr) != NULL) {
            update_safe(line);
        }
    }

    printf("password counter is %d\n", password_counter);

    fclose(fptr);

    return 0;
}