#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"
#include "stdbool.h"

int safe_counter[100];
int *safe_ptr = &safe_counter[50];
int password_counter = 0;
bool zero_square = false;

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

    int update_value = atoi(update_value_substring);
    printf("line value: %i in direction: %c\n", update_value, *direction_ptr);
    printf("safe_ptr value: %i\n", *safe_ptr);

    if (*direction_ptr == 'L')
    {
        for (int i = 0; i < update_value; ++i)
        {
            if (safe_ptr == &safe_counter[0])
            {
                if (zero_square == false)
                    password_counter++;
                else
                    zero_square = false;

                safe_ptr = &safe_counter[99];
            }
            else
            {
                safe_ptr--;
            }
        }

        if (safe_ptr == &safe_counter[0])
        {
            password_counter++;
            zero_square = true;
        }
        else
        {
            zero_square = false;
        }

        printf("safe_ptr value after updates %i\n", *safe_ptr);
    }

    if (*direction_ptr == 'R')
    {
        for (int i = 0; i < update_value; ++i)
        {
            if (safe_ptr == &safe_counter[99])
            {
                password_counter++;
                safe_ptr = &safe_counter[0];
            }
            else
            {
                safe_ptr++;
            }
        }

        if (safe_ptr == &safe_counter[0])
        {
            zero_square = true;
        }
        else
        {
            zero_square = false;
        }

        printf("safe_ptr value after updates %i\n", *safe_ptr);
    }
    
    printf("password counter after updates %i\n\n", password_counter);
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

    printf("final password counter is %d\n", password_counter);

    fclose(fptr);

    return 0;
}