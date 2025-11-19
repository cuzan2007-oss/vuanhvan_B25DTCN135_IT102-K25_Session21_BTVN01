#include <stdio.h>
#include <string.h>

struct Product {
    char id[20];
    char name[100];
    float importPrice;
    float sellPrice;
    int quantity;
};

void inputProduct(struct Product *p) {
    getchar();
    printf("Nhap ma san pham: ");
    fgets(p->id, sizeof(p->id), stdin);

    printf("Nhap ten san pham: ");
    fgets(p->name, sizeof(p->name), stdin);

    printf("Gia nhap: ");
    scanf("%f", &p->importPrice);

    printf("Gia ban: ");
    scanf("%f", &p->sellPrice);

    printf("So luong: ");
    scanf("%d", &p->quantity);
}

void displayProduct(struct Product p) {
    printf("Ma SP: %s", p.id);
    printf("Ten SP: %s", p.name);
    printf("Gia nhap: %.2f | Gia ban: %.2f | So luong: %d\n",
           p.importPrice, p.sellPrice, p.quantity);
    printf("---------------------------------------\n");
}

int findProduct(struct Product products[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(products[i].id, id) == 0)
            return i;
    }
    return -1;
}

int main() {
    struct Product products[100];
    int n = 0;
    float revenue = 0; 
    int choice;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (tang so luong neu trung ma)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (tang/giam)\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1: {
            printf("Nhap so luong san pham ban dau: ");
            scanf("%d", &n);

            for (int i = 0; i < n; i++) {
                printf("\nNhap thong tin SP thu %d:\n", i + 1);
                inputProduct(&products[i]);

                revenue -= products[i].quantity * products[i].importPrice;
            }
            break;
        }

        case 2: {
            printf("\n=== DANH SACH SAN PHAM ===\n");
            for (int i = 0; i < n; i++)
                displayProduct(products[i]);
            break;
        }

        case 3: {
            struct Product newP;
            inputProduct(&newP);

            int idx = findProduct(products, n, newP.id);

            if (idx != -1) {
                printf("San pham da ton tai -> Tang so luong\n");
                products[idx].quantity += newP.quantity;

                revenue -= newP.quantity * newP.importPrice;
            } else {
                products[n] = newP;
                n++;

                revenue -= newP.quantity * newP.importPrice;
            }
            break;
        }

        case 4: {
            char id[20];
            getchar();
            printf("Nhap ma san pham can cap nhat: ");
            fgets(id, sizeof(id), stdin);

            int idx = findProduct(products, n, id);

            if (idx == -1) {
                printf("Khong tim thay san pham!\n");
            } else {
                printf("Nhap thong tin moi:\n");
                inputProduct(&products[idx]);
            }
            break;
        }

        case 5: {
            int type;
            printf("1. Tang dan\n2. Giam dan\nLua chon: ");
            scanf("%d", &type);

            for (int i = 0; i < n - 1; i++) {
                for (int j = i + 1; j < n; j++) {
                    if ((type == 1 && products[i].sellPrice > products[j].sellPrice) ||
                        (type == 2 && products[i].sellPrice < products[j].sellPrice)) {
                        struct Product tmp = products[i];
                        products[i] = products[j];
                        products[j] = tmp;
                    }
                }
            }
            printf("Sap xep thanh cong!\n");
            break;
        }

        case 6: {
            char name[100];
            getchar();
            printf("Nhap ten san pham can tim: ");
            fgets(name, sizeof(name), stdin);

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (strstr(products[i].name, name)) {
                    displayProduct(products[i]);
                    found = 1;
                }
            }
            if (!found)
                printf("Khong tim thay san pham!\n");
            break;
        }

        case 7: {
            char id[20];
            getchar();
            printf("Nhap ma san pham can ban: ");
            fgets(id, sizeof(id), stdin);

            int idx = findProduct(products, n, id);

            if (idx == -1) {
                printf("Khong tim thay san pham!\n");
                break;
            }

            if (products[idx].quantity == 0) {
                printf("San pham het hang!\n");
                break;
            }

            int amount;
            printf("Nhap so luong can ban: ");
            scanf("%d", &amount);

            if (amount > products[idx].quantity) {
                printf("Khong con du hang!\n");
            } else {
                products[idx].quantity -= amount;
                revenue += amount * products[idx].sellPrice;
                printf("Ban thanh cong!\n");
            }
            break;
        }

        case 8:
            printf("Doanh thu hien tai: %.2f\n", revenue);
            break;

        case 9:
            printf("Thoat chuong trinh...\n");
            break;

        default:
            printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}

