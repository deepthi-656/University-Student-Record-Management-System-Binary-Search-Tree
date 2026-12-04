/*
 * University Student Record Management System
 * Binary Search Tree (BST) - C Implementation
 *
 * This C program implements the same core BST operations
 * represented by the web visualizer:
 *   1. Insert
 *   2. Search
 *   3. Delete
 *   4. Inorder traversal
 *   5. Preorder traversal
 *   6. Postorder traversal
 *
 * Compile:
 *   gcc bst.c -o bst
 * Run:
 *   ./bst
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int roll;
    char name[50];
    char course[30];
    float marks;
    struct Student *left;
    struct Student *right;
} Student;

Student* createNode(int roll, const char name[], const char course[], float marks) {
    Student *newNode = (Student*)malloc(sizeof(Student));

    newNode->roll = roll;
    strcpy(newNode->name, name);
    strcpy(newNode->course, course);
    newNode->marks = marks;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Student* insert(Student *root, int roll, const char name[], const char course[], float marks, int *ok) {
    if (root == NULL) {
        *ok = 1;
        return createNode(roll, name, course, marks);
    }

    if (roll < root->roll)
        root->left = insert(root->left, roll, name, course, marks, ok);
    else if (roll > root->roll)
        root->right = insert(root->right, roll, name, course, marks, ok);
    else {
        *ok = 0;
        printf("Roll number already exists.\n");
    }

    return root;
}

Student* search(Student *root, int roll) {
    if (root == NULL || root->roll == roll)
        return root;

    if (roll < root->roll)
        return search(root->left, roll);

    return search(root->right, roll);
}

Student* findMin(Student *root) {
    Student *current = root;

    while (current != NULL && current->left != NULL)
        current = current->left;

    return current;
}

Student* deleteNode(Student *root, int roll) {
    if (root == NULL)
        return root;

    if (roll < root->roll) {
        root->left = deleteNode(root->left, roll);
    }
    else if (roll > root->roll) {
        root->right = deleteNode(root->right, roll);
    }
    else {
        if (root->left == NULL) {
            Student *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            Student *temp = root->left;
            free(root);
            return temp;
        }

        Student *temp = findMin(root->right);

        root->roll = temp->roll;
        strcpy(root->name, temp->name);
        strcpy(root->course, temp->course);
        root->marks = temp->marks;

        root->right = deleteNode(root->right, temp->roll);
    }

    return root;
}

void inorder(Student *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d  %s  %s  %.2f\n",
               root->roll, root->name, root->course, root->marks);
        inorder(root->right);
    }
}

void preorder(Student *root) {
    if (root != NULL) {
        printf("%d  %s  %s  %.2f\n",
               root->roll, root->name, root->course, root->marks);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Student *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d  %s  %s  %.2f\n",
               root->roll, root->name, root->course, root->marks);
    }
}

void freeTree(Student *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    Student *root = NULL;
    int choice, roll;
    char name[50], course[30];
    float marks;
    int ok;

    do {
        printf("\n===== UNIVERSITY STUDENT RECORD SYSTEM =====\n");
        printf("1. Insert Student\n");
        printf("2. Search Student\n");
        printf("3. Delete Student\n");
        printf("4. Inorder Traversal\n");
        printf("5. Preorder Traversal\n");
        printf("6. Postorder Traversal\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                printf("Enter Roll Number: ");
                scanf("%d", &roll);

                printf("Enter Name: ");
                scanf(" %49[^\n]", name);

                printf("Enter Course: ");
                scanf(" %29[^\n]", course);

                printf("Enter Marks: ");
                scanf("%f", &marks);

                ok = 1;
                root = insert(root, roll, name, course, marks, &ok);
                if (ok)
                    printf("Student inserted successfully.\n");
                break;

            case 2: {
                printf("Enter Roll Number to search: ");
                scanf("%d", &roll);

                Student *result = search(root, roll);

                if (result != NULL) {
                    printf("\nStudent Found\n");
                    printf("Roll No: %d\n", result->roll);
                    printf("Name: %s\n", result->name);
                    printf("Course: %s\n", result->course);
                    printf("Marks: %.2f\n", result->marks);
                } else {
                    printf("Student not found.\n");
                }
                break;
            }

            case 3:
                printf("Enter Roll Number to delete: ");
                scanf("%d", &roll);

                if (search(root, roll) != NULL) {
                    root = deleteNode(root, roll);
                    printf("Student deleted successfully.\n");
                } else {
                    printf("Student not found.\n");
                }
                break;

            case 4:
                printf("\n--- Inorder: Ascending Roll Numbers ---\n");
                inorder(root);
                break;

            case 5:
                printf("\n--- Preorder ---\n");
                preorder(root);
                break;

            case 6:
                printf("\n--- Postorder ---\n");
                postorder(root);
                break;

            case 7:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 7);

    freeTree(root);
    return 0;
}
