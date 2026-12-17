#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_WORD_LEN 128

typedef struct {
    char word[MAX_WORD_LEN];
    int dist;
} Candidate;

/* Временная заглушка модуля 2 (расстояние Левенштейна) */
int levenshtein_stub(const char *a, const char *b) {
    int len_a = (int)strlen(a);
    int len_b = (int)strlen(b);

    if (strcmp(a, b) == 0) return 0;
    if (len_a == 0) return len_b;
    if (len_b == 0) return len_a;

    int *prev = (int *)malloc((size_t)(len_b + 1) * sizeof(int));
    int *curr = (int *)malloc((size_t)(len_b + 1) * sizeof(int));
    if (!prev || !curr) {
        free(prev);
        free(curr);
        return 999999;
    }

    for (int j = 0; j <= len_b; j++) prev[j] = j;

    for (int i = 1; i <= len_a; i++) {
        curr[0] = i;
        for (int j = 1; j <= len_b; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int del = prev[j] + 1;
            int ins = curr[j - 1] + 1;
            int sub = prev[j - 1] + cost;

            int min_val = del < ins ? del : ins;
            if (sub < min_val) min_val = sub;
            curr[j] = min_val;
        }
        int *tmp = prev;
        prev = curr;
        curr = tmp;
    }

    int result = prev[len_b];
    free(prev);
    free(curr);
    return result;
}

static int cmp_candidates(const void *p1, const void *p2) {
    const Candidate *c1 = (const Candidate *)p1;
    const Candidate *c2 = (const Candidate *)p2;
    if (c1->dist != c2->dist) {
        return (c1->dist < c2->dist) ? -1 : 1;
    }
    return strcmp(c1->word, c2->word);
}

/* --- МОДУЛЬ 3 ---
 * Заполняет массив out (размером до MAX_CANDIDATES) лучшими кандидатами
 * с расстоянием <= max_dist. Возвращает количество найденных кандидатов.
 */
int find_candidates(
    const char *word,
    const char *const *dict,
    int dict_size,
    int max_dist,
    int (*lev_fn)(const char *, const char *),
    Candidate out[MAX_CANDIDATES]
) {
    if (dict_size <= 0) return 0;

    Candidate *all = (Candidate *)malloc((size_t)dict_size * sizeof(Candidate));
    if (!all) return 0;

    int found = 0;
    for (int i = 0; i < dict_size; i++) {
        int d = lev_fn(word, dict[i]);
        if (d <= max_dist) {
            snprintf(all[found].word, MAX_WORD_LEN, "%s", dict[i]);
            all[found].dist = d;
            found++;
        }
    }

    qsort(all, (size_t)found, sizeof(Candidate), cmp_candidates);

    int limit = found < MAX_CANDIDATES ? found : MAX_CANDIDATES;
    for (int i = 0; i < limit; i++) {
        out[i] = all[i];
    }

    free(all);
    return limit;
}

static int is_in_dict(const char *word, const char *const *dict, int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dict[i]) == 0) return 1;
    }
    return 0;
}

/* --- МОДУЛЬ 4 ---
 * Исправляет слова, считает точность, выводит отчёт и сохраняет в fixed.txt.
 */
void process_text(
    const char *const *tokens,
    int token_count,
    const char *const *dict,
    int dict_size,
    int max_dist,
    const char *output_path,
    int (*lev_fn)(const char *, const char *)
) {
    FILE *out_file = fopen(output_path, "w");
    int errors = 0;

    for (int i = 0; i < token_count; i++) {
        if (i > 0) {
            printf(" ");
            if (out_file) fprintf(out_file, " ");
        }

        const char *tok = tokens[i];
        if (is_in_dict(tok, dict, dict_size)) {
            printf("%s", tok);
            if (out_file) fprintf(out_file, "%s", tok);
        } else {
            Candidate cands[MAX_CANDIDATES];
            int n_cands = find_candidates(tok, dict, dict_size, max_dist, lev_fn, cands);
            if (n_cands > 0) {
                printf("[%s? %s]", tok, cands[0].word);
                if (out_file) fprintf(out_file, "[%s? %s]", tok, cands[0].word);
                errors++;
            } else {
                printf("%s", tok);
                if (out_file) fprintf(out_file, "%s", tok);
            }
        }
    }

    printf("\n");
    if (out_file) {
        fprintf(out_file, "\n");
        fclose(out_file);
    }

    int accuracy = 100;
    if (token_count > 0) {
        double raw = ((double)(token_count - errors) / (double)token_count) * 100.0;
        accuracy = (int)(raw >= 0.0 ? raw + 0.5 : raw - 0.5);
    }

    int filled = (accuracy + 5) / 10;
    if (filled < 0) filled = 0;
    if (filled > 10) filled = 10;

    printf("найдено ошибок: %d из %d слов\n", errors, token_count);
    printf("точность %d%% ", accuracy);
    for (int i = 0; i < filled; i++) printf("#");
    for (int i = filled; i < 10; i++) printf(".");
    printf("\n");
}

int main(void) {
    const char *mock_dict[] = {"мальчик", "пошёл", "пошел", "в", "школу"};
    const char *mock_tokens[] = {"мальчик", "пошел", "в", "шклолу"};

    int dict_size = (int)(sizeof(mock_dict) / sizeof(mock_dict[0]));
    int token_count = (int)(sizeof(mock_tokens) / sizeof(mock_tokens[0]));

    process_text(
        mock_tokens,
        token_count,
        mock_dict,
        dict_size,
        2,
        "fixed.txt",
        levenshtein_stub
    );

    return 0;
}