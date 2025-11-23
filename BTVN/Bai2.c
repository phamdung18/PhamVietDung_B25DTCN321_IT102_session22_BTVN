#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

int main() {
    struct Contact contacts[100];
    int n = 0;   
    int choice;

    do {
        printf("\n-------MENU-------\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        fflush(stdin);

        switch (choice) {
            case 1: {
                printf("\nNhap ten: ");
                fgets(contacts[n].name, sizeof(contacts[n].name), stdin);
                contacts[n].name[strcspn(contacts[n].name, "\n")] = '\0';

                printf("Nhap so dien thoai: ");
                fgets(contacts[n].phoneNumber, sizeof(contacts[n].phoneNumber), stdin);
                contacts[n].phoneNumber[strcspn(contacts[n].phoneNumber, "\n")] = '\0';

                printf("Nhap email: ");
                fgets(contacts[n].email, sizeof(contacts[n].email), stdin);
                contacts[n].email[strcspn(contacts[n].email, "\n")] = '\0';

                n++;
                printf("Da them lien he!\n");
                break;
            }

            case 2:
                printf("\n---------DANH BA LIEN HE--------\n");
                for (int i = 0; i < n; i++) {
                    printf("Lien he %d:\n", i + 1);
                    printf(" Ten: %s\n", contacts[i].name);
                    printf(" SÐT: %s\n", contacts[i].phoneNumber);
                    printf(" Email: %s\n\n", contacts[i].email);
                }
                break;

            case 3: {
                char searchName[50];
                printf("\nNhap ten can tim: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = '\0';

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(contacts[i].name, searchName) == 0) {
                        printf("\nTim thay lien he:\n");
                        printf(" Ten: %s\n", contacts[i].name);
                        printf(" SÐT: %s\n", contacts[i].phoneNumber);
                        printf(" Email: %s\n", contacts[i].email);
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    printf("Khong tim thay lien he!\n");
                break;
            }

            case 4: {
                char deleteName[50];
                printf("\nNhap ten can xoa: ");
                fgets(deleteName, sizeof(deleteName), stdin);
                deleteName[strcspn(deleteName, "\n")] = '\0';

                int found = 0;
                for (int i = 0; i < n; i++) {
                    if (strcmp(contacts[i].name, deleteName) == 0) {
                        found = 1;
                        for (int j = i; j < n - 1; j++) {
                            contacts[j] = contacts[j + 1];
                        }
                        n--;
                        printf("Da xoa lien he!\n");
                        break;
                    }
                }
                if (!found)
                    printf("Khong tim thay lien he de xoa!\n");
                break;
            }

            case 0:
                printf("Dang thoat...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

