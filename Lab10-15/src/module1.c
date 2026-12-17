#include "module1.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Преобразование одного символа UTF-8 в нижний регистр */
static int utf8_tolower_char(const unsigned char *in, int in_len, unsigned char *out) {
    if (in_len == 1) {
        unsigned char c = in[0];
        if (c >= 'A' && c <= 'Z') c += 32;
        out[0] = c;
        return 1;
    }
    if (in_len == 2) {
        unsigned char b1 = in[0], b2 = in[1];
        /* А (D0 90) .. П (D0 9F) -> а (D0 B0) .. п (D0 BF) */
        if (b1 == 0xD0 && b2 >= 0x90 && b2 <= 0x9F) {
            out[0] = 0xD0;
            out[1] = b2 + 0x20;
            return 2;
        }
        /* Р (D0 A0) .. Я (D0 AF) -> р (D1 80) .. я (D1 8F) */
        if (b1 == 0xD0 && b2 >= 0xA0 && b2 <= 0xAF) {
            out[0] = 0xD1;
            out[1] = b2 - 0x20;
            return 2;
        }
        /* Ё (D0 81) -> ё (D1 91) */
        if (b1 == 0xD0 && b2 == 0x81) {
            out[0] = 0xD1;
            out[1] = 0x91;
            return 2;
        }
    }
    for (int i = 0; i < in_len; i++) out[i] = in[i];
    return in_len;
}

/* Проверка, является ли символ UTF-8 буквой */
static int is_utf8_letter(const unsigned char *in, int in_len) {
    if (in_len == 1) {
        unsigned char c = in[0];
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }
    if (in_len == 2) {
        unsigned char b1 = in[0], b2 = in[1];
        if (b1 == 0xD0 && ((b2 >= 0x90 && b2 <= 0xBF) || b2 == 0x81)) return 1;
        if (b1 == 0xD1 && ((b2 >= 0x80 && b2 <= 0x8F) || b2 == 0x91)) return 1;
    }
    return 0;
}

char **load_tokens(const char *filename, int *out_count) {
    if (!filename || !out_count) return NULL;
    *out_count = 0;

    FILE *file = fopen(filename, "rb");
    if (!file) return NULL;

    int capacity = 64;
    char **tokens = (char **)malloc((size_t)capacity * sizeof(char *));
    if (!tokens) {
        fclose(file);
        return NULL;
    }

    unsigned char buf[MAX_WORD_LEN];
    int len = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        unsigned char seq[4];
        int seq_len = 1;
        seq[0] = (unsigned char)ch;

        /* Определяем длину символа UTF-8 */
        if ((seq[0] & 0xE0) == 0xC0) seq_len = 2;
        else if ((seq[0] & 0xF0) == 0xE0) seq_len = 3;
        else if ((seq[0] & 0xF8) == 0xF0) seq_len = 4;

        for (int i = 1; i < seq_len; i++) {
            int next_ch = fgetc(file);
            if (next_ch == EOF) {
                seq_len = i;
                break;
            }
            seq[i] = (unsigned char)next_ch;
        }

        if (is_utf8_letter(seq, seq_len)) {
            unsigned char lower[4];
            int lower_len = utf8_tolower_char(seq, seq_len, lower);
            if (len + lower_len < MAX_WORD_LEN - 1) {
                for (int i = 0; i < lower_len; i++) {
                    buf[len++] = lower[i];
                }
            }
        } else if (len > 0) {
            buf[len] = '\0';
            if (*out_count >= capacity) {
                capacity *= 2;
                tokens = (char **)realloc(tokens, (size_t)capacity * sizeof(char *));
            }
            tokens[*out_count] = (char *)malloc((size_t)(len + 1));
            strcpy(tokens[*out_count], (char *)buf);
            (*out_count)++;
            len = 0;
        }
    }

    if (len > 0) {
        buf[len] = '\0';
        if (*out_count >= capacity) {
            capacity *= 2;
            tokens = (char **)realloc(tokens, (size_t)capacity * sizeof(char *));
        }
        tokens[*out_count] = (char *)malloc((size_t)(len + 1));
        strcpy(tokens[*out_count], (char *)buf);
        (*out_count)++;
    }

    fclose(file);

    if (*out_count == 0) {
        free(tokens);
        return NULL;
    }

    return tokens;
}

void free_tokens(char **tokens, int count) {
    if (!tokens) return;
    for (int i = 0; i < count; i++) {
        free(tokens[i]);
    }
    free(tokens);
}
