#include <stdio.h>
struct car {
	char model[50];
	int year;
	float price;
};

int main(){
	struct car car1={
		"tesla",2024,3
	};
	printf("Ten cua xe %s\n",car1.model);
	printf("Nam san xuat cua xe %d\n",car1.year);
	printf("Gia cua xe %.2f ti\n",car1.price);
	
}
