#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define RESET "\033[0m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define CYAN "\033[1;36m"

int totalTreated = 0;
int totalPatient = 1;

void loadData()
{
    FILE *fp = fopen("data.txt", "r");

    if (fp != NULL)
    {
        fscanf(fp, "Treated : %d ID-count : %d", &totalTreated, &totalPatient);
        fclose(fp);
    }
}
void saveData()
{
    FILE *fp = fopen("data.txt", "w");

    if (fp != NULL)
    {
        fprintf(fp, "Treated : %d ID-count : %d", totalTreated, totalPatient);
        fclose(fp);
    }
}

void showStats()
{
    printf("\nTotal Patients Treated: %d | ", totalTreated);
    printf("Waiting: %d\n", ((totalPatient-1) - totalTreated));
}

struct Patient
{
    int id;
    char name[50];
    int age;
    char bloodGroup[5];
    int severity;
};

struct Node
{
    struct Patient data;
    struct Node *next;
};

struct Node *pfront = NULL;
struct Node *head = NULL;

struct Node *createNode(struct Patient p)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = p;
    newNode->next = NULL;
    return newNode;
}

void addToList(struct Patient p)
{
    struct Node *newNode = createNode(p);
    newNode->next = head;
    head = newNode;
}

void pauseScreen()
{
    printf("\nPress Enter to continue...");
    getchar(); // clear leftover input
    getchar(); // wait for actual enter
}
void enqueue(struct Patient p)
{
    struct Node *newNode = createNode(p);
    if (pfront == NULL)
    {
        pfront = newNode;
        return;
    }
    else
    {
        struct Node *temp = pfront;
        struct Node *prev = NULL;
        if (p.severity > pfront->data.severity)
        {
            newNode->next = pfront;
            pfront = newNode;
        }
        else
        {
            while (temp != NULL && p.severity <= temp->data.severity)
            {
                prev = temp;
                temp = temp->next;
            }
            if (prev == NULL)
            {
                newNode->next = pfront;
                pfront = newNode;
            }
            else
            {
                newNode->next = temp;
                prev->next = newNode;
            }
        }
    }
}

void dequeue()
{

    if (pfront == NULL)
    {
        printf("queue is empty.");
        return;
    }
    struct Node *temp = pfront;
    pfront = pfront->next;
    free(temp);
}

void treatPatient()
{
    if (pfront != NULL)
    {
        printf(GREEN "\nTreating Patient: %s\n" RESET, pfront->data.name);
        dequeue();
        totalTreated++;
        saveData();
    }
    else
    {
        printf(YELLOW "\nNo patients waiting.\n" RESET);
    }
}

void displayList()
{
    struct Node *temp = head;
    if (temp == NULL)
    {
        printf(YELLOW "\nNo records found.\n" RESET);
        return;
    }

    printf(CYAN "\n========== PATIENT RECORDS ==========\n" RESET);
    while (temp != NULL)
    {
        printf("ID: %d | Name: %s | Age: %d | Blood Group: %s | Severity: %d\n",
               temp->data.id,
               temp->data.name,
               temp->data.age,
               temp->data.bloodGroup,
               temp->data.severity);
        temp = temp->next;
    }
}

void showMenu()
{
    system("cls");
    printf(YELLOW "\n|=====================================|\n" RESET);
    printf(CYAN "|      HOSPITAL MANAGEMENT SYSTEM     |\n" RESET);
    printf(YELLOW "|=====================================|\n" RESET);
    printf(GREEN "| 1. Add Patient                      |\n" RESET);
    printf(GREEN "| 2. Treat Patient                    |\n" RESET);
    printf(GREEN "| 3. Display Records                  |\n" RESET);
    printf(RED "| 4. Exit                             |\n" RESET);
    printf(GREEN "| 5. Show Statistics                  |\n" RESET);
    printf(YELLOW "|=====================================|\n" RESET);
}

int main()
{
    loadData();
    // showTitle();
    int choice;
    struct Patient p;

    while (1)
    {
        showMenu();
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {

        case 1:
            printf("\nID No. %d\n", totalPatient);
            p.id = totalPatient;

            printf("Enter Name: ");
            scanf(" %[^\n]", p.name);

            printf("Enter Age: ");
            scanf("%d", &p.age);

            while (1)
            {
                printf("Enter Blood Group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
                scanf("%s", p.bloodGroup);

                if (
                    strcmp(p.bloodGroup, "A+") == 0 ||
                    strcmp(p.bloodGroup, "A-") == 0 ||
                    strcmp(p.bloodGroup, "B+") == 0 ||
                    strcmp(p.bloodGroup, "B-") == 0 ||
                    strcmp(p.bloodGroup, "AB+") == 0 ||
                    strcmp(p.bloodGroup, "AB-") == 0 ||
                    strcmp(p.bloodGroup, "O+") == 0 ||
                    strcmp(p.bloodGroup, "O-") == 0)
                {
                    break;
                }
                else
                {
                    printf("Invalid blood group! Try again.\n");
                }
            }

            while (1)
            {
                printf("Enter Severity (1=Normal, 3=Emergency): ");
                scanf("%d", &p.severity);
                if (p.severity >= 1 && p.severity <= 3)
                {
                    break;
                }
                else
                {
                    printf("Please input a valid level.");
                }
            }

            addToList(p);
            totalPatient++;
            enqueue(p);
            printf(GREEN "\nPatient added to queue!\n" RESET);
            Sleep(1500);
            break;

        case 2:
            treatPatient();
            pauseScreen();
            break;

        case 3:
            displayList();
            pauseScreen();
            break;

        case 4:
            printf(RED "\nExiting system...\n" RESET);
            Sleep(1000);
            system("cls");
            pauseScreen();
            exit(0);
        case 5:
            printf(YELLOW "\n========== PATIENT STATISTICS ==========\n" RESET);
            showStats();
            pauseScreen();
            break;
        default:
            printf(YELLOW "\nInvalid choice!\n" RESET);
        }
    }
}
