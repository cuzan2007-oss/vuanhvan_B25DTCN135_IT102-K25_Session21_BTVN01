#include <stdio.h>
struct student{
	char name[50];
	int age;
	float grade;
};
int main(){
	struct student student1={
		"Van",18,8
	};
	printf("Ten cua hoc sinh la %s \n",student1.name);
	printf("Tuoi cua hoc sinh la %d \n",student1.age);
	printf("Diem trung binh cua hoc sinh la %.2f ",student1.grade);

}

