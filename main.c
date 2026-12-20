#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "file.h"

#define REGISTRY_CAPACITY 10
#define EMPTY 0

#define MAX_AGE 125
#define INVALID -1

#define YES 1
#define NO 2

#define EXIT 0
#define ADD 1
#define REMOVE 2
#define SORT 3
#define SHOW_VEHICLE 4
#define SHOW_REGISTRY 5
#define ADD_RANDOM 6

#define ALPHABET_SIZE 26
#define VRN_LETTERS 3
#define VRN_NUMBERS 3
#define VRN_LENGTH (VRN_LETTERS + VRN_NUMBERS)
#define RANDOM_OPTIONS 10

int verifyNums();
bool confirmAction(char *message);

Person createPerson(char const name[], int age);
Car createVehicle(const char type[], const char brand[], const char vrn[], Person person); 

void printPerson(Car registry[], int position);
void printCar(Car registry[], int position);

void horizontal();
void showVehicle(Car registry[], int *registry_amount);
void showRegistry(Car registry[], int registry_amount);

void add(Car registry[], int *registry_amount);
void removeVehicle(Car registry[], int *registry_amount, int position);
void removeMenu(Car registry[], int *registry_amount);
bool alreadySorted(Car registry[], int registry_amount);
void sort(Car registry[], int registry_amount);

int randomInt();
int randomAge();
char randomCharacter();
void randomVehicle(Car registry[], int *registry_amount);

int menu();

int verifyNums() {
    char arr[SIZE];
    int option;
    fgets(arr, SIZE, stdin);
    for(int i = 0; arr[i+1] != '\0'; i++) {
	if(!isdigit(arr[i]))
	    return INVALID;
    } 
    option = atoi(arr);
    return option;
}

bool confirmAction(char *message) {
    int response;
    do {
	printf("%s\n", message);
	printf("1. Yes\n"
	       "2. No\n");
	response = verifyNums();
	if (response == NO) {
	    return false;
	} else if (response == YES) {
	    return true;
	} else {
	    printf("\nPlease pick a valid option\n");
	}
    } while (true);
}
Person createPerson(char const name[], int age) {
    Person person;
    strcpy(person.name, name);
    person.age = age;

    return person;
}

Car createVehicle(const char type[], const char brand[], const char vrn[], Person person) {
    Car car;

    strcpy(car.type, type);
    strcpy(car.brand, brand);
    strcpy(car.vrn, vrn);
    car.person = person;

    return car;
}

void printPerson(Car registry[], int position) {
    Car *car = &registry[position];
    printf("\nOwner: %s\nAge: %d\n", 
	car->person.name, 
	car->person.age
);}

void printCar(Car registry[], int position) {
    Car *car = &registry[position];
    printf("Type: %s\nBrand: %s\nRegistration plate: %s\n", 
	car->type, 
	car->brand, 
	car->vrn
);}


void horizontal() {
    printf("+---------------+---------------+---------------+---------------+---------------+---------------+");
    printf("\n");
}

void showVehicle(Car registry[], int *registry_amount) {
    int position;
    bool valid = false;
    if (*registry_amount == EMPTY) {
	printf("\nRegistry is empty, nothing to show\n");
	return;
    } else if (*registry_amount == 1) {
	if (confirmAction("Only 1 vehicle in registry, print this?\n")) {
	    position = EMPTY; 
	    printPerson(registry, position);
	    printCar(registry, position);
	    return;
	}
    } else {
	do {
	    printf("Cars in registry: %d\n"
		    "Enter the position of the vehicle you want to show: ", *registry_amount);	
	    position = verifyNums();

	    if (position <= EMPTY || position> *registry_amount) {
		printf("Please enter a number between 1 and %d\n", *registry_amount);
	    } else {
		valid = true;

		printPerson(registry, position-1);
		printCar(registry, position-1);

		return;
	    }
	} while(!valid);
    }
}

