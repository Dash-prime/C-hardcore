#include "module2.h"
#include "common.h"
#include <stdint.h>

/* Разбирает строку UTF-8 в массив кодовых точек (символов) */
static int utf8_to_codepoints(const char *str, uint32_t *out, int max_len) {
    const unsigned char *s = (const unsigned char *)str;
    int count = 0;
    while (*s && count < max_len) {
        uint32_t cp = 0;
        if ((*s & 0x80) == 0) {
            cp = *s++;
        } else if ((*s & 0xE0) == 0xC0 && s[1]) {
            cp = ((uint32_t)(s[0] & 0x1F) << 6) | (s[1] & 0x3F);
            s += 2;
        } else if ((*s & 0xF0) == 0xE0 && s[1] && s[2]) {
            cp = ((uint32_t)(s[0] & 0x0F) << 12) | ((uint32_t)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
            s += 3;
        } else if ((*s & 0xF8) == 0xF0 && s[1] && s[2] && s[3]) {
            cp = ((uint32_t)(s[0] & 0x07) << 18) | ((uint32_t)(s[1] & 0x3F) << 12) |
                 ((uint32_t)(s[2] & 0x3F) << 6) | (s[3] & 0x3F);
            s += 4;
        } else {
            cp = *s++;
        }
        out[count++] = cp;
    }
    return count;
}

int levenshtein_distance(const char *a, const char *b) {
    if (!a || !b) return 999999;

    uint32_t cp_a[MAX_WORD_LEN];
    uint32_t cp_b[MAX_WORD_LEN];

    int len_a = utf8_to_codepoints(a, cp_a, MAX_WORD_LEN - 1);
    int len_b = utf8_to_codepoints(b, cp_b, MAX_WORD_LEN - 1);

    int dp[MAX_WORD_LEN][MAX_WORD_LEN];

    for (int i = 0; i <= len_a; i++) dp[i][0] = i;
    for (int j = 0; j <= len_b; j++) dp[0][j] = j;

    for (int i = 1; i <= len_a; i++) {
        for (int j = 1; j <= len_b; j++) {
            int cost = (cp_a[i - 1] == cp_b[j - 1]) ? 0 : 1;
            int del = dp[i - 1][j] + 1;
            int ins = dp[i][j - 1] + 1;
            int sub = dp[i - 1][j - 1] + cost;

            int min_val = del < ins ? del : ins;
            if (sub < min_val) min_val = sub;
            dp[i][j] = min_val;
        }
    }

    return dp[len_a][len_b];
}
