#include <stdio.h>
#include "file.h"

void writeToFile(Car registry[], int registry_size) {
    FILE * f = NULL;

    if((f = fopen("registry.dat", "wb")) == NULL) {
	printf("File could not be opened");
	return;
    } else {
	for (int i = 0; i < registry_size; i++) {
	    fwrite(&registry[i], sizeof(Car), 1, f);
	}
    }
    fclose(f);
}

void readFromFile(Car registry[], int *registry_amount, int registry_size) {
    FILE * f = NULL;
    int i = 0;

    if((f = fopen("registry.dat", "rb")) == NULL) {
	return;
    } else {
	while(i < registry_size && fread(&registry[i], sizeof(Car), 1, f) == 1) {
	    i++;
	}
    }
    *registry_amount = i;
    fclose(f);
}
