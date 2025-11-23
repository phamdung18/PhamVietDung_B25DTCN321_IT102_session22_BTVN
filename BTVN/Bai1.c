#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student students[100];
    int n = 0;   
    int choice;

    do {
        printf("\n--------MENU-------\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh cua tat ca hoc sinh\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("Nhap so luong hoc sinh muon them: ");
                int add;
                scanf("%d", &add);

                for (int i = 0; i < add; i++) {
                    printf("\nHoc sinh %d:\n", n + 1);
                    printf("Nhap ten: ");
                    fflush(stdin);
                    fgets(students[n].name, sizeof(students[n].name), stdin);

                    printf("Nhap tuoi: ");
                    scanf("%d", &students[n].age);

                    printf("Nhap diem trung binh: ");
                    scanf("%f", &students[n].grade);

                    n++;
                }
                break;
            }

            case 2:
                printf("\n--------DANH SACH HOC SINH--------\n");
                for (int i = 0; i < n; i++) {
                    printf("Hoc sinh %d:\n", i + 1);
                    printf(" Ten: %s", students[i].name);
                    printf(" Tuoi: %d\n", students[i].age);
                    printf(" Diem TB: %.2f\n\n", students[i].grade);
                }
                break;

            case 3:
                if (n == 0) {
                    printf("Chua co du lieu hoc sinh!\n");
                } else {
                    float sum = 0;
                    for (int i = 0; i < n; i++) {
                        sum += students[i].grade;
                    }
                    printf("Diem trung binh cua tat ca hoc sinh = %.2f\n", sum / n);
                }
                break;

            case 0:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

