#include <stdio.h>
#include <string.h>

#define MAX 100

struct Student {
    char name[50];
    int age;
    float grade;
};

struct Student listStudent[MAX];
int n = 0;

void inputStudents() {
    printf("Nhap so luong hoc sinh: ");
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) {
        printf("\nNhap thong tin hoc sinh thu %d\n", i + 1);
        fflush(stdin);

        printf("Nhap ten: ");
        gets(listStudent[i].name);

        printf("Nhap tuoi: ");
        scanf("%d", &listStudent[i].age);

        printf("Nhap diem: ");
        scanf("%f", &listStudent[i].grade);
    }
}

void displayStudents() {
    if (n == 0) {
        printf("\nChua co du lieu hoc sinh!\n");
        return;
    }

    printf("\n---- DANH SACH HOC SINH ----\n");
    for (int i = 0; i < n; i++) {
        printf("%d. Ten: %s | Tuoi: %d | Diem: %.2f\n",
               i + 1, listStudent[i].name, listStudent[i].age, listStudent[i].grade);
    }
}

void averageGrade() {
    if (n == 0) {
        printf("\nChua co du lieu de tinh diem trung binh!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += listStudent[i].grade;
    }

    printf("\nDiem trung binh tat ca hoc sinh: %.2f\n", sum / n);
}

int main() {
    int choose;

    while (1) {
        printf("\n======= MENU =======");
        printf("\n1. Nhap thong tin hoc sinh");
        printf("\n2. Hien thi thong tin hoc sinh");
        printf("\n3. Tinh diem trung binh tat ca hoc sinh");
        printf("\n4. Thoat");
        printf("\nMoi chon: ");
        scanf("%d", &choose);

        switch (choose) {
            case 1:
                inputStudents();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                averageGrade();
                break;
            case 4:
                return 0;
            default:
                printf("\nLua chon khong hop le!\n");
        }
    }
}

