#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char id[20];         // Mã don hàng
    char customer[50];   // Tên khách hàng
    Date date;           // Ngày d?t hàng
    float total;         // T?ng ti?n
    char status[20];     // Tr?ng thái: "Dang xu ly", "Da giao", "Huy"
} Order;

Order orders[MAX];
int nOrders = 0;

/* ====== Nguyên m?u hàm ====== */
void inputOrders();
void displayOrders();
int  findOrderIndexById(const char *id);
void updateOrderStatus();
void deleteOrderById();
void sortOrdersByTotal(int ascending);
void searchOrderById();

/* Hàm ph? */
void clearStdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ==================== MAIN ==================== */
int main() {
    int choice;

    while (1) {
        printf("\n========== MENU QUAN LY DON HANG ==========\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi thong tin don hang\n");
        printf("3. Cap nhat trang thai don hang theo ma\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien (1: tang, 0: giam)\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("===========================================\n");
        printf("Moi ban chon: ");
        if (scanf("%d", &choice) != 1) {
            printf("Lua chon khong hop le!\n");
            clearStdin();
            continue;
        }
        clearStdin();

        switch (choice) {
        case 1:
            inputOrders();
            break;
        case 2:
            displayOrders();
            break;
        case 3:
            updateOrderStatus();
            break;
        case 4:
            deleteOrderById();
            break;
        case 5: {
            int asc;
            printf("Nhap 1 de sap xep tang dan, 0 de giam dan: ");
            scanf("%d", &asc);
            clearStdin();
            sortOrdersByTotal(asc);
            break;
        }
        case 6:
            searchOrderById();
            break;
        case 7:
            printf("Thoat chuong trinh...\n");
            return 0;
        default:
            printf("Vui long chon tu 1 den 7!\n");
        }
    }
    return 0;
}

/* ==================== CAC HAM CHUC NANG ==================== */

void inputOrders() {
    int m;
    printf("Nhap so luong don hang muon them: ");
    if (scanf("%d", &m) != 1) {
        printf("Nhap sai!\n");
        clearStdin();
        return;
    }
    clearStdin();

    if (m <= 0 || nOrders + m > MAX) {
        printf("So luong khong hop le (toi da %d don hang, hien co %d).\n", MAX, nOrders);
        return;
    }

    for (int i = 0; i < m; ++i) {
        Order o;
        printf("\n--- Nhap don hang thu %d ---\n", nOrders + 1);

        printf("Nhap ma don hang: ");
        fgets(o.id, sizeof(o.id), stdin);
        o.id[strcspn(o.id, "\n")] = '\0';

        printf("Nhap ten khach hang: ");
        fgets(o.customer, sizeof(o.customer), stdin);
        o.customer[strcspn(o.customer, "\n")] = '\0';

        printf("Nhap ngay dat hang (ngay thang nam): ");
        scanf("%d %d %d", &o.date.day, &o.date.month, &o.date.year);
        clearStdin();

        printf("Nhap tong tien: ");
        scanf("%f", &o.total);
        clearStdin();

        int sttChoice;
        do {
            printf("Chon trang thai (1.Dang xu ly  2.Da giao  3.Huy): ");
            scanf("%d", &sttChoice);
            clearStdin();
            if (sttChoice < 1 || sttChoice > 3) {
                printf("Lua chon khong hop le, nhap lai.\n");
            }
        } while (sttChoice < 1 || sttChoice > 3);

        switch (sttChoice) {
        case 1: strcpy(o.status, "Dang xu ly"); break;
        case 2: strcpy(o.status, "Da giao");    break;
        case 3: strcpy(o.status, "Huy");        break;
        }

        orders[nOrders++] = o;
        printf("Da them don hang thanh cong!\n");
    }
}

void displayOrders() {
    if (nOrders == 0) {
        printf("Danh sach don hang rong.\n");
        return;
    }

    printf("\n%-15s %-25s %-12s %-12s %-15s\n",
           "Ma don hang", "Ten khach hang", "Ngay dat", "Tong tien", "Trang thai");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < nOrders; ++i) {
        Order o = orders[i];
        printf("%-15s %-25s %02d/%02d/%4d %-12.2f %-15s\n",
               o.id, o.customer, o.date.day, o.date.month, o.date.year, o.total, o.status);
    }
}

int findOrderIndexById(const char *id) {
    for (int i = 0; i < nOrders; ++i) {
        if (strcmp(orders[i].id, id) == 0)
            return i;
    }
    return -1;
}

void updateOrderStatus() {
    if (nOrders == 0) {
        printf("Danh sach don hang rong.\n");
        return;
    }

    char id[20];
    printf("Nhap ma don hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int idx = findOrderIndexById(id);
    if (idx == -1) {
        printf("Khong tim thay don hang co ma %s.\n", id);
        return;
    }

    int sttChoice;
    do {
        printf("Chon trang thai moi (1.Dang xu ly  2.Da giao  3.Huy): ");
        scanf("%d", &sttChoice);
        clearStdin();
        if (sttChoice < 1 || sttChoice > 3) {
            printf("Lua chon khong hop le, nhap lai.\n");
        }
    } while (sttChoice < 1 || sttChoice > 3);

    switch (sttChoice) {
    case 1: strcpy(orders[idx].status, "Dang xu ly"); break;
    case 2: strcpy(orders[idx].status, "Da giao");    break;
    case 3: strcpy(orders[idx].status, "Huy");        break;
    }

    printf("Da cap nhat trang thai don hang %s.\n", id);
}

void deleteOrderById() {
    if (nOrders == 0) {
        printf("Danh sach don hang rong.\n");
        return;
    }

    char id[20];
    printf("Nhap ma don hang can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int idx = findOrderIndexById(id);
    if (idx == -1) {
        printf("Khong tim thay don hang co ma %s.\n", id);
        return;
    }

    for (int i = idx; i < nOrders - 1; ++i) {
        orders[i] = orders[i + 1];
    }
    nOrders--;

    printf("Da xoa don hang co ma %s.\n", id);
}

void sortOrdersByTotal(int ascending) {
    if (nOrders <= 1) {
        printf("Danh sach khong du de sap xep.\n");
        return;
    }

    for (int i = 0; i < nOrders - 1; ++i) {
        for (int j = i + 1; j < nOrders; ++j) {
            int cond;
            if (ascending)
                cond = orders[i].total > orders[j].total;
            else
                cond = orders[i].total < orders[j].total;

            if (cond) {
                Order tmp = orders[i];
                orders[i] = orders[j];
                orders[j] = tmp;
            }
        }
    }
    printf("Da sap xep danh sach don hang theo tong tien (%s).\n",
           ascending ? "tang dan" : "giam dan");
}

void searchOrderById() {
    if (nOrders == 0) {
        printf("Danh sach don hang rong.\n");
        return;
    }

    char id[20];
    printf("Nhap ma don hang can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int idx = findOrderIndexById(id);
    if (idx == -1) {
        printf("Khong tim thay don hang co ma %s.\n", id);
        return;
    }

    Order o = orders[idx];
    printf("\nThong tin don hang tim thay:\n");
    printf("Ma don hang : %s\n", o.id);
    printf("Ten khach   : %s\n", o.customer);
    printf("Ngay dat    : %02d/%02d/%4d\n", o.date.day, o.date.month, o.date.year);
    printf("Tong tien   : %.2f\n", o.total);
    printf("Trang thai  : %s\n", o.status);
}

