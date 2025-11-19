#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define ID_LEN 10
#define NAME_LEN 100
#define AUTHOR_LEN 50
#define GENRE_LEN 30

struct Book {
    char maSach[ID_LEN];
    char tenSach[NAME_LEN];
    char tacGia[AUTHOR_LEN];
    float giaTien;
    char theLoai[GENRE_LEN];
};

void displayMenu();
void clearInputBuffer();
int timIndexTheoMa(struct Book books[], int count, const char *maSach);
void swapBooks(struct Book *a, struct Book *b);

void nhapSach(struct Book books[], int *count);
void hienThiSach(struct Book books[], int count);
void themSach(struct Book books[], int *count);
void xoaSach(struct Book books[], int *count);
void capNhatSach(struct Book books[], int count);
void sapXepSach(struct Book books[], int count);
void timKiemSachTheoTen(struct Book books[], int count);


int main() {
    struct Book books[MAX_SIZE];
    int count = 0; 
    int choice;

    do {
        displayMenu();
        printf("\nLua chon cua ban: ");
        if (scanf("%d", &choice) != 1) {
            choice = 0; 
        }
        clearInputBuffer(); 

        switch (choice) {
            case 1: nhapSach(books, &count); break;
            case 2: hienThiSach(books, count); break;
            case 3: themSach(books, &count); break;
            case 4: xoaSach(books, &count); break;
            case 5: capNhatSach(books, count); break;
            case 6: sapXepSach(books, count); break;
            case 7: timKiemSachTheoTen(books, count); break;
            case 8: printf("\n--- Chuong trinh ket thuc. Tam biet! ---\n"); break;
            default: printf("\nLoi: Lua chon khong hop le. Vui long chon lai.\n"); break;
        }
        if (choice != 8) {
            printf("\nNhan ENTER de tiep tuc...");
            clearInputBuffer();
        }
    } while (choice != 8);

    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void displayMenu() {
    printf("\n================= MENU QUAN LY SACH =================\n");
    printf("1. Nhap so luong va thong tin sach.\n");
    printf("2. Hien thi thong tin sach.\n");
    printf("3. Them sach vao vi tri.\n");
    printf("4. Xoa sach theo ma sach.\n");
    printf("5. Cap nhat thong tin sach theo ma sach.\n");
    printf("6. Sap xep sach theo gia (tang/giam).\n");
    printf("7. Tim kiem sach theo ten sach.\n");
    printf("8. Thoat\n");
    printf("=====================================================\n");
}

int timIndexTheoMa(struct Book books[], int count, const char *maSach) {
    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].maSach, maSach) == 0) {
            return i;
        }
    }
    return -1;
}

void swapBooks(struct Book *a, struct Book *b) {
    struct Book temp = *a;
    *a = *b;
    *b = temp;
}

