#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define SUBJECTS 5


typedef struct {
    char id[20];
    char name[50];
    int marks[SUBJECTS];
    int total;
    float percentage;
    char grade[3];
} Student;


int isValidID(char id[]) {
    int i;
    for (i = 0; id[i] != '\0'; i++) {
        if (!isalnum(id[i])) {
            return 0;
        }
    }
    return 1;
}


int isDuplicateID(Student s[], int count, char id[]) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(s[i].id, id) == 0) {
            return 1;
        }
    }
    return 0;
}


int isValidName(char name[]) {
    int i;
    for (i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' ') {
            return 0;
        }
    }
    return 1;
}


void calculateResult(Student *s) {
    int i;
    s->total = 0;

    for (i = 0; i < SUBJECTS; i++) {
        s->total += s->marks[i];
    }

    s->percentage = s->total / (float)SUBJECTS;

    if (s->percentage >= 90)
        strcpy(s->grade, "O");
    else if (s->percentage >= 85)
        strcpy(s->grade, "A+");
    else if (s->percentage >= 75)
        strcpy(s->grade, "A");
    else if (s->percentage >= 65)
        strcpy(s->grade, "B+");
    else if (s->percentage >= 60)
        strcpy(s->grade, "B");
    else if (s->percentage >= 55)
        strcpy(s->grade, "C");
    else if (s->percentage >= 50)
        strcpy(s->grade, "D");
    else
        strcpy(s->grade, "F");
}

int main() {
    Student s[MAX_STUDENTS];
    int n, i, j;
    float classAvg = 0, highest = 0, lowest = 100;
    int gradeCount[8] = {0};

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {

      
        do {
            printf("\nEnter Student %d ID: ", i + 1);
            scanf("%s", s[i].id);

            if (!isValidID(s[i].id))
                printf("Invalid ID! Use only letters and digits.\n");
            else if (isDuplicateID(s, i, s[i].id))
                printf("Duplicate ID! Enter a unique ID.\n");

        } while (!isValidID(s[i].id) || isDuplicateID(s, i, s[i].id));

        do {
            printf("Enter Name: ");
            scanf(" %[^\n]", s[i].name);

            if (!isValidName(s[i].name))
                printf("Invalid Name! Use alphabets only.\n");

        } while (!isValidName(s[i].name));

        for (j = 0; j < SUBJECTS; j++) {
            do {
                printf("Enter marks for Subject %d: ", j + 1);
                scanf("%d", &s[i].marks[j]);

                if (s[i].marks[j] < 0 || s[i].marks[j] > 100)
                    printf("Invalid marks! Enter between 0 and 100.\n");

            } while (s[i].marks[j] < 0 || s[i].marks[j] > 100);
        }

        calculateResult(&s[i]);

        classAvg += s[i].percentage;

        if (s[i].percentage > highest)
            highest = s[i].percentage;
        if (s[i].percentage < lowest)
            lowest = s[i].percentage;

        if (strcmp(s[i].grade, "O") == 0) gradeCount[0]++;
        else if (strcmp(s[i].grade, "A+") == 0) gradeCount[1]++;
        else if (strcmp(s[i].grade, "A") == 0) gradeCount[2]++;
        else if (strcmp(s[i].grade, "B+") == 0) gradeCount[3]++;
        else if (strcmp(s[i].grade, "B") == 0) gradeCount[4]++;
        else if (strcmp(s[i].grade, "C") == 0) gradeCount[5]++;
        else if (strcmp(s[i].grade, "D") == 0) gradeCount[6]++;
        else gradeCount[7]++;
    }

    classAvg /= n;

   
    printf("\n------------------------------------------------------------\n");
   
    printf("ID\tName\t\tTotal\tPercentage\tGrade\n");
    printf("------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%s\t%-10s\t%d\t%.2f\t\t%s\n",
               s[i].id, s[i].name, s[i].total,
               s[i].percentage, s[i].grade);
    }

    printf("\nClass Average Percentage: %.2f\n", classAvg);
    printf("Highest Percentage: %.2f\n", highest);
    printf("Lowest Percentage: %.2f\n", lowest);

    printf("\nGrade Distribution:\n");
    printf("O  : %d\n", gradeCount[0]);
    printf("A+ : %d\n", gradeCount[1]);
    printf("A  : %d\n", gradeCount[2]);
    printf("B+ : %d\n", gradeCount[3]);
    printf("B  : %d\n", gradeCount[4]);
    printf("C  : %d\n", gradeCount[5]);
    printf("D  : %d\n", gradeCount[6]);
    printf("F  : %d\n", gradeCount[7]);

    return 0;
}
