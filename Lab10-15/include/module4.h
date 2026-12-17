#ifndef MODULE4_H
#define MODULE4_H

#include "common.h"
#include "module3.h"

int parse_int_strict(const char *str, int *out_value);

int process_text(
    const char *const *tokens,
    int token_count,
    const char *const *dict,
    int dict_size,
    int max_dist,
    const char *output_path,
    LevenshteinFn lev_fn,
    ProcessStats *out_stats
);

#endif // MODULE4_H