void nhapSach(struct Book books[], int *count) {
    int n, i;
    printf("Nhap so luong sach muon nhap them: ");
    if (scanf("%d", &n) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer(); 

    if (*count + n > MAX_SIZE) {
        printf("Loi: So luong vuot qua kha nang luu tru toi da (%d).\n", MAX_SIZE);
        return;
    }

    for (i = 0; i < n; i++) {
        printf("\n--- Nhap thong tin sach thu %d ---\n", *count + 1);
        printf("  Ma sach: "); 
        scanf("%s", books[*count].maSach); clearInputBuffer();
        printf("  Ten sach: ");
        fgets(books[*count].tenSach, NAME_LEN, stdin);
        books[*count].tenSach[strcspn(books[*count].tenSach, "\n")] = 0; 

        printf("  Tac gia: ");
        fgets(books[*count].tacGia, AUTHOR_LEN, stdin);
        books[*count].tacGia[strcspn(books[*count].tacGia, "\n")] = 0;

        printf("  Gia tien: ");
        if (scanf("%f", &books[*count].giaTien) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
        clearInputBuffer();
        
        printf("  The loai: ");
        scanf("%s", books[*count].theLoai); clearInputBuffer();

        (*count)++;
    }
    printf("\nDa nhap thanh cong %d cuon sach.\n", n);
}

void hienThiSach(struct Book books[], int count) {
    if (count == 0) {
        printf("Danh sach rong. Vui long nhap sach truoc.\n");
        return;
    }

    printf("\n====================== DANH SACH SACH ======================\n");
    printf("%-5s|%-10s|%-30s|%-20s|%-10s|%-15s\n", "STT", "MA SACH", "TEN SACH", "TAC GIA", "GIA", "THE LOAI");
    printf("------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d|%-10s|%-30s|%-20s|%-10.2f|%-15s\n", 
               i + 1, books[i].maSach, books[i].tenSach, books[i].tacGia, books[i].giaTien, books[i].theLoai);
    }
    printf("================================================================================================\n");
}

void themSach(struct Book books[], int *count) {
    if (*count >= MAX_SIZE) { printf("Loi: Danh sach da day.\n"); return; }
    int pos;
    printf("Nhap vi tri muon them sach (tu 1 den %d): ", *count + 1);
    if (scanf("%d", &pos) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer(); 

    if (pos < 1 || pos > *count + 1) { printf("Loi: Vi tri khong hop le.\n"); return; }
    for (int i = *count; i >= pos; i--) { books[i] = books[i - 1]; }

    printf("\n--- Nhap thong tin sach moi ---\n");
    printf("  Ma sach: "); 
    scanf("%s", books[pos - 1].maSach); clearInputBuffer();
    printf("  Ten sach: ");
    fgets(books[pos - 1].tenSach, NAME_LEN, stdin);
    books[pos - 1].tenSach[strcspn(books[pos - 1].tenSach, "\n")] = 0; 
    printf("  Tac gia: ");
    fgets(books[pos - 1].tacGia, AUTHOR_LEN, stdin);
    books[pos - 1].tacGia[strcspn(books[pos - 1].tacGia, "\n")] = 0;
    printf("  Gia tien: ");
    if (scanf("%f", &books[pos - 1].giaTien) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();
    printf("  The loai: ");
    scanf("%s", books[pos - 1].theLoai); clearInputBuffer();

    (*count)++;
    printf("\nDa them sach thanh cong tai vi tri %d.\n", pos);
}

void xoaSach(struct Book books[], int *count) {
    char ma[ID_LEN];
    printf("Nhap MA SACH muon xoa: ");
    scanf("%s", ma); clearInputBuffer();

    int index = timIndexTheoMa(books, *count, ma);

    if (index == -1) { printf("Loi: Khong tim thay sach voi Ma sach \"%s\".\n", ma); return; }

    for (int i = index; i < *count - 1; i++) { books[i] = books[i + 1]; }

    (*count)--;
    printf("Da xoa sach co Ma \"%s\" thanh cong.\n", ma);
}

void capNhatSach(struct Book books[], int count) {
    char ma[ID_LEN];
    printf("Nhap MA SACH muon cap nhat: ");
    scanf("%s", ma); clearInputBuffer();

    int index = timIndexTheoMa(books, count, ma);

    if (index == -1) { printf("Loi: Khong tim thay sach voi Ma sach \"%s\".\n", ma); return; }

    printf("\n--- Cap nhat thong tin sach co Ma \"%s\" ---\n", ma);
    
    printf("  Ten sach moi (hien tai: %s): ", books[index].tenSach);
    fgets(books[index].tenSach, NAME_LEN, stdin);
    books[index].tenSach[strcspn(books[index].tenSach, "\n")] = 0; 
    
    printf("  Tac gia moi (hien tai: %s): ", books[index].tacGia);
    fgets(books[index].tacGia, AUTHOR_LEN, stdin);
    books[index].tacGia[strcspn(books[index].tacGia, "\n")] = 0;
    
    printf("  Gia tien moi (hien tai: %.2f): ", books[index].giaTien);
    if (scanf("%f", &books[index].giaTien) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();
    
    printf("  The loai moi (hien tai: %s): ", books[index].theLoai);
    scanf("%s", books[index].theLoai); clearInputBuffer();

    printf("\nCap nhat sach thanh cong.\n");
}

void sapXepSach(struct Book books[], int count) {
    if (count <= 1) { printf("Khong can sap xep.\n"); return; }
    
    int order;
    printf("Chon kieu sap xep (1: Tang dan, 2: Giam dan): ");
    if (scanf("%d", &order) != 1) { printf("Nhap khong hop le.\n"); clearInputBuffer(); return; }
    clearInputBuffer();

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int condition;
            if (order == 1) { 
                condition = (books[i].giaTien > books[j].giaTien);
            } else if (order == 2) { 
                condition = (books[i].giaTien < books[j].giaTien);
            } else {
                printf("Loi: Lua chon khong hop le. Sap xep bi huy.\n");
                return;
            }

            if (condition) { swapBooks(&books[i], &books[j]); }
        }
    }
    printf("Da sap xep sach thanh cong theo gia.\n");
    hienThiSach(books, count);
}

void timKiemSachTheoTen(struct Book books[], int count) {
    char searchName[NAME_LEN];
    printf("Nhap TEN SACH (hoac mot phan ten) can tim: ");
    fgets(searchName, NAME_LEN, stdin);
    searchName[strcspn(searchName, "\n")] = 0; 

    int foundCount = 0;
    
    printf("\n--- Ket qua tim kiem theo ten sach \"%s\" ---\n", searchName);
    printf("%-5s|%-10s|%-30s|%-20s|%-10s|%-15s\n", "STT", "MA SACH", "TEN SACH", "TAC GIA", "GIA", "THE LOAI");
    printf("------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        if (strstr(books[i].tenSach, searchName) != NULL) {
            printf("%-5d|%-10s|%-30s|%-20s|%-10.2f|%-15s\n", 
                   i + 1, books[i].maSach, books[i].tenSach, books[i].tacGia, books[i].giaTien, books[i].theLoai);
            foundCount++;
        }
    }

    if (foundCount == 0) {
        printf("Khong tim thay cuon sach nao.\n");
    }
}
