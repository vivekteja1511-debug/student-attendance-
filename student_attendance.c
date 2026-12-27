#include <stdio.h>

#define MAX 50
#define DAYS 10

struct StudentAttendance
{
    int rollNo;
    char name[50];
    char days[DAYS];
    int presentCount;
    int totalSessions;
    float attendancePct;
};

// Calculate attendance percentage. Leave (L) counts as 0 credit.
void calculateAttendance(struct StudentAttendance s[], int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        s[i].presentCount = 0;
        s[i].totalSessions = 0;

        for (j = 0; j < DAYS; j++)
        {
            if (s[i].days[j] == 'P')
            {
                s[i].presentCount++;
                s[i].totalSessions++;
            }
            else if (s[i].days[j] == 'A' || s[i].days[j] == 'L')
            {
                s[i].totalSessions++;
            }
        }

        if (s[i].totalSessions > 0)
        {
            s[i].attendancePct =
                (float)s[i].presentCount / s[i].totalSessions * 100;
        }
        else
        {
            s[i].attendancePct = 0;
        }
    }
}

// Read and validate P/A/L without using ctype.h.
char getStatus(void)
{
    char ch;

    while (1)
    {
        printf("Enter P (Present), A (Absent), or L (Leave): ");
        scanf(" %c", &ch);

        if (ch == 'p') ch = 'P';
        else if (ch == 'a') ch = 'A';
        else if (ch == 'l') ch = 'L';

        if (ch == 'P' || ch == 'A' || ch == 'L')
            return ch;

        printf("Invalid input! Please enter P, A, or L.\n");
    }
}

// Record attendance for one session across all students.
void recordAttendance(struct StudentAttendance s[], int n)
{
    int session, i;

    printf("Enter session number (1-10): ");
    scanf("%d", &session);

    if (session < 1 || session > DAYS)
    {
        printf("Invalid session number!\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nStudent: %s (Roll No: %d)\n", s[i].name, s[i].rollNo);
        s[i].days[session - 1] = getStatus();
    }

    calculateAttendance(s, n);
    printf("\nAttendance recorded successfully!\n");
}

// Update one student's attendance for a selected session.
void updateAttendance(struct StudentAttendance s[], int n)
{
    int roll, session, i, found = 0;

    printf("Enter student roll number: ");
    scanf("%d", &roll);

    for (i = 0; i < n; i++)
    {
        if (s[i].rollNo == roll)
        {
            found = 1;

            printf("Enter session number (1-10): ");
            scanf("%d", &session);

            if (session < 1 || session > DAYS)
            {
                printf("Invalid session number!\n");
                return;
            }

            printf("Student: %s\n", s[i].name);
            s[i].days[session - 1] = getStatus();

            calculateAttendance(s, n);
            printf("Attendance updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");
}

// Display each student's percentage and future sessions needed to reach 75%.
void displayReport(struct StudentAttendance s[], int n)
{
    int i, future, belowCount = 0;

    calculateAttendance(s, n);

    printf("\n========== ATTENDANCE REPORT ==========\n");

    for (i = 0; i < n; i++)
    {
        printf("\nRoll Number: %d\n", s[i].rollNo);
        printf("Name: %s\n", s[i].name);
        printf("Present Sessions: %d\n", s[i].presentCount);
        printf("Total Recorded Sessions: %d\n", s[i].totalSessions);
        printf("Attendance Percentage: %.2f%%\n", s[i].attendancePct);

        if (s[i].attendancePct < 75.0f)
        {
            belowCount++;
            future = 0;

            while ((s[i].presentCount + future) * 100 <
                   75 * (s[i].totalSessions + future))
            {
                future++;
            }

            printf("WARNING: Attendance below 75%%.\n");
            printf("Consecutive future sessions to attend: %d\n", future);
        }
        else
        {
            printf("Attendance Status: Satisfactory\n");
        }
    }

    printf("\nNumber of students below 75%%: %d\n", belowCount);
}

int main(void)
{
    struct StudentAttendance s[MAX];
    int n, i, j, choice;

    printf("Enter number of students (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
    {
        printf("Invalid number of students!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nEnter details for student %d\n", i + 1);

        printf("Roll Number: ");
        if (scanf("%d", &s[i].rollNo) != 1)
        {
            printf("Invalid roll number!\n");
            return 1;
        }

        printf("Name: ");
        scanf(" %49[^\n]", s[i].name);

        for (j = 0; j < DAYS; j++)
            s[i].days[j] = '-';
    }

    do
    {
        printf("\n===== STUDENT ATTENDANCE SYSTEM =====\n");
        printf("1. Record attendance for all students\n");
        printf("2. Update individual student attendance\n");
        printf("3. Display attendance report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid menu input!\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                recordAttendance(s, n);
                break;

            case 2:
                updateAttendance(s, n);
                break;

            case 3:
                displayReport(s, n);
                break;

            case 4:
                printf("Exiting program. Thank you!\n");
                break;

            default:
                printf("Invalid choice! Please select 1-4.\n");
        }
    }
    while (choice != 4);

    return 0;
}
