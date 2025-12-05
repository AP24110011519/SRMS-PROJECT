#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUD_FILE "student_records.txt"
#define LOGIN_FILE "users.txt"
#define TMP_FILE "temp_records.txt"

typedef struct {
    int rollNo;
    char fullName[40];
    float marks;
} Student;

char role[20], user[30];

// Utility
int fileExists(const char *fname) {
    FILE *f = fopen(fname, "r");
    if (f) { fclose(f); return 1; }
    return 0;
}

void pause() {
    printf("\nPress Enter to continue...");
    getchar();
}

// Role selection
void selectRole() {
    int choice;
    printf("\n===== ROLE MENU =====\n");
    printf("1. Admin\n2. Teacher\n3. Student\n4. Guest\n");
    printf("Enter choice: ");
    scanf("%d", &choice); getchar();

    switch(choice) {
        case 1: strcpy(role, "admin"); break;
        case 2: strcpy(role, "teacher"); break;
        case 3: strcpy(role, "student"); break;
        case 4: strcpy(role, "guest"); break;
        default: printf("Invalid role.\n"); exit(0);
    }
}

// Login
int login() {
    char u[30], p[30], fu[30], fp[30], fr[20];
    FILE *fpCreds;

    if (!fileExists(LOGIN_FILE)) {
        printf("Login file missing.\n");
        return 0;
    }

    fpCreds = fopen(LOGIN_FILE, "r");
    if (!fpCreds) return 0;

    printf("\n===== %s LOGIN =====\n", role);
    printf("Username: "); scanf("%29s", u);
    printf("Password: "); scanf("%29s", p); getchar();

    while (fscanf(fpCreds, "%29s %29s %19s", fu, fp, fr) == 3) {
        if (strcmp(u, fu)==0 && strcmp(p, fp)==0 && strcmp(fr, role)==0) {
            strcpy(user, u);
            fclose(fpCreds);
            return 1;
        }
    }
    fclose(fpCreds);
    return 0;
}

// CRUD
void addStudent() {
    Student s;
    FILE *fp = fopen(STUD_FILE, "a");
    if (!fp) { printf("Error opening file.\n"); return; }

    printf("Roll No: "); scanf("%d", &s.rollNo);
    printf("Name: "); scanf("%39s", s.fullName);
    printf("Marks: "); scanf("%f", &s.marks); getchar();

    fprintf(fp, "%d %s %.2f\n", s.rollNo, s.fullName, s.marks);
    fclose(fp);
    printf("Student added.\n");
    pause();
}

void displayStudents() {
    Student s;
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) { printf("No records.\n"); pause(); return; }

    printf("\nRoll   Name                Marks\n");
    printf("---------------------------------\n");
    while (fscanf(fp, "%d %39s %f", &s.rollNo, s.fullName, &s.marks) == 3) {
        printf("%-5d %-18s %.2f\n", s.rollNo, s.fullName, s.marks);
    }
    fclose(fp);
    pause();
}

void searchStudent() {
    Student s;
    int id, found=0;
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) { printf("No records.\n"); pause(); return; }

    printf("Enter Roll No to search: "); scanf("%d", &id); getchar();
    while (fscanf(fp, "%d %39s %f", &s.rollNo, s.fullName, &s.marks) == 3) {
        if (s.rollNo == id) {
            printf("Found: %d %s %.2f\n", s.rollNo, s.fullName, s.marks);
            found=1; break;
        }
    }
    if (!found) printf("Not found.\n");
    fclose(fp);
    pause();
}

void updateStudent() {
    Student s;
    int id, found=0;
    FILE *fp = fopen(STUD_FILE, "r");
    FILE *tmp = fopen(TMP_FILE, "w");

    if (!fp || !tmp) { printf("Error opening files.\n"); return; }

    printf("Enter Roll No to update: "); scanf("%d", &id); getchar();
    while (fscanf(fp, "%d %39s %f", &s.rollNo, s.fullName, &s.marks) == 3) {
        if (s.rollNo == id) {
            found=1;
            printf("New Name: "); scanf("%39s", s.fullName);
            printf("New Marks: "); scanf("%f", &s.marks); getchar();
        }
        fprintf(tmp, "%d %s %.2f\n", s.rollNo, s.fullName, s.marks);
    }
    fclose(fp); fclose(tmp);
    remove(STUD_FILE); rename(TMP_FILE, STUD_FILE);

    if (found) printf("Updated.\n"); else printf("Not found.\n");
    pause();
}

void deleteStudent() {
    Student s;
    int id, found=0;
    FILE *fp = fopen(STUD_FILE, "r");
    FILE *tmp = fopen(TMP_FILE, "w");

    if (!fp || !tmp) { printf("Error opening files.\n"); return; }

    printf("Enter Roll No to delete: "); scanf("%d", &id); getchar();
    while (fscanf(fp, "%d %39s %f", &s.rollNo, s.fullName, &s.marks) == 3) {
        if (s.rollNo == id) { found=1; continue; }
        fprintf(tmp, "%d %s %.2f\n", s.rollNo, s.fullName, s.marks);
    }
    fclose(fp); fclose(tmp);
    remove(STUD_FILE); rename(TMP_FILE, STUD_FILE);

    if (found) printf("Deleted.\n"); else printf("Not found.\n");
    pause();
}

// Admin menu
void adminMenu() {
    int ch, run=1;
    while(run) {
        printf("\n===== ADMIN MENU =====\n");
        printf("Logged in: %s\n", user);
        printf("1. Add Student\n2. Display Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Logout\n");
        printf("Choice: ");
        scanf("%d",&ch); getchar();

        switch(ch) {
            case 1:addStudent(); break;
            case 2:displayStudents(); break;
            case 3:searchStudent(); break;
            case 4:updateStudent(); break;
            case 5:deleteStudent(); break;
            case 6:run=0; break;
            default: printf("Invalid choice.\n"); pause(); break;
        }
    }
}

int main() {
    selectRole();
    if (!login()) {
        printf("Login failed.\n");
        return 0;
    }
    if (strcmp(role,"admin")==0) {
        adminMenu();
    } else {
        printf("Only Admin menu implemented in this version.\n");
    }
    return 0;
}