void showRegistry(Car registry[], int registry_amount) {
    int i = 0;
    if(registry_amount == 0) {
	printf("Registry is empty, nothing to show\n");
	return;
    }
    printf("\n");
    horizontal();
    printf("|%-15s|%-15s|%-15s|%-15s|%-15s|%-15s|\n", "Position", "Name", "Age", "Type", "Brand", "VRN");
    do {
	horizontal();
	Car *car = &registry[i];
	printf("|%-15d|%-15s|%-15d|%-15s|%-15s|%-15s|\n", i + 1, 
	    car->person.name, 
	    car->person.age, 
	    car->type, 
	    car->brand, 
	    car->vrn);
	i++;
    } while(i < registry_amount);
    horizontal();
}

void add(Car registry[], int *registry_amount) { 
    if(!(*registry_amount >= REGISTRY_CAPACITY)) {
	char name[SIZE], type[SIZE], brand[SIZE], vrn[SIZE];
	int age;
	bool verified = false;

	printf("\nPlease enter the information requested:\n"
	    "Enter the name of the owner: "
	);
	fgets(name, SIZE, stdin);
	name[strcspn(name, "\n")] = '\0';

	do {
	    printf("Enter the age of the owner: ");
	    age = verifyNums();
	    if(age <= EMPTY || age > MAX_AGE) {
		printf("Please enter a reasonable age.\n");
	    } else {
		verified = true;
	    }
	} while(!verified);
	
	Person person = createPerson(name, age);

	printf("Enter the car type: ");
	fgets(type, SIZE, stdin);
	type[strcspn(type, "\n")] = '\0';

	printf("Enter the car brand: ");
	fgets(brand, SIZE, stdin);
	brand[strcspn(brand, "\n")] = '\0';

	printf("Enter the car's registration plate: ");
	fgets(vrn, SIZE, stdin);
	vrn[strcspn(vrn, "\n")] = '\0';

	registry[*registry_amount] = createVehicle(type, brand, vrn, person);

	printf("\nAdded new vehicle with the following information\n\n");

	printPerson(registry, *registry_amount);
	printCar(registry, *registry_amount);

	(*registry_amount)++;
    } else {
	printf("\nRegistry is full.\n");
    } 
}

void removeVehicle(Car registry[], int *registry_amount, int position) {
    for (int i = position - 1; i < *registry_amount - 1; i++) {
	registry[i] = registry[i + 1];
    } 

    (*registry_amount)--;
} 

void removeMenu(Car registry[], int *registry_amount) {
    int position;
    bool valid = false;
    if (*registry_amount == EMPTY) {
	printf("\nRegistry is empty, nothing to remove\n");
	return;
    } else if (*registry_amount == 1) {
	if (confirmAction("\nOnly 1 vehicle in registry, remove?\n")) {
	    position = 1;
	    removeVehicle(registry, registry_amount, position);
	    printf("\nVehicle of position %d is removed\n", position);
	    return;
	} else {
	    printf("\nReturning to main menu...\n");
	    return;
	}
    } else {
	do {
	    printf("Cars in registry: %d\n"
		    "Enter the position of the vehicle you want to remove: ", *registry_amount);	
	    position = verifyNums();

	    if (position <= EMPTY || position> *registry_amount) {
		printf("Please enter a number between 1 and %d\n", *registry_amount);
	    } else {
		valid = true;
		removeVehicle(registry, registry_amount, position);
		printf("\nVehicle of position %d is removed\n", position);
		return;
	    }
	} while (!valid);
    } 
}

bool alreadySorted(Car registry[], int registry_amount) {
    for (int i = 1; i < registry_amount; i++) {
	char a = registry[i-1].brand[0], b = registry[i].brand[0];
	if (a > b) {
	    return false;
	}
    }
    return true;
}

