#include <stdio.h>
#include <string.h>

#define MAX 100

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

struct Contact listContact[MAX];
int n = 0;

void addContact() {
    if (n >= MAX) {
        printf("Danh sach da day, khong the them!\n");
        return;
    }

    struct Contact c;
    fflush(stdin);
    printf("Nhap ten: ");
    gets(c.name);
    printf("Nhap so dien thoai: ");
    gets(c.phoneNumber);
    printf("Nhap email: ");
    gets(c.email);

    listContact[n] = c;
    n++;

    printf("Them lien he thanh cong!\n");
}

void displayContacts() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n----- DANH SACH LIEN HE -----\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s | %s | %s\n", i + 1, listContact[i].name, listContact[i].phoneNumber, listContact[i].email);
    }
}

void searchByName() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    char keyword[50];
    fflush(stdin);
    printf("Nhap ten can tim: ");
    gets(keyword);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(listContact[i].name, keyword) == 0) {
            printf("\nTim thay lien he:\n");
            printf("%s | %s | %s\n", listContact[i].name, listContact[i].phoneNumber, listContact[i].email);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay lien he nao!\n");
    }
}

void deleteByName() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    char keyword[50];
    fflush(stdin);
    printf("Nhap ten can xoa: ");
    gets(keyword);

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(listContact[i].name, keyword) == 0) {
            for (int j = i; j < n - 1; j++) {
                listContact[j] = listContact[j + 1];
            }
            n--;
            found = 1;
            printf("Da xoa lien he thanh cong!\n");
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay lien he de xoa!\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n====== MENU ======\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchByName(); break;
            case 4: deleteByName(); break;
            case 5: return 0;
            default: printf("Lua chon khong hop le!\n");
        }
    }
}

