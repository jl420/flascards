#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>


int printMenuOptions(void);
int printListControlOptions(void);
int printListOptions(void);
int printQuizOptions(void);
int printCardOptions(void);

void getList(int, char *);
int printLists(void);
void addList(char *);
void deleteList(void);
void getNewCard(int *, int);
void printCard(char *);
void addStatus(char *, char *, char *);

void resetLists(char *);

void quiz(char *, char *);

int main(void)
{
    int mainMenuChoice;
    int listControlChoice;
    int listChoice;
    int quizChoice;

    srand(time(NULL));

    do
    {
        mainMenuChoice = printMenuOptions();

        if (mainMenuChoice == 1)
        {
            listControlChoice = printListControlOptions();

            if (listControlChoice == 1)
            {   
                char listName[128];
                printf("List name: ");
                scanf("%s", listName);

                addList(listName);
            }
            else if (listControlChoice == 2)
            {

            } 
        }
        else if (mainMenuChoice == 2)
        {   
            char listName[128];

            do
            {
                listChoice = printListOptions();

                if (listChoice != 0)
                {
                    getList(listChoice, listName);

                    quizChoice = printQuizOptions();

                    switch (quizChoice)
                    {
                        case 1:
                            resetLists(listName);
                            quiz(listName, "_Unknown");
                            break;
                            ;;
                        case 2:
                            quiz(listName, "_Known");
                            break;
                            ;;
                        case 3:
                            quiz(listName, "_Unsure");
                            break;
                            ;;
                        case 4:
                            quiz(listName, "_Unknown");
                            break;
                            ;;
                    }
                }
            } while (listChoice != 0);
            
        }
    } while (mainMenuChoice != 0);

    return 0;
}

int printMenuOptions(void)
{
    int choice;

    do
    {
        printf("\033[2J");
        printf("||====  ||     ||===||  |----  ||===  ||===||  ||===||  ||==\\   |----    \n");
        printf("||__    ||     ||___||  \\---\\  ||     ||___||  ||___||  ||   |  \\---\\ \n");
        printf("||      ||___  ||   ||  ____|  ||___  ||   ||  || \\\\__  ||__/   ____|   \n");
        printf("-=-=-=-=- Options -=-=-=-=-\n");
        printf("0: Quit\n");
        printf("1: Show lists\n");
        printf("2: Quiz me\n");
        printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");

        printf("Choice: ");
        scanf("%d", &choice);
    } while (choice < 0 || choice > 2);
    
    return choice;
}

int printListControlOptions(void)
{
    int choice;

    do
    {
        printLists();
        printf("-=-=-=-=- Options -=-=-=-=-\n");
        printf("0: Back\n");
        printf("1: Add list\n");
        printf("2: Delete list\n");
        printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");

        printf("Choice: ");
        scanf("%d", &choice);
    } while (choice < 0 || choice > 2);

    return choice;
}

int printListOptions(void)
{
    int choice;
    int listNum;

    do
    {
        listNum = printLists();
        printf("-=-=-=-=- Options -=-=-=-=-\n");
        printf("0: Back\n");
        printf("#: List\n");
        printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");

        printf("Choice: ");
        scanf("%d", &choice);
    } while (choice < 0 || choice > listNum);

    return choice;
}

int printQuizOptions(void)
{
    int choice;

    do
    {
        printf("\033[2J");
        printf("-=-=-=-=- Options -=-=-=-=-\n");
        printf("0: Back\n");
        printf("1: Test All\n");
        printf("2: Test Known\n");
        printf("3: Test Unsure\n");
        printf("4: Test Don't Know\n");
        printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");

        printf("Choice: ");
        scanf("%d", &choice);
    } while (choice < 0 || choice > 4);
    
    return choice;
}

int printCardOptions(void)
{
    int choice;

    do
    {
        printf("(0) Quit\n(1) Know\n(2) Unsure\n(3) Don't Know\n(4) Flip\n");
        printf("Choice: ");         

        scanf("%d", &choice);
    } while (choice < 0 || choice > 4);
     
    return choice;
}

void getList(int list, char * listName)
{
    FILE * fptr = fopen("lists.txt", "a+");

    char listBuf[128];
    int listNum = 1;

    if (fptr == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fscanf(fptr, "%s", listBuf) == 1)
    {
        if (listNum == list)
        {
            strcpy(listName, listBuf);
        }

        listNum++;
    }

    fclose(fptr);
}

int printLists(void)
{
    FILE * fptr = fopen("lists.txt", "r");
    char list[128];
    int listNum = 1;

    if (fptr == NULL)
    {
        printf("Error opening file!\n");
        return -1;
    }

    printf("\033[2J");
    printf("-=-=-=-=-= Lists =-=-=-=-=-\n");

    while (fscanf(fptr, "%s", list) == 1)
    {
        printf("%d: %s\n", listNum, list);
        listNum++;
    }

    printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");

    fclose(fptr);

    return listNum - 1;
}

void addList(char * file)
{
    FILE * fptr = fopen("lists.txt", "a");

    if (fptr == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fptr, "%s\n", file);

    fclose(fptr);
}

void deleteList(void)
{

}

void getNewCard(int * currentCard, int numCards)
{
    *currentCard = rand() % numCards;
}

