#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Account {
    char accountId[20];
    char fullName[50];
    char phone[15];
    double balance;
    int status;
};

struct Transaction {
    char transId[20];
    char senderId[20];
    char receiverId[20];
    double amount;
    char type[10];
    char date[20];
};

struct Account accounts[100];
int accountCount = 0;

// ham kiem tra chuoi rong
int isEmpty(char *s) {
    return s[0] == '\0';
}

void addAccount() {
    struct Account acc;
    printf("\nThem tai khoan\n");

    // nhap ID, khong de trong va khong trung
    while (1) {
        printf("Vui long nhap ID tai khoan cua ban : ");
        fgets(acc.accountId, sizeof(acc.accountId), stdin);
        acc.accountId[strcspn(acc.accountId, "\n")] = '\0';

        if (isEmpty(acc.accountId)) {
            printf(">> ID khong duoc de trong!\n");
            continue;
        }

        int duplicate = 0;
        for (int i = 0; i < accountCount; i++) {
            if (strcmp(accounts[i].accountId, acc.accountId) == 0) {
                duplicate = 1;
                break;
            }
        }

        if (duplicate) {
            printf(">> ID da duoc su dung! Moi nhap lai\n");
        } else break;
    }

    // nhap ten
    while (1) {
        printf("Vui long nhap ho va ten cua ban : ");
        fgets(acc.fullName, sizeof(acc.fullName), stdin);
        acc.fullName[strcspn(acc.fullName, "\n")] = '\0';

        if (isEmpty(acc.fullName)) {
            printf(">> Ho ten khong duoc de trong!\n");
        } else break;
    }

    // nhap sdt
    while (1) {
        printf("Vui long nhap so dien thoai cua ban : ");
        fgets(acc.phone, sizeof(acc.phone), stdin);
        acc.phone[strcspn(acc.phone, "\n")] = '\0';

        if (isEmpty(acc.phone)) {
            printf(">> So dien thoai khong duoc de trong!\n");
        } else break;
    }

    acc.balance = 0;
    acc.status = 1;

    accounts[accountCount] = acc;
    accountCount++;

    printf("Them tai khoan thanh cong\n");
}

void updateAccount() {
    char ID[20];
    printf("Cap nhat thong tin tai khoan \n");

    // nhap ID, khong de trong
    while (1) {
        printf("Nhap ID tai khoan can cap nhat: ");
        fgets(ID, sizeof(ID), stdin);
        ID[strcspn(ID, "\n")] = '\0';

        if (isEmpty(ID)) {
            printf(">> ID khong duoc de trong!\n");
        } else break;
    }

    int found = -1;
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountId, ID) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay tai khoan voi ID nay!\n");
        return;
    }

    // in thong tin hien tai
    printf("\nThong tin hien tai:\n");
    printf("Ten: %s\n", accounts[found].fullName);
    printf("So dien thoai: %s\n", accounts[found].phone);

    // nhap ten moi
    while (1) {
        printf("Nhap ten moi: ");
        fgets(accounts[found].fullName, sizeof(accounts[found].fullName), stdin);
        accounts[found].fullName[strcspn(accounts[found].fullName, "\n")] = '\0';

        if (isEmpty(accounts[found].fullName)) {
            printf(">> Ten moi khong duoc de trong!\n");
        } else break;
    }

    // nhap sdt moi
    while (1) {
        printf("Nhap so dien thoai moi: ");
        fgets(accounts[found].phone, sizeof(accounts[found].phone), stdin);
        accounts[found].phone[strcspn(accounts[found].phone, "\n")] = '\0';

        if (isEmpty(accounts[found].phone)) {
            printf(">> SDT moi khong duoc de trong!\n");
        } else break;
    }

    printf("Cap nhat thanh cong!\n");
}

int main() {
    int choice;
    char input[50];

    while (1) {
        printf("\n  ----------QuanLyNganHang----------\n");
        printf(" I     1.Them Tai Khoan             I\n");
        printf(" I     2.Cap Nhat Thong Tin         I\n");
        printf(" I     3.Quan Ly Trang Thai         I\n");
        printf(" I     4.Tra Cuu                    I\n");
        printf(" I     5.Danh Sach                  I\n");
        printf(" I     6.Sap Xep Danh Sach          I\n");
        printf(" I     7.Giao Dich Chuyen Khoan     I\n");
        printf(" I     8.Lich Su Giao Dich          I\n");
        printf(" I     9.Thoat                      I\n");
        printf("  ----------------------------------\n");
        printf("Nhap su lua chon cua ban: ");

        fgets(input, sizeof(input), stdin);

        if (input[0] == '\n') {
            printf(">> Lua chon khong duoc de trong!\n");
            continue;
        }

        int valid = 1;
        for (int i = 0; i < strlen(input) - 1; i++) {
            if (input[i] < '0' || input[i] > '9') valid = 0;
        }

        if (!valid) {
            printf(">> Lua chon phai la so!\n");
            continue;
        }

        choice = atoi(input);

        if (choice < 1 || choice > 9) {
            printf(">Lua chon khong hop le! Chi nhap tu 1-9.\n");
            continue;
        }

        printf("Ban da chon: %d\n", choice);

        switch (choice) {
            case 1:
                addAccount();
                break;

            case 2:
                updateAccount();
                break;

            case 9:
                printf("Thoat chuong trinh...\n");
                return 0;

            default:
                printf("Nhap lua chon khong hop le\n");
                break;
        }
    }
}


