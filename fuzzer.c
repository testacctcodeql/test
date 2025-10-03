#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "intlist.h"
#include "stats.h"

// LibFuzzer target function
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size == 0) return 0;
    
    // Test parse_int_list function
    if (size > 0) {
        // Make sure data is null-terminated for string parsing
        char *input = malloc(size + 1);
        if (!input) return 0;
        
        memcpy(input, data, size);
        input[size] = '\0';
        
        // Call the target function
        int result = parse_int_list(input, size);
        
        free(input);
    }
    
    // Test compute_average function
    if (size >= sizeof(int)) {
        size_t count = size / sizeof(int);
        if (count > 0 && count <= 1000) {  // Limit to prevent excessive memory usage
            const int *values = (const int *)data;
            double avg;
            compute_average(values, count, &avg);
        }
    }
    
    return 0;
}
