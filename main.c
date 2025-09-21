#include <stdio.h>
#include <stdlib.h>
#include "student.h"
#include "user.h"

#define STUDENT_FILE "students.dat"
#define USER_FILE "users.dat"
#define NAME_LENGTH 20

void submenu(Student*, int);

void userSubMenu(User*);

int main() {
    // 启动
    puts("*******************************************************************************\n"
         "*********************Student Information Management System*********************\n"
         "*******************************************************************************");
    // 从文件中读取用户和学生信息到内存
    User *userHead = loadUserFromFile(USER_FILE);
    Student *studentHead = loadStudentFromFile(STUDENT_FILE);
    // 登陆注册
    int flag = 1;
    int userType;
    while (flag) {
        int num = userMenu();
        switch (num) {
            case 1: {
                userType = login(userHead);
                if (userType == 1 || userType == 2) {
                    flag = 0;
                }
                break;
            }
            case 2:
                addUser(&userHead, userType);
                break;
            case 3:
                exit(0);
            default:
                printf("input num is not correct, please input again\n");
        }
    }
    // 展示菜单：根据用户权限展示不同菜单
    while (1) {
        int selectedNum = studentMenu(userType);
        switch (selectedNum) {
            case 1:
                submenu(studentHead, userType);
                break;
            case 2:
                addStudent(&studentHead);
                break;
            case 3:
                updateStudentById(studentHead);
                break;
            case 4:
                deleteStudentById(&studentHead);
                break;
            case 5:
                addUser(&userHead,userType);
                break;
            case 6:
                updateUserByAccount(userHead);
                break;
            case 7:
                deleteUserByAccount(&userHead);
                break;
            case 8:
                userSubMenu(userHead);
                break;
            case 9:
                // 退出：把内存中的数据保存到文件
                saveUserToFile(USER_FILE, userHead);
                saveStudentToFile(STUDENT_FILE, studentHead);
                exit(0);
            default:
                printf("input num not correct");
        }
    }
}

void submenu(Student *head, int userType) {
    while (1) {
        int searchSelectNum = studentSubMenu(userType);
        switch (searchSelectNum) {
            case 0:
                showAllStudent(head);
                break;
            case 1:
                searchStudentByName(head);
                break;
            case 2:
                searchStudentById(head);
                break;
            case 3:
                return;
            default:
                printf("input num not correct");
        }
    }
}

void userSubMenu(User *userHead) {
    int num;
    while (1) {
        puts("1.search user by account\n"
             "2.show all user\n"
             "3.return");
        printf("select a number:");
        scanf("%d", &num);
        switch (num) {
            case 1:
                searchUserByAccount(userHead);
                break;
            case 2:
                showAllUser(userHead);
                break;
            case 3:
                return;
            default:
                printf("input num not correct");
        }
    }
}
