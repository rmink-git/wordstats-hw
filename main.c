/*
 * main.c
 * @author Riley Minkowski
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stats.h"
#include "menu.h"

#define MAX_INPUT_LEN 128	/** maximum allowed input length */

/*
 * Bugs:
 * 1. String does not get sanitized to lowercase, which leads to weird behavior around uppercase letters.
 * 2. While the menu is now defended from bad input, option 3 must be typed twice to register.
 */

/**
 * @brief Main function
 */
int main(int argc, char *argv[]) {
	struct wordstats_t wordStats = { 0, 0, 0, { 0 } };

	//if 1 (true) then keep running, if 0 (false) then exit
	int quitter = 1;

	while (quitter == 1){
		printf("Enter strings (# to stop): \n");

		//read input and store within buffer
		char buff[MAX_INPUT_LEN];
		fgets(buff, MAX_INPUT_LEN, stdin);

		if (strcmp(buff, "#") != 0 && strcmp(buff, "#\n") != 0){
			//tokenize input string by space and new line
			char *tokInput = strtok(buff, "\n ");

			//use updateStats on current tokenized word
			while (tokInput != NULL){
				updateStats(&wordStats, tokInput);
				tokInput = strtok(NULL, "\n ");
			}
		}
		else{
			int choice = 0;

			while (choice == 0){
				printMenuOptions();
				
				fgets(buff, MAX_INPUT_LEN, stdin);
				choice = atoi(buff);

				if (choice == 1){
					printf("Words: %d\n", wordStats.wordCount);

					if (wordStats.wordCount != 0){
						double avgLength = (double) (wordStats.vowelCount + wordStats.consCount)/wordStats.wordCount;
						printf("Average Word Length: %4.2lf\n", avgLength);

						double vowelPercent = (double) wordStats.vowelCount/(wordStats.vowelCount + wordStats.consCount) * 100;
						printf("Vowels: %d (%4.2lf%%)\n", wordStats.vowelCount, vowelPercent);

						double consPercent = (double) wordStats.consCount/(wordStats.vowelCount + wordStats.consCount) * 100;
						printf("Consonants: %d (%4.2lf%%)\n", wordStats.consCount, consPercent);
					}
					else{
						printf("Average Word Length: 0.00\nVowels: 0 (0.00%%)\nConsonants: 0 (0.00%%)\n");
					}

					printf("Total Letters: %d\n", wordStats.vowelCount + wordStats.consCount);
				}
				else if (choice == 2){
					//tracker for highest count of a letter
					int highestCount = 0;

					//loop through and find highest counter in array (starting level for histogram)
					for (int i = 0; i < 26; i++){
						if (wordStats.letterArray[i] > highestCount){
							highestCount = wordStats.letterArray[i];
						}
					}

					//starting from highest counter, print * if letter appears j times and space if it does not
					for (int j = highestCount; j > 0; j--){
						for (int k = 0; k < 26; k++){
							if (wordStats.letterArray[k] >= j){
								printf("*  ");
							}
							else{
								printf("   ");
							}
						}
						printf("\n");
					}

					//print alphabet to clarify histogram
					printf("a  b  c  d  e  f  g  h  i  j  k  l  m  n  o  p  q  r  s  t  u  v  w  x  y  z\n");

					//print counters
					for (int i = 0; i < 26; i++){
						printf("%d  ", wordStats.letterArray[i]);
					}
					printf("\n");
				}
				else if (choice == 3){
					//clear buffer so that Enter Strings prompt only appears once on next print
					fgets(buff, MAX_INPUT_LEN, stdin);

					break;
				}
				else if (choice == 4){
					quitter = 0;
					break;
				}
				else{
					printf("Unrecognized choice! Please select a menu option.\n");
				}

				choice = 0;
			}
		}
	}

	printf("Exiting...\n");
	return 0;
}
