//
// Created by baoan on 2025/9/15.
//
#ifndef STUDENT_MANAGEMENT_USER_H
#define STUDENT_MANAGEMENT_USER_H

#endif //STUDENT_MANAGEMENT_USER_H

#define ACCOUNT_LENGTH 20
#define PASSWORD_LENGTH 20
// 定义用户结构体：管理员 普通用户
typedef struct User{
    char account[ACCOUNT_LENGTH];
    char password[PASSWORD_LENGTH];
    int userType;
    struct User *next;
} User;

// API: 增删改查

int userMenu();

User* loadUserFromFile(char *filename);

void saveUserToFile(char *filename, User *head);

void addUser(User **head, int userType);

int login(User *head);

void deleteUserByAccount(User **head);

void updateUserByAccount(User *head);

void searchUserByAccount(User *head);

void showAllUser(User *head);
