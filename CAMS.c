#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//===============From ChatGPT========================================================
#include <time.h>
#include <termios.h>
#include <unistd.h>

// Hidden password input
void forhiddeninput(char *pass)
{
    struct termios old, new;
    tcgetattr(STDIN_FILENO, &old);
    new = old;

    new.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &new);

    int i = 0;
    char ch;

    while (1)
    {
        ch = getchar();

        if (ch == '\n')
            break;

        if (ch == 127 || ch == 8)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else
        {
            pass[i++] = ch;
            printf("*");
        }
    }

    pass[i] = '\0';

    tcsetattr(STDIN_FILENO, TCSANOW, &old);
}

// Get Time
void gettime(char *buffer)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", t);
}
//=======================================================================

struct Session
{
    char username[50];
    char ip[20];
    char time[30];
    struct Session *next;
};

struct Session *head = NULL;

// Admin panel
#define ADMIN_COUNT 2

const char *ADMIN_USERS[] = {"arnob324", "irtija234"};
const char *ADMIN_PASSWORDS[] = {"1234","5678",};

// Generate Random IP
void generateipadd(char *ip)
{
    int a = rand() % 256;
    int b = rand() % 256;
    sprintf(ip, "192.168.%d.%d", a, b);
}
// Add user
void adduser()
{
    char user[50];
    printf("Enter usernames (type 'END' to finish):\n");

    while (1)
    {
        printf("Username: ");
        scanf("%s", user);

        if (strcasecmp(user, "END") == 0)
            break;

        struct Session *newNode = (struct Session *)malloc(sizeof(struct Session));

        strcpy(newNode->username, user);

        generateipadd(newNode->ip);
        gettime(newNode->time);

        newNode->next = head;
        head = newNode;
        printf("Added: %s | IP: 192.168.XX.X | Login Time: %s\n",
               newNode->username,
               newNode->time);
    }
}

// Remove user
void deleteuser()
{
    char user[50];
    printf("Enter Username to Remove: ");
    scanf("%s", user);

    struct Session *temp = head;
    struct Session *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->username, user) == 0)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            printf("User Kicked Out!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("User dosen't exist!\n");
}

// Show user
void showuser()
{
    struct Session *temp = head;
    int serial = 1;

    if (temp == NULL)
    {
        printf("No Online Sessions\n");
        return;
    }

    printf("\nOnline User Sessions:\n");

    while (temp != NULL)
    {
        printf("%02d. Username: %-10s | IP: %-15s | Login Time: %s\n",
               serial,
               temp->username,
               temp->ip,
               temp->time);

        serial++;
        temp = temp->next;
    }
}
// Admin login
int login()
{
    char user[50], pass[50];

    printf("\n--- User Session Tracker ---\n");
    printf("Login Required\n");

    printf("Enter Admin User: ");
    scanf("%49s", user);
    getchar();

    printf("Enter Password: ");
    forhiddeninput(pass);
    printf("\n");

    for (int i = 0; i < ADMIN_COUNT; i++)
    {
        if (strcmp(user, ADMIN_USERS[i]) == 0 &&
            strcmp(pass, ADMIN_PASSWORDS[i]) == 0)
        {
            printf("\nAccess Granted!\n");
            return 1;
        }
    }

    printf("\nAccess Denied!\n");
    return 0;
}

int main()
{
    srand(time(NULL));
    while (!login())
        ;

    int choice;

    while (1)
    {
        printf("\n--- User Session Tracker ---\n");
        printf("1. Add Users\n");
        printf("2. Remove User\n");
        printf("3. Show Active Users\n");
        printf("4. Log Out\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            adduser();
            break;

        case 2:
            deleteuser();
            break;

        case 3:
            printf("\nRe-login required to view the online sessions!\n");
            if (login())
            {
                showuser();
            }
            break;

        case 4:
            printf("Logging out...\n");
            exit(0);
        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}
