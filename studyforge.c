
#include <stdio.h>
#include <string.h>

#define FILE_NAME "study_log.txt"

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void line() {
    printf("========================================\n");
}

void showMenu() {
    line();
    printf("             STUDYFORGE\n");
    printf("       STUDENT INTELLIGENCE SYSTEM\n");
    line();
    printf("  [1] Record Study Session\n");
    printf("  [2] View Study History\n");
    printf("  [3] Study Analytics\n");
    printf("  [0] Exit System\n");
    line();
    printf("  SYSTEM STATUS: ONLINE\n");
    printf("  Enter your choice: ");
}

void addStudySession() {
    char subject[50];
    float hours;

    FILE *file = fopen(FILE_NAME, "a");

    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    clearInput();

    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = '\0';

    printf("Enter study hours: ");

    if (scanf("%f", &hours) != 1) {
        printf("Invalid input!\n");
        clearInput();
        fclose(file);
        return;
    }

    if (hours <= 0 || hours > 24) {
        printf("Hours must be between 0 and 24.\n");
        fclose(file);
        return;
    }

    fprintf(file, "%s,%.2f\n", subject, hours);
    fclose(file);

    printf("Study session saved successfully!\n");
}

void viewStudyHistory() {
    char data[100];
    FILE *file = fopen(FILE_NAME, "r");

    if (file == NULL) {
        printf("No study records yet.\n");
        return;
    }

    printf("\n--- STUDY HISTORY ---\n");

    while (fgets(data, sizeof(data), file)) {
        printf("%s", data);
    }

    fclose(file);
}

void studyAnalytics() {
    char subject[50];
    float hours, total = 0;
    int sessions = 0;

    FILE *file = fopen(FILE_NAME, "r");

    if (file == NULL) {
        printf("No data for analytics yet.\n");
        return;
    }

    while (fscanf(file, " %49[^,],%f", subject, &hours) == 2) {
        total += hours;
        sessions++;
    }

    fclose(file);

    line();
    printf("          STUDY ANALYTICS\n");
    line();
    printf("Total sessions : %d\n", sessions);
    printf("Total hours   : %.2f\n", total);

    if (sessions > 0) {
        printf("Average hours : %.2f\n", total / sessions);
    }

    line();
}

int main() {
    int choice;

    do {
        showMenu();

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number.\n");
            clearInput();
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                addStudySession();
                break;
            case 2:
                viewStudyHistory();
                break;
            case 3:
                studyAnalytics();
                break;
            case 0:
                printf("STUDYFORGE shutting down. Data saved!\n");
                break;
            default:
                printf("Invalid option. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
