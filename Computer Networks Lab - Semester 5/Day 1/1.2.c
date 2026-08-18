/*
2. Write a C program to assign values to each member of the following structure.
 Pass populated structure to a function using call by value and call by address,
 print values of each members of the structure.

 struct student_info{
	int roll_no;
	char name[50];
	float CGPA;
	struct dob age;
};
*/

#include <stdio.h>
#include <string.h>

struct dob{
	int years;
};
typedef struct student_info{
	int roll_no;
	char name[50];
	float CGPA;
	struct dob age;
}std;

void call_value(std s);
void call_address(std *s);

int main()
{
    std student;
	student.roll_no = 12345;
	strcpy(student.name, "Test TEST");
	student.CGPA = 9.56;
	student.age.years = 21;

    call_value(student);
    call_address(&student);

    return 0;
}
void call_value(std s)
{
	printf("Call by value:\n");
	printf("Roll No: %d\n", s.roll_no);
	printf("Name: %s\n", s.name);
	printf("CGPA: %.2f\n", s.CGPA);
	printf("Age: %d\n", s.age.years);
}
void call_address(std *s)
{
	printf("Call by address:\n");
	printf("Roll No: %d\n", s->roll_no);
	printf("Name: %s\n", s->name);
	printf("CGPA: %.2f\n", s->CGPA);
	printf("Age: %d\n", s->age.years);
}