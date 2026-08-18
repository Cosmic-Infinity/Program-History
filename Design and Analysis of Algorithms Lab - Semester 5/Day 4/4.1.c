/*
4.1 Aim of the program:

Define a struct person as follows:
struct person
{
int id;
char *name;
int age;
int height;
int weight;
};
Write a menu driven program to read the data of ‘n’ students from a file and store them in a dynamically allocated array of struct person. Implement the min-heap or max-heap and its operations based on the menu options.

Sample Input/Output:
MAIN MENU (HEAP)
1. Read Data
2. Create a Min-heap based on the age
3. Create a Max-heap based on the weight
4. Display weight of the youngest person
5. Insert a new person into the Min-heap
6. Delete the oldest person
7. Exit

Enter option: 1
Id  Name            Age   Height    Weight(pound)
0   Adarsh Hota       39      77      231
1   Levi Maier        56      77      129
2   Priya Kumari      63      78      240
3   Dorothy Helton    47      72      229
4   Florence Smith    24      75      171
5   Erica Anyan       38      73      102
6   Norma Webster     23      75      145

Enter option: 4
Weight of youngest student: 65.77 kg

Note: Other menu choices are similarly verified.

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct person
{
    int id;
    char *name;
    int age;
    int height;
    int weight;
} Person;

// Function to swap two Person elements in the heap
void swap(Person **a, Person **b)
{
    Person *temp = *a;
    *a = *b;
    *b = temp;
}

// Function to heapify a subtree rooted at given index i
void minHeapifyAge(Person **heap, int n, int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && heap[left]->age < heap[smallest]->age)
        smallest = left;

    if (right < n && heap[right]->age < heap[smallest]->age)
        smallest = right;

    if (smallest != i)
    {
        swap(&heap[i], &heap[smallest]);
        minHeapifyAge(heap, n, smallest);
    }
}

// Function to build a min-heap based on age
void buildMinHeapAge(Person **heap, int n)
{
    for (int i = (n / 2) - 1; i >= 0; i--)
        minHeapifyAge(heap, n, i);
}

// Function to heapify for max-heap based on weight
void maxHeapifyWeight(Person **heap, int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && heap[left]->weight > heap[largest]->weight)
        largest = left;

    if (right < n && heap[right]->weight > heap[largest]->weight)
        largest = right;

    if (largest != i)
    {
        swap(&heap[i], &heap[largest]);
        maxHeapifyWeight(heap, n, largest);
    }
}

// Function to build a max-heap based on weight
void buildMaxHeapWeight(Person **heap, int n)
{
    for (int i = (n / 2) - 1; i >= 0; i--)
        maxHeapifyWeight(heap, n, i);
}

int main()
{
    FILE *f = fopen("data.txt", "r");
    if (f == NULL)
    {
        printf("Error reading file\n");
        return 1;
    }

    int n = 0;

    Person *people[100];
    for (int i = 0; i < 100; i++)
    {
        Person *p = malloc(sizeof(Person));
        p->name = malloc(50 * sizeof(char));
        char f_name[25];
        char l_name[25];
        if (fscanf(f, "%d %s %s %d %d %d", &p->id, f_name, l_name, &p->age, &p->height, &p->weight) == 6)
        {
            strcpy(p->name, f_name);
            strcat(p->name, " ");
            strcat(p->name, l_name);
            people[n++] = p;
        }
        else
        {
            free(p->name);
            free(p);
            break;
        }
    }

    fclose(f);

    int choice;
    do
    {
        printf("\nMAIN MENU (HEAP)\n");
        printf("1. Read Data\n");
        printf("2. Create a Min-heap based on the age\n");
        printf("3. Create a Max-heap based on the weight\n");
        printf("4. Display weight of the youngest person\n");
        printf("5. Insert a new person into the Min-heap\n");
        printf("6. Delete the oldest person\n");
        printf("7. Exit\n");
        printf("Enter option: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Id  Name            Age     Height      Weight(pound)\n");
            for (int i = 0; i < n; i++)
            {
                printf("%d   %s\t\t%d      %d      %d\n", people[i]->id, people[i]->name, people[i]->age, people[i]->height, people[i]->weight);
            }
            break;
        case 2:
            buildMinHeapAge(people, n);
            printf("Min-heap created based on age.\n");
            break;
        case 3:
            buildMaxHeapWeight(people, n);
            printf("Max-heap created based on weight.\n");
            break;
        case 4:
        {
            buildMinHeapAge(people, n);
            printf("Weight of youngest student: %d pounds\n", people[0]->weight);
            break;
        }
        case 5:
        {
            Person *newPerson = malloc(sizeof(Person));
            newPerson->name = malloc(50 * sizeof(char));
            printf("Enter new person details (id name age height weight): ");
            scanf("%d %s %s %d %d %d", &newPerson->id, newPerson->name, newPerson->name, &newPerson->age, &newPerson->height, &newPerson->weight);

            people[n] = newPerson;
            n++;
            buildMinHeapAge(people, n);
            printf("New person inserted into the Min-heap.\n");
            break;
        }
        case 6:
        {
            buildMaxHeapWeight(people, n);

            free(people[0]->name);
            free(people[0]);

            people[0] = people[n - 1];
            n--;
            maxHeapifyWeight(people, n, 0);

            printf("Oldest person deleted from the Max-heap.\n");
            break;
        }
        case 7:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid option. Please try again.\n");
        }
    } while (choice != 7);

    // Free allocated memory
    for (int i = 0; i < n; i++)
    {
        free(people[i]->name);
        free(people[i]);
    }

    return 0;
}