#include <stdio.h>
#include <string.h>

struct Ngay {
    int ngay;
    int thang;
    int nam;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Ngay ngayDat;
    float tongTien;
    char trangThai[30];   
};

void nhapDonHang(struct DonHang *dh) {
    fflush(stdin);

    printf("Nhap ma don hang: ");
    fgets(dh->maDH, sizeof(dh->maDH), stdin);
    dh->maDH[strcspn(dh->maDH, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fgets(dh->tenKH, sizeof(dh->tenKH), stdin);
    dh->tenKH[strcspn(dh->tenKH, "\n")] = '\0';

    printf("Nhap ngay dat hang (ngay thang nam): ");
    scanf("%d %d %d", &dh->ngayDat.ngay, &dh->ngayDat.thang, &dh->ngayDat.nam);

    printf("Nhap tong tien: ");
    scanf("%f", &dh->tongTien);
    fflush(stdin);

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(dh->trangThai, sizeof(dh->trangThai), stdin);
    dh->trangThai[strcspn(dh->trangThai, "\n")] = '\0';
}

void hienThiDonHang(struct DonHang dh) {
    printf("Ma DH: %s\n", dh.maDH);
    printf("Ten KH: %s\n", dh.tenKH);
    printf("Ngay Dat: %02d/%02d/%04d\n", dh.ngayDat.ngay, dh.ngayDat.thang, dh.ngayDat.nam);
    printf("Tong Tien: %.2f\n", dh.tongTien);
    printf("Trang Thai: %s\n\n", dh.trangThai);
}

void sapXepTheoTongTien(struct DonHang a[], int n, int tangDan) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((tangDan && a[i].tongTien > a[j].tongTien) ||
                (!tangDan && a[i].tongTien < a[j].tongTien)) {
                struct DonHang temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
}

int main() {
    struct DonHang ds[100];
    int n = 0;
    int choice;

    do {
        printf("\n--------MENU QUAN LY DON HANG--------\n");
        printf("1. Nhap don hang\n");
        printf("2. Hien thi danh sach don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("\nNhap thong tin don hang:\n");
                nhapDonHang(&ds[n]);
                n++;
                break;

            case 2:
                printf("\n--------DANH SACH DON HANG-------\n");
                for (int i = 0; i < n; i++) {
                    hienThiDonHang(ds[i]);
                }
                break;

            case 3: {
                char maUpdate[20];
                fflush(stdin);
                printf("Nhap ma don hang can cap nhat: ");
                fgets(maUpdate, sizeof(maUpdate), stdin);
                maUpdate[strcspn(maUpdate, "\n")] = '\0';

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maDH, maUpdate) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    printf("Nhap trang thai moi: ");
                    fgets(ds[found].trangThai, sizeof(ds[found].trangThai), stdin);
                    ds[found].trangThai[strcspn(ds[found].trangThai, "\n")] = '\0';
                    printf("Da cap nhat!\n");
                } else {
                    printf("Khong tim thay don hang!\n");
                }
                break;
            }

            case 4: {
                char maXoa[20];
                fflush(stdin);
                printf("Nhap ma don hang can xoa: ");
                fgets(maXoa, sizeof(maXoa), stdin);
                maXoa[strcspn(maXoa, "\n")] = '\0';

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maDH, maXoa) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    for (int i = found; i < n - 1; i++) {
                        ds[i] = ds[i + 1];
                    }
                    n--;
                    printf("Da xoa don hang!\n");
                } else {
                    printf("Khong tim thay don hang!\n");
                }
                break;
            }

            case 5: {
                int k;
                printf("\n1. Tang dan\n2. Giam dan\nChon kieu sap xep: ");
                scanf("%d", &k);

                if (k == 1) {
                    sapXepTheoTongTien(ds, n, 1);
                    printf("Da sap xep tang dan!\n");
                } else if (k == 2) {
                    sapXepTheoTongTien(ds, n, 0);
                    printf("Da sap xep giam dan!\n");
                } else {
                    printf("Lua chon khong hop le!\n");
                }
                break;
            }

            case 6: {
                char maTim[20];
                fflush(stdin);
                printf("Nhap ma don hang can tim: ");
                fgets(maTim, sizeof(maTim), stdin);
                maTim[strcspn(maTim, "\n")] = '\0';

                int found = -1;
                for (int i = 0; i < n; i++) {
                    if (strcmp(ds[i].maDH, maTim) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    printf("\nThong tin don hang tim thay:\n");
                    hienThiDonHang(ds[found]);
                } else {
                    printf("Khong tim thay don hang!\n");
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

