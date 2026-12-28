
#include <stdio.h>

#define MAX 100

struct Student
{
    int roll;
    char name[50];
    float marks;
};

// Function declarations
void addStudent(struct Student s[], int *n);
void displayStudents(struct Student s[], int n);
void searchStudent(struct Student s[], int n);
void updateStudent(struct Student s[], int n);
void deleteStudent(struct Student s[], int *n);
void saveStudents(struct Student s[], int n);
void loadStudents(struct Student s[], int *n);

// Add student
void addStudent(struct Student s[], int *n)
{
    int roll, i;

    if(*n >= MAX)
    {
        printf("\nStudent limit reached!\n");
        return;
    }

    printf("\nEnter roll number: ");
    scanf("%d", &roll);

    // Check duplicate roll number
    for(i = 0; i < *n; i++)
    {
        if(s[i].roll == roll)
        {
            printf("\nRoll number already exists!\n");
            return;
        }
    }

    s[*n].roll = roll;

    printf("Enter name: ");
    scanf(" %49[^\n]", s[*n].name);

    printf("Enter marks: ");
    scanf("%f", &s[*n].marks);

    (*n)++;

    saveStudents(s, *n);

    printf("\nStudent added successfully!\n");
}

// Display students
void displayStudents(struct Student s[], int n)
{
    int i;

    if(n == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n===== ALL STUDENTS =====\n");

    for(i = 0; i < n; i++)
    {
        printf("\nRoll Number: %d\n", s[i].roll);
        printf("Name: %s\n", s[i].name);
        printf("Marks: %.2f\n", s[i].marks);
    }
}

// Search student
void searchStudent(struct Student s[], int n)
{
    int roll, i;

    printf("\nEnter roll number to search: ");
    scanf("%d", &roll);

    for(i = 0; i < n; i++)
    {
        if(s[i].roll == roll)
        {
            printf("\nStudent Found!\n");
            printf("Roll Number: %d\n", s[i].roll);
            printf("Name: %s\n", s[i].name);
            printf("Marks: %.2f\n", s[i].marks);
            return;
        }
    }

    printf("\nStudent not found!\n");
}

// Update student
void updateStudent(struct Student s[], int n)
{
    int roll, i;

    printf("\nEnter roll number to update: ");
    scanf("%d", &roll);

    for(i = 0; i < n; i++)
    {
        if(s[i].roll == roll)
        {
            printf("Enter new name: ");
            scanf(" %49[^\n]", s[i].name);

            printf("Enter new marks: ");
            scanf("%f", &s[i].marks);

            saveStudents(s, n);

            printf("\nStudent updated successfully!\n");
            return;
        }
    }

    printf("\nStudent not found!\n");
}

// Delete student
void deleteStudent(struct Student s[], int *n)
{
    int roll, i, j;

    printf("\nEnter roll number to delete: ");
    scanf("%d", &roll);

    for(i = 0; i < *n; i++)
    {
        if(s[i].roll == roll)
        {
            for(j = i; j < *n - 1; j++)
            {
                s[j] = s[j + 1];
            }

            (*n)--;

            saveStudents(s, *n);

            printf("\nStudent deleted successfully!\n");
            return;
        }
    }

    printf("\nStudent not found!\n");
}

// Save records to file
void saveStudents(struct Student s[], int n)
{
    FILE *fp;

    fp = fopen("students.txt", "w");

    if(fp == NULL)
    {
        printf("\nError saving file!\n");
        return;
    }

    for(int i = 0; i < n; i++)
    {
        fprintf(fp, "%d\n%s\n%.2f\n",
                s[i].roll, s[i].name, s[i].marks);
    }

    fclose(fp);
}

// Load records from file
void loadStudents(struct Student s[], int *n)
{
    FILE *fp;

    fp = fopen("students.txt", "r");

    if(fp == NULL)
    {
        *n = 0;
        return;
    }

    *n = 0;

    while(*n < MAX &&
          fscanf(fp, "%d", &s[*n].roll) == 1)
    {
        int c;
        int valid = 1;

        // Remove leftover newline
        while((c = fgetc(fp)) != '\n' && c != EOF);

        if(fgets(s[*n].name, 50, fp) == NULL)
            break;

        // Remove newline from name
        for(int j = 0; s[*n].name[j] != '\0'; j++)
        {
            if(s[*n].name[j] == '\n')
            {
                s[*n].name[j] = '\0';
                break;
            }
        }

        if(fscanf(fp, "%f", &s[*n].marks) != 1)
            break;

        // Remove newline after marks
        while((c = fgetc(fp)) != '\n' && c != EOF);

        // Check duplicate roll numbers
        for(int j = 0; j < *n; j++)
        {
            if(s[j].roll == s[*n].roll)
                valid = 0;
        }

        if(valid)
            (*n)++;
    }

    fclose(fp);
}

// Main function
int main()
{
    struct Student s[MAX];
    int n = 0;
    int choice;

    loadStudents(s, &n);

    printf("================================\n");
    printf("   STUDENT MANAGEMENT SYSTEM\n");
    printf("================================\n");

    do
    {
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");
        if(scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input!\n");
            break;
        }

        switch(choice)
        {
            case 1:
                addStudent(s, &n);
                break;

            case 2:
                displayStudents(s, n);
                break;

            case 3:
                if(n > 0)
                    searchStudent(s, n);
                else
                    printf("\nNo records available!\n");
                break;

            case 4:
                if(n > 0)
                    updateStudent(s, n);
                else
                    printf("\nNo records available!\n");
                break;

            case 5:
                if(n > 0)
                    deleteStudent(s, &n);
                else
                    printf("\nNo records available!\n");
                break;

            case 6:
                saveStudents(s, n);
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 6);

    return 0;
}
