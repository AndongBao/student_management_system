//
// Created by baoan on 2025/9/15.
//
#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

Student *getStudent() {
    char name[NAME_LENGTH];
    Student *newStudent = (Student *) malloc(sizeof(Student));
    if (!newStudent) {
        perror("allocate memory failed");
        exit(1);
    }
    printf("please input new student info:");
    scanf("%d %s %d", &newStudent->id, name, &newStudent->age);
    strcpy(newStudent->name, name);
    return newStudent;
}

int studentMenu(int userType) {
    int num;
    if (userType == 1) {
        // 普通用户
        puts("1.search  student information\n"
             "9.exit");
    } else {
        puts("1.search  student information\n"
             "2.add  student information\n"
             "3.update  student information\n"
             "4.delete  student information\n"
             "5.add  user account\n"
             "6.update  user account\n"
             "7.delete  user account\n"
             "8.search  user account\n"
             "9.exit");
    }
    printf("select a number:");
    scanf("%d", &num);
    if (userType == 1) {
        while (!(num == 1 || num == 9)) {
            puts("inputNum is not correct, please input again");
            printf("select a number:");
            scanf("%d", &num);
        }
    } else {
        while (!(num == 1 || num == 2 || num == 3 || num == 4 || num == 5 || num == 6
                 || num == 7 || num == 8 || num == 9)) {
            puts("inputNum is not correct, please input again");
            printf("select a number:");
            scanf("%d", &num);
        }
    }
    return num;
}

int studentSubMenu(int userType) {
    int num;
    if (userType == 1) {
        // 普通用户
        puts("1.search by name\n"
             "2.search by id\n"
             "3.return");
    } else {
        puts("0.search all\n"
             "1.search by name\n"
             "2.search by id\n"
             "3.return");
    }
    printf("select a number:");
    scanf("%d", &num);
    if (userType == 1) {
        while (!(num == 1 || num == 2 || num == 3)) {
            puts("inputNum is not correct, please input again");
            printf("select a number:");
            scanf("%d", &num);
        }
    } else {
        while (!(num == 0 || num == 1 || num == 2 || num == 3)) {
            puts("inputNum is not correct, please input again");
            printf("select a number:");
            scanf("%d", &num);
        }
    }
    return num;
}

void saveStudentToFile(char *filename, Student *head) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("open file failed");
        exit(1);
    }
    Student *p = head;
    while (p) {
        char buffer[200];
        snprintf(buffer, sizeof(buffer), "id=%d name=%s age=%d\n", p->id, p->name, p->age);
        fputs(buffer, file);
        p = p->next;
    }
    fclose(file);
}

Student* loadStudentFromFile(char *filename) {
    Student *head = NULL;
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("no file found, will create\n");
        return head;
    }
    char buffer[200];
    while (fgets(buffer, sizeof(buffer), file)) {
        Student *node = (Student*)malloc(sizeof(Student));
        int id,age;
        char name[NAME_LENGTH];
        if (sscanf(buffer, "id=%d name=%s age=%d", &id, name, &age) == 3) {
            node->id = id;
            strcpy(node->name, name);
            node->age = age;
            node->next = head;
            head = node;
        } else {
            printf("warning: skip invalid row -> %s\n", buffer);
        }
    }
    fclose(file);
    return head;
}

void addStudent(Student **head) {
    Student *newStudent = getStudent();
    Student *p = *head;
    while (p) {
        if (p->id == newStudent->id) {
            perror("duplicated student id not allow to add");
            exit(1);
        }
        p = p->next;
    }
    newStudent->next = *head;
    *head = newStudent;
    printf("id %d student added\n", newStudent->id);
}

void deleteStudentById(Student **head) {
    int id;
    printf("please input student id:");
    scanf("%d", &id);
    Student *cur = *head;
    Student *pre = NULL;
    while (cur) {
        if (cur->id == id) {
            if(pre) {
                pre->next = cur->next;
            } else {
                *head = cur->next;
            }
            free(cur);
            printf("id %d student info deleted\n", id);
            return;
        }
        pre = cur;
        cur = cur->next;
    }
    printf("student id %d not found\n", id);
}

void updateStudentById(Student *head) {
    int id,age;
    char name[NAME_LENGTH];
    printf("please input new student info:");
    scanf("%d %s %d", &id, name, &age);
    Student *p = head;
    while (p) {
        if (p->id == id) {
            strcpy(p->name, name);
            p->age = age;
            printf("id %d student info updated\n", id);
            return;
        }
        p = p->next;
    }
    printf("student id %d not found\n", id);
}

void searchStudentById(Student *head) {
    int inputId;
    printf("please input student id:");
    scanf("%d", &inputId);
    Student *p = head;
    while (p) {
        if (p->id == inputId) {
            printf("id=%d name=%s age=%d\n", p->id, p->name, p->age);
            return;
        }
        p = p->next;
    }
    printf("student id %d not found\n", inputId);
}

void searchStudentByName(Student *head) {
    char inputName[NAME_LENGTH];
    printf("please input student name:");
    scanf("%s", inputName);
    Student *p = head;
    bool flag = false;
    while (p) {
        if (strcmp(p->name, inputName) == 0) {
            printf("id=%d name=%s age=%d\n", p->id, p->name, p->age);
            flag = true;
        }
        p = p->next;
    }
    if (!flag) {
        printf("student name %s not found\n", inputName);
    }
}

void showAllStudent(Student *head) {
    Student *p = head;
    while (p) {
        printf("id=%d name=%s age=%d\n", p->id, p->name, p->age);
        p = p->next;
    }
}