//
// Created by baoan on 2025/9/15.
//
#include "user.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <conio.h>

User *getUser(int userType) {
    char account[ACCOUNT_LENGTH];
    char password[ACCOUNT_LENGTH];
    User *newUser = (User *) malloc(sizeof(User));
    if (!newUser) {
        perror("allocate memory failed");
        exit(1);
    }
    printf("please input user account:");
    scanf("%s", account);
    printf("please input user password:");
    int len = 0;
    char ch;
    while (1) {
        ch = getch();
        if (ch == '\r') {
            break;
        } else if (ch == 8) {
            if (len > 0) {
                len--;
                printf("\b \b");
            }
        } else if(ch >= 32 && ch <= 126){
            password[len++] = ch;
            printf("*");
        }
    }
    password[len] = '\0';
    printf("\n");
    if (userType == 2) {
        int flag = 1;
        while (flag) {
            printf("please input userType:");
            scanf("%d", &userType);
            if (userType == 1 || userType == 2) {
                flag = 0;
            } else {
                printf("userType can only be 1 or 2\n");
            }
        }
    } else {
        userType = 1;
    }
    newUser->userType = userType;
    strcpy(newUser->account, account);
    strcpy(newUser->password, password);
    return newUser;
}

int userMenu() {
    int selectedNum;
    puts("1.sign in");
    puts("2.sign up");
    puts("3.exit");
    printf("please select a num:");
    scanf("%d", &selectedNum);
    return selectedNum;
}

User* loadUserFromFile(char *filename) {
    User *head = NULL;
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("no file found, will create\n");
        return head;
    }
    char buffer[200];
    while (fgets(buffer, sizeof(buffer), file)) {
        User *node = (User *) malloc(sizeof(User));
        int userType;
        char account[ACCOUNT_LENGTH];
        char password[PASSWORD_LENGTH];
        if (sscanf(buffer, "account=%s password=%s userType=%d",
                   account, password, &userType) == 3) {
            strcpy(node->account, account);
            strcpy(node->password, password);
            node->userType = userType;
            node->next = head;
            head = node;
        } else {
            printf("warning: skip invalid row -> %s\n", buffer);
        }
    }
    fclose(file);
    return head;
}

void saveUserToFile(char *filename, User *head) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("open file failed");
        exit(1);
    }
    User *p = head;
    while (p) {
        char buffer[200];
        snprintf(buffer, sizeof(buffer), "account=%s password=%s userType=%d\n",
                 p->account, p->password, p->userType);
        fputs(buffer, file);
        p = p->next;
    }
    fclose(file);
}

void addUser(User **head, int userType) {
    User *newUser = getUser(userType);
    User *p = *head;
    while (p) {
        if (strcmp(p->account, newUser->account) == 0) {
            perror("duplicated user account not allow to add");
            exit(1);
        }
        p = p->next;
    }
    newUser->next = *head;
    *head = newUser;
    printf("user %s added\n", newUser->account);
}
/**
 * 登录
 * @param head 用户链表头结点
 * @return 0 未注册  1 普通用户  2 管理员用户 3 密码错误
 */
int login(User *head) {
    char account[ACCOUNT_LENGTH];
    char password[ACCOUNT_LENGTH];
    printf("input user account:");
    scanf("%s", account);
    printf("input user password:");
    int len = 0;
    char ch;
    while (1) {
        ch = getch();
        if (ch == '\r') {
            break;
        } else if (ch == 8) {
            if (len > 0) {
                len--;
                printf("\b \b");
            }
        } else if(ch >= 32 && ch <= 126){
            password[len++] = ch;
            printf("*");
        }
    }
    password[len] = '\0';
    printf("\n");
    User *p = head;
    while (p) {
        if (strcmp(p->account, account) == 0) {
            if (strcmp(p->password,password) == 0) {
                printf("login success\n");
                return p->userType;
            } else {
                printf("wrong password\n");
                return 3;
            }
        }
        p = p->next;
    }
    printf("user %s not existed, please confirm account or sign up\n", account);
    return 0;
}

void deleteUserByAccount(User **head) {
    char account[ACCOUNT_LENGTH];
    printf("please input user account:");
    scanf("%s", account);
    User *cur = *head;
    User *pre = NULL;
    while (cur) {
        if (strcmp(cur->account, account) == 0) {
            if (pre) {
                pre->next = cur->next;
            } else {
                *head = cur->next;
            }
            free(cur);
            printf("user %s deleted\n", account);
            return;
        }
        pre = cur;
        cur = cur->next;
    }
    printf("user %s not found\n", account);
}

void updateUserByAccount(User *head) {
    int userType;
    char account[ACCOUNT_LENGTH];
    char password[ACCOUNT_LENGTH];
    printf("please input user account:");
    scanf("%s", account);
    printf("please input user password:");
    int len = 0;
    char ch;
    while (1) {
        ch = getch();
        if (ch == '\r') {
            break;
        } else if (ch == 8) {
            if (len > 0) {
                len--;
                printf("\b \b");
            }
        } else if(ch >= 32 && ch <= 126){
            password[len++] = ch;
            printf("*");
        }
    }
    password[len] = '\0';
    printf("\n");
    printf("please input userType:");
    scanf("%d", &userType);
    User *p = head;
    while (p) {
        if (strcmp(p->account, account) == 0) {
            strcpy(p->account, account);
            strcpy(p->password, password);
            p->userType = userType;
            printf("user %s user updated\n", account);
            return;
        }
        p = p->next;
    }
    printf("user %s not found\n", account);
}

void searchUserByAccount(User *head) {
    char account[ACCOUNT_LENGTH];
    printf("please input user account:");
    scanf("%s", account);
    User *p = head;
    while (p) {
        if (strcmp(p->account,account) == 0) {
            printf("account=%s password=%s userType=%d\n", p->account, p->password, p->userType);
            return;
        }
        p = p->next;
    }
    printf("user %s not found\n", account);
}

void showAllUser(User *head) {
    User *p = head;
    while (p) {
        printf("account=%s password=%s userType=%d\n", p->account, p->password, p->userType);
        p = p->next;
    }
}