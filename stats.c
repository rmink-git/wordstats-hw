/*
 * stats.c
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "stats.h"

/**
 * Update the stats
 * @param stats	pointer to the wordstats structure
 * @param str	pointer to the given word
 */
void updateStats(wordstats_t *stats, char *str) {
	//hold length of current word
	int stringLength = strlen(str);

	//check letter and update counts from stats structure accordingly
	for (int i = 0; i < stringLength; i++){

		if (isalpha(str[i]) != 0){
			int wasVowel = 0;

			//update vowel count
			for (int j = 0; j < strlen(VOWELS); j++){
				if (str[i] == VOWELS[j]){
					stats->vowelCount++;
					wasVowel = 1;
				}
			}

			//if this letter wasn't a vowel, then it was a consonant
			if(wasVowel == 0){
				stats->consCount++;
			}
			
			//find index of letter in array by subtracting 'a'
			int letterIndex = str[i] - 'a';

			//update letter count within array
			stats->letterArray[letterIndex]++;
		}
	}
	stats->wordCount++;
}