void sort(Car registry[], int registry_amount) {
    if (registry_amount == EMPTY) {
	printf("Registry is empty, nothing to sort\n");
	return;
    } else if (registry_amount == 1) {
	printf("Registry only has 1 vehicle, nothing to sort\n");
	return;
    }
    if (alreadySorted(registry, registry_amount)) { 
	printf("Registry is already sorted\n");	
	return;
    }
    for (int pass = 0; pass < registry_amount; pass++) {
	for (int i = 1; i < registry_amount; i++) {
	    char first[SIZE];
	    for (unsigned int j = 0; j < strlen(registry[i-1].brand); j++) {
		first[j] = toupper(registry[i-1].brand[j]);
	    }
	    char second[SIZE]; 
	    for (unsigned int k = 0; k < strlen(registry[i].brand); k++) {
		second[k] = toupper(registry[i].brand[k]);
	    } 
	    if (strcmp(first, second) > 0) {
		Car temp = registry[i];
		registry[i] = registry[i-1];
		registry[i-1] = temp;
	    } 
	}
    }
    printf("Registry has been sorted\n");
}

int randomInt() {
    int i = rand() % REGISTRY_CAPACITY;
    return i;
}

int randomAge() {
    int i = rand() % MAX_AGE;
    return i;
}

char randomCharacter() {
    char letter = 'A' + rand() % ALPHABET_SIZE;
    return letter;
}
    
void randomVehicle(Car registry[], int *registry_amount) {
    if (*registry_amount == REGISTRY_CAPACITY) {
	printf("\nRegistry is full.\n");
	return;
    }
    const char *names[RANDOM_OPTIONS] = {
	"Olivia", "Sofia", "Henrik", "Liam", "Chloe", 
	"Samuel", "Elena", "David", "Maya", "Adam"
    };
    const char *types[RANDOM_OPTIONS] = {
	"SUV", "Convertible", "Pickup truck", "Van", "Jeep", 
	"Sedan", "Minivan", "Electric Car", "Race Car", "Sports Car"
    };
    const char *brands[RANDOM_OPTIONS] = {
	"Toyota", "Volkswagen", "Volvo", "SAAB", "Audi", 
	"Porsche", "Ferrari", "Lamborghini", "Tesla", "Kia"
    };
    
    int name_index = randomInt(); 
    int type_index = randomInt();
    int brand_index = randomInt();

    char vrn[VRN_LENGTH + 1];

    for (int i = 0; i < VRN_LETTERS; i++) {
	vrn[i] = randomCharacter();
    }
    for (int i = 0; i < VRN_NUMBERS; i++) {
	vrn[VRN_LETTERS + i] = '0' + randomInt();	
    }
    vrn[VRN_LENGTH] = '\0';

    Person person = createPerson(
	names[name_index], 
	randomAge()
    );
    
    registry[* registry_amount] = createVehicle(
	types[type_index], 
	brands[brand_index], 
	vrn, 
	person
    );

    printf("\nAdded new vehicle with the following information\n");

    printPerson(registry, *registry_amount);
    printCar(registry, *registry_amount);

    (*registry_amount)++;
}

int menu() {
    int option;

    printf("\nWelcome to the Car Registry\nPlease pick an option from the menu\n"
	    "1. Add Vehicle\n"
	    "2. Remove Vehicle\n"
	    "3. Sort\n"
	    "4. Show Vehicle\n"
	    "5. Show Registry\n"
	    "6. Add random Vehicle\n"
	    "0. Quit\n\n");
    
    option = verifyNums();
    return option;
}

int main() {
    srand(time(NULL));
    int rand();
    int registry_amount = EMPTY;
    bool running = true;
    Car registry[REGISTRY_CAPACITY]; 
    
    readFromFile(registry, &registry_amount, REGISTRY_CAPACITY);

    do {
	int option = menu();
	switch (option) {
	    case EXIT:
		printf("\nExiting...\n");
		running = false;
		continue;
	    case ADD: add(registry, &registry_amount);
		break;
	    case REMOVE: removeMenu(registry, &registry_amount);
		break;
	    case SORT: sort(registry, registry_amount);
		break;
	    case SHOW_VEHICLE: showVehicle(registry, &registry_amount);
		break;
	    case SHOW_REGISTRY: showRegistry(registry, registry_amount);
		break;
	    case ADD_RANDOM: randomVehicle(registry, &registry_amount);
		break;
	    default: 
		printf("That is not a valid option\n");
	} 
    } while (running);

    writeToFile(registry, registry_amount);
    return 0;
}
