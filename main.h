#define SIZE 32
#define ARRAY_SIZE 10

typedef struct {
    char name[SIZE];
    int  age;
} Person;

typedef struct {
    char   type[SIZE];
    char   brand[SIZE];
    char   vrn[SIZE];
    Person person;  
} Car;
