//
// Created by baoan on 2025/9/15.
//

#ifndef STUDENT_MANAGEMENT_STUDENT_H
#define STUDENT_MANAGEMENT_STUDENT_H

#endif //STUDENT_MANAGEMENT_STUDENT_H

#define NAME_LENGTH 20
// 定义学生结构体
typedef struct Student {
    int id;
    char name[NAME_LENGTH];
    int age;
    struct Student *next;
} Student;

// API: 增删改查

int studentMenu(int userType);

int studentSubMenu(int userType);

void saveStudentToFile(char *filename, Student *head);

Student* loadStudentFromFile(char *filename);

void addStudent(Student **head);

void deleteStudentById(Student **head);

void updateStudentById(Student *head);

void searchStudentById(Student *head);

void searchStudentByName(Student *head);

void showAllStudent(Student *head);