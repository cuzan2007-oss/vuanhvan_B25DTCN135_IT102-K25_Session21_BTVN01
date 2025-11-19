#include <stdio.h>
#include <string.h>

struct Book {
    char id[20];
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void inputBook(struct Book *b) {
    getchar(); 
    printf("Nhap ma sach: ");
    fgets(b->id, sizeof(b->id), stdin);

    printf("Nhap ten sach: ");
    fgets(b->title, sizeof(b->title), stdin);

    printf("Nhap tac gia: ");
    fgets(b->author, sizeof(b->author), stdin);

    printf("Nhap gia tien: ");
    scanf("%f", &b->price);
    getchar();

    printf("Nhap the loai: ");
    fgets(b->category, sizeof(b->category), stdin);
}

void displayBook(struct Book b) {
    printf("Ma sach: %s", b.id);
    printf("Ten sach: %s", b.title);
    printf("Tac gia: %s", b.author);
    printf("Gia tien: %.2f\n", b.price);
    printf("The loai: %s", b.category);
    printf("---------------------------\n");
}

int main() {
    struct Book books[100];
    int n = 0; 
    int choice;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma\n");
        printf("6. Sap xep sach theo gia (tang/giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1: {
                printf("Nhap so luong sach: ");
                scanf("%d", &n);

                for (int i = 0; i < n; i++) {
                    printf("\nNhap sach thu %d:\n", i + 1);
                    inputBook(&books[i]);
                }
                break;
            }

            case 2: {
                printf("\n=== Danh sach sach ===\n");
                for (int i = 0; i < n; i++) {
                    displayBook(books[i]);
                }
                break;
            }

            case 3: {
                int pos;
                if (n >= 100) {
                    printf("Mang day, khong the them!\n");
                    break;
                }

                printf("Nhap vi tri muon them (0 -> %d): ", n);
                scanf("%d", &pos);

                if (pos < 0 || pos > n) {
                    printf("Vi tri khong hop le!\n");
                    break;
                }

                for (int i = n; i > pos; i--) {
                    books[i] = books[i - 1];
                }

                printf("Nhap thong tin sach moi:\n");
                inputBook(&books[pos]);
                n++;

                printf("Them thanh cong!\n");
                break;
            }

            case 4: {
                char delID[20];
                getchar();
                printf("Nhap ma sach can xoa: ");
                fgets(delID, sizeof(delID), stdin);

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(books[i].id, delID) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found == -1) {
                    printf("Khong tim thay ma sach!\n");
                } else {
                    for (int i = found; i < n - 1; i++) {
                        books[i] = books[i + 1];
                    }
                    n--;
                    printf("Xoa thanh cong!\n");
                }
                break;
            }

            case 5: {
                char updateID[20];
                getchar();
                printf("Nhap ma sach can cap nhat: ");
                fgets(updateID, sizeof(updateID), stdin);

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(books[i].id, updateID) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found == -1) {
                    printf("Khong tim thay ma sach!\n");
                } else {
                    printf("Nhap thong tin moi cho sach:\n");
                    inputBook(&books[found]);
                    printf("Cap nhat thanh cong!\n");
                }
                break;
            }

            case 6: {
                int type;
                printf("1. Tang dan\n2. Giam dan\nChon cach sap xep: ");
                scanf("%d", &type);

                for (int i = 0; i < n - 1; i++) {
                    for (int j = i + 1; j < n; j++) {
                        if ((type == 1 && books[i].price > books[j].price) ||
                            (type == 2 && books[i].price < books[j].price)) {
                            struct Book temp = books[i];
                            books[i] = books[j];
                            books[j] = temp;
                        }
                    }
                }

                printf("Sap xep thanh cong!\n");
                break;
            }

            case 7: {
                char searchName[100];
                getchar();
                printf("Nhap ten sach can tim: ");
                fgets(searchName, sizeof(searchName), stdin);

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strstr(books[i].title, searchName) != NULL) {
                        displayBook(books[i]);
                        found = 1;
                    }
                }

                if (!found) {
                    printf("Khong tim thay sach!\n");
                }
                break;
            }

            case 8:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

