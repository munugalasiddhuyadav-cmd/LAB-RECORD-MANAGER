
#include <stdio.h>
#include <string.h>

#define MAX 50
#define EXP 20

struct Student {
    char name[5];
    int written[EXP];
    int executed[EXP];
    int signed_status[EXP];
};

int main() {
    struct Student s[MAX];

    int students, experiments;
    int choice, i, j, sub;
    int total, completed, pending;
    float percentage;

    printf("=================================\n");
    printf("       LAB RECORD MANAGER\n");
    printf("=================================\n");

    printf("Enter number of students: ");
    scanf("%d", &students);

    printf("Enter number of experiments: ");
    scanf("%d", &experiments);

    // Enter student details
    for (i = 0; i < students; i++) {
        printf("\nEnter student %d name: ", i + 1);
        scanf(" %49[^\n]", s[i].name);

        for (j = 0; j < experiments; j++) {
            s[i].written[j] = 0;
            s[i].executed[j] = 0;
            s[i].signed_status[j] = 0;
        }
    }

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Mark Experiment Status\n");
        printf("2. View Pending Experiments\n");
        printf("3. Class Completion Percentage\n");
        printf("4. Show Students Who Are Behind\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("\nSelect Student:\n");
            for (i = 0; i < students; i++) {
                printf("%d. %s\n", i + 1, s[i].name);
            }

            printf("Enter student number: ");
            scanf("%d", &sub);

            if (sub < 1 || sub > students) {
                printf("Invalid student number!\n");
                break;
            }

            printf("Enter experiment number (1-%d): ",
                   experiments);
            scanf("%d", &j);

            if (j < 1 || j > experiments) {
                printf("Invalid experiment number!\n");
                break;
            }

            j--;

            printf("\n1. Mark as Written\n");
            printf("2. Mark as Executed\n");
            printf("3. Mark as Signed\n");
            printf("Enter status choice: ");
            scanf("%d", &i);

            if (i == 1) {
                s[sub - 1].written[j] = 1;
                printf("Experiment marked as Written!\n");
            }
            else if (i == 2) {
                if (s[sub - 1].written[j] == 1) {
                    s[sub - 1].executed[j] = 1;
                    printf("Experiment marked as Executed!\n");
                }
                else {
                    printf("First mark the experiment as Written!\n");
                }
            }
            else if (i == 3) {
                if (s[sub - 1].executed[j] == 1) {
                    s[sub - 1].signed_status[j] = 1;
                    printf("Experiment marked as Signed!\n");
                }
                else {
                    printf("First execute the experiment!\n");
                }
            }
            else {
                printf("Invalid status choice!\n");
            }
            break;

        case 2:
            printf("\n===== PENDING EXPERIMENTS =====\n");

            printf("Enter student number: ");
            scanf("%d", &sub);

            if (sub < 1 || sub > students) {
                printf("Invalid student number!\n");
                break;
            }

            printf("Pending work of %s:\n", s[sub - 1].name);

            pending = 0;

            for (j = 0; j < experiments; j++) {
                if (s[sub - 1].written[j] == 0) {
                    printf("Experiment %d - Not Written\n", j + 1);
                    pending++;
                }
                else if (s[sub - 1].executed[j] == 0) {
                    printf("Experiment %d - Not Executed\n", j + 1);
                    pending++;
                }
                else if (s[sub - 1].signed_status[j] == 0) {
                    printf("Experiment %d - Not Signed\n", j + 1);
                    pending++;
                }
            }

            if (pending == 0) {
                printf("All experiments completed!\n");
            }
            break;

        case 3:
            total = students * experiments;
            completed = 0;

            for (i = 0; i < students; i++) {
                for (j = 0; j < experiments; j++) {
                    if (s[i].written[j] == 1 &&
                        s[i].executed[j] == 1 &&
                        s[i].signed_status[j] == 1) {
                        completed++;
                    }
                }
            }

            percentage = (float)completed / total * 100;

            printf("\n===== CLASS REPORT =====\n");
            printf("Total Experiments: %d\n", total);
            printf("Completed: %d\n", completed);
            printf("Pending: %d\n", total - completed);
            printf("Completion Percentage: %.2f%%\n",
                   percentage);
            break;

        case 4:
            printf("\n===== STUDENTS BEHIND =====\n");

            for (i = 0; i < students; i++) {
                completed = 0;

                for (j = 0; j < experiments; j++) {
                    if (s[i].written[j] == 1 &&
                        s[i].executed[j] == 1 &&
                        s[i].signed_status[j] == 1) {
                        completed++;
                    }
                }

                printf("%s - %d/%d completed, %d pending\n",
                       s[i].name, completed, experiments,
                       experiments - completed);
            }
            break;

        case 5:
            printf("Thank you for using Lab Record Manager!\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}