void printCard(char * str)
{
    int length = ceil(strlen(str) / 2.0) + 1;
    if (str[strlen(str) - 1] == ' ')
    {
        str[strlen(str) - 1] = '\0';
    }

    printf("\033[2J");
    printf("Mode (Spanish)\n");

    for (int i = 0; i < length; i++)
    {
        printf("-=");
    }
    printf("-\n");

    printf("| %s |\n", str);
    
    for (int i = 0; i < length; i++)
    {
        printf("-=");
    }
    printf("-\n");
}

void addStatus(char * listName, char * card, char * status)
{
    char listNameBase[128];

    strcpy(listNameBase, listName);
    listNameBase[strlen(listName) - 4] = '\0';

    strcat(listNameBase, "_");
    strcat(listNameBase, status);
    strcat(listNameBase, ".txt");

    FILE * fptr = fopen(listNameBase, "a+");

    fputs(card, fptr);

    fclose(fptr);
}

void resetLists(char * listName)
{
    char ** listNameCategories = malloc(sizeof(listName) * 3);
    char * categories[3] = {"_Known.txt", "_Unknown.txt", "_Unsure.txt"};

    for (int i = 0; i < 3; i++)
    {
        listNameCategories[i] = malloc(sizeof(listNameCategories[i]) * (strlen(listName) + 8));

        strcpy(listNameCategories[i], listName);
        listNameCategories[i][strlen(listName) - 4] = '\0';
        strcat(listNameCategories[i], categories[i]);

        FILE * fptr = fopen(listNameCategories[i], "w");

        if (i == 1)
        {
            FILE * ofptr = fopen(listName, "r");
            char c;
            
            while ((c = fgetc(ofptr)) != EOF)
            {
                fputc(c, fptr);
            }

            fclose(ofptr);
        }

        fclose(fptr);

        free(listNameCategories[i]);
    }

    free(listNameCategories);
}

void quiz(char * listName, char * category)
{
    int numCards = 0;
    int currentCard;
    int flipped = 0;
    int quit = 0;
    char cardTextEng[128];
    char cardTextSpan[128];
    char cardTextBoth[128];
    char * cardText;

    char * quizName = malloc(sizeof(* quizName) * (strlen(listName) + 8));
    char * tempName = malloc(sizeof(* tempName) * (strlen(listName) + 13));
    strcpy(quizName, listName);
    quizName[strlen(listName) - 4] = '\0';
    strcat(quizName, category);
    
    strcpy(tempName, quizName);

    strcat(tempName, "_temp.txt");
    strcat(quizName, ".txt");
    
    FILE * fptr = fopen(tempName, "w+");
    FILE * ofptr = fopen(quizName, "r");

    free(quizName);

    if (fptr == NULL)
    {
        printf("Error opening file %s!\n", quizName);
        return;
    }

    char c;

    while ((c = fgetc(ofptr)) != EOF)
    {
        fputc(c, fptr);
    }

    fclose(ofptr);

    ofptr = fopen(quizName, "w");
    fclose(ofptr);

    fseek(fptr, 0, SEEK_END);
    numCards = ftell(fptr);
    fseek(fptr, 0, SEEK_SET);

    while (ftell(fptr) < numCards)
    {   
        if (quit == 1)
        {   
            addStatus(listName, cardTextBoth, "Unknown");

            char c;

            while (ftell(fptr) < numCards)
            {
                fscanf(fptr, "%[^\t]%[^\n]", cardTextSpan, cardTextEng);
                fseek(fptr, 2, SEEK_CUR);

                cardTextBoth[0] = '\0';
                strcat(cardTextBoth, cardTextSpan);
                strcat(cardTextBoth, "\t");
                strcat(cardTextBoth, cardTextEng);
                strcat(cardTextBoth, "\n");

                addStatus(listName, cardTextBoth, "Unknown");
            }
            break;
        }

        if (flipped == 0)
        {
            fscanf(fptr, "%[^\t]%[^\n]", cardTextSpan, cardTextEng);
            fseek(fptr, 2, SEEK_CUR);
        }
        
        cardTextBoth[0] = '\0';
        strcat(cardTextBoth, cardTextSpan);
        strcat(cardTextBoth, "\t");
        strcat(cardTextBoth, cardTextEng);
        strcat(cardTextBoth, "\n");

        if (flipped == 0)
        {
            cardText = cardTextSpan;
        }

        printCard(cardText);

        switch (printCardOptions())
        {   
            case 0:
                quit = 1;
                break;
            case 1:
                flipped = 0;
                addStatus(listName, cardTextBoth, "Known");
                break;
            ;;

            case 2:
                flipped = 0;
                addStatus(listName, cardTextBoth, "Unsure");
                break;
            ;;

            case 3:
                flipped = 0;
                addStatus(listName, cardTextBoth, "Unknown");
                break;
            ;;

            case 4:
                flipped = 1;
                if (cardText == cardTextSpan)
                {
                    cardText = cardTextEng + 1;
                }
                else
                {
                    cardText = cardTextSpan;
                }

                break;
            ;;

            default:
                flipped = 1;
            ;;
        }

    }

    fclose(fptr);

    remove(tempName);
}