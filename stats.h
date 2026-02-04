/*
 * stats.h
 */

#ifndef STATS_H_
#define STATS_H_
#define VOWELS "aeiou"
#define ALPHABET 26

typedef struct wordstats_t {
    int vowelCount;
    int consCount;
    int wordCount;
    int letterArray[ALPHABET];
} wordstats_t;

// TODO functions declarations
void updateStats(wordstats_t *stats, char *str);

#endif /* STATS_H_ */
