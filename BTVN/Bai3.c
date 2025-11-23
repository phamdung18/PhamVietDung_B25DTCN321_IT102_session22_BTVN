#include <stdio.h>
#include <string.h>

struct NgaySinh {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct NgaySinh ngaySinh;
    char diaChi[100];
    char dienThoai[20];
};

void nhapSinhVien(struct SinhVien *sv) {
    fflush(stdin);
    printf("Nhap ma sinh vien: ");
    fgets(sv->maSV, sizeof(sv->maSV), stdin);
    sv->maSV[strcspn(sv->maSV, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fgets(sv->hoTen, sizeof(sv->hoTen), stdin);
    sv->hoTen[strcspn(sv->hoTen, "\n")] = '\0';

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv->ngaySinh.ngay, &sv->ngaySinh.thang, &sv->ngaySinh.nam);
    fflush(stdin);

    printf("Nhap dia chi: ");
    fgets(sv->diaChi, sizeof(sv->diaChi), stdin);
    sv->diaChi[strcspn(sv->diaChi, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fgets(sv->dienThoai, sizeof(sv->dienThoai), stdin);
    sv->dienThoai[strcspn(sv->dienThoai, "\n")] = '\0';
}

void hienThiSinhVien(struct SinhVien sv) {
    printf("Ma SV: %s\n", sv.maSV);
    printf("Ho Ten: %s\n", sv.hoTen);
    printf("Ngay Sinh: %02d/%02d/%04d\n", sv.ngaySinh.ngay, sv.ngaySinh.thang, sv.ngaySinh.nam);
    printf("Dia Chi: %s\n", sv.diaChi);
    printf("Dien Thoai: %s\n\n", sv.dienThoai);
}

void sapXepTheoTen(struct SinhVien a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(a[i].hoTen, a[j].hoTen) > 0) {
                struct SinhVien temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}

int main() {
    struct SinhVien ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n--------MENU-------\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien theo ma\n");
        printf("6. Sap xep sinh vien theo ho ten (A-Z)\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1: {
                printf("Nhap so luong sinh vien: ");
                scanf("%d", &n);
                fflush(stdin);

                for (int i = 0; i < n; i++) {
                    printf("\n-- Sinh vien %d --\n", i + 1);
                    nhapSinhVien(&ds[i]);
                }
                break;
            }

            case 2:
                printf("\n---------DANH SACH SINH VIEN---------\n");
                for (int i = 0; i < n; i++) {
                    hienThiSinhVien(ds[i]);
                }
                break;

            case 3:
                printf("\nNhap thong tin sinh vien can them:\n");
                nhapSinhVien(&ds[n]);
                n++;
                break;

            case 4: {
                char maXoa[20];
                fflush(stdin);
                printf("Nhap ma sinh vien can xoa: ");
                fgets(maXoa, sizeof(maXoa), stdin);
                maXoa[strcspn(maXoa, "\n")] = '\0';

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maSV, maXoa) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    for (int i = found; i < n - 1; i++) {
                        ds[i] = ds[i + 1];
                    }
                    n--;
                    printf("Da xoa sinh vien!\n");
                } else {
                    printf("Khong tim thay sinh vien!\n");
                }
                break;
            }

            case 5: {
                char maUpdate[20];
                fflush(stdin);
                printf("Nhap ma sinh vien can cap nhat: ");
                fgets(maUpdate, sizeof(maUpdate), stdin);
                maUpdate[strcspn(maUpdate, "\n")] = '\0';

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maSV, maUpdate) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    printf("Nhap thong tin moi cho sinh vien:\n");
                    nhapSinhVien(&ds[found]);
                    printf("Da cap nhat!\n");
                } else {
                    printf("Khong tim thay sinh vien!\n");
                }
                break;
            }

            case 6:
                sapXepTheoTen(ds, n);
                printf("Da sap xep theo ho ten (A-Z)!\n");
                break;

            case 7: {
                char maTim[20];
                fflush(stdin);
                printf("Nhap ma sinh vien can tim: ");
                fgets(maTim, sizeof(maTim), stdin);
                maTim[strcspn(maTim, "\n")] = '\0';

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maSV, maTim) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    printf("\nThong tin sinh vien tim thay:\n");
                    hienThiSinhVien(ds[found]);
                } else {
                    printf("Khong tim thay sinh vien!\n");
                }
                break;
            }

            case 0:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

