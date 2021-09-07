#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int noOfTrains;

struct TrainDetails
{
    int trainNo,departureHr,departureMin,arrivalHr,arrivalMin;
    char trainName[15],sourceStation[15],destinationStation[15];
    char stationName[10][15];
    int noOfStations,arrHr[10],arrMin[10],depHr[10],depMin[10];
    struct TrainDetails *next;
}*train;

struct TrainDetails *first = NULL;
struct TrainDetails *last = NULL;

char* userlogin()
{
    char username[20],password[20];
    printf("Enter your username : ");
    scanf("\n%s",username);
    printf("\nEnter your password : ");
    scanf("\n%s",password);
    FILE *f;
    f=fopen("userlogin.txt","r");
    if(f==NULL)
    {
        printf("Error opening the file");
        return (char*)"1";
    }
    int no_of_lines=0;
    for (int c=getc(f);c!=EOF;c=getc(f))
    {
        if (c=='\n')
        {
            no_of_lines=no_of_lines+1;
        }
    }

    fseek(f,0,SEEK_SET);

    while(no_of_lines>=0)
    {
        char un[20],pw[20];
        char* role;
        role=(char *)malloc(10);
        fscanf(f,"%s",un);
        fscanf(f," ");
        fscanf(f,"%s",pw);
        fscanf(f," ");
        fscanf(f,"%s",role);
        int a = strcmp(username,un);
        int b=strcmp(password,pw);
        if((a==0)&&(b==0))
        {
            return (char*)role;
        }
        no_of_lines--;
    }
    return (char*)"0";
    fclose(f);
}

void getTrainDetails()
{
    train = (struct TrainDetails *)malloc(1*sizeof(struct TrainDetails));
    printf("\nEnter Train Number : ");
    scanf("%d",&train->trainNo);
    printf("\nEnter Train Name : ");
    scanf("\n%s",train->trainName);
    printf("\nEnter Source Station : ");
    scanf("\n%s",train->sourceStation);
    printf("\nEnter Destination Station : ");
    scanf("\n%s",train->destinationStation);
    printf("\nEnter Departure Time as hh:mm format : ");
    scanf("%02d:%02d",&train->departureHr,&train->departureMin);
    printf("\nEnter Arrival Time as hh:mm format : ");
    scanf("%02d:%02d",&train->arrivalHr,&train->arrivalMin);

    if(last==NULL)
    {
        last = (struct TrainDetails *)malloc(1*sizeof(struct TrainDetails));
        last = train;
        last->next = NULL;
        first = last;
    }
    else
    {
        last->next=train;
        last=train;
    }
    noOfTrains++;
}

void getStationDetails()
{
    printf("\nEnter the no. of stations (less than 10): ");
    scanf("%d",&train->noOfStations);
    for(int i=0;i<train->noOfStations;i++)
    {
        printf("\nEnter station name : ");
        scanf("\n%s",train->stationName[i]);
        printf("\nEnter Arrival Time as hh:mm format : ");
        scanf("%02d:%02d",&train->arrHr[i],&train->arrMin[i]);
        printf("\nEnter Departure Time as hh:mm format : ");
        scanf("%02d:%02d",&train->depHr[i],&train->depMin[i]);
    }
    addToFile();
}

void displayTrainDetails()
{
    struct TrainDetails *iterator = (struct TrainDetails *)malloc(1*sizeof(struct TrainDetails));
    iterator=first;
    printf("\n------------------------------------------------------------");
    for(int i=0;i<noOfTrains;i++)
    {
        printf("\n\n  %d   %-15s %-15s %-15s      %d:%d           %d:%d     ",iterator->trainNo,iterator->trainName,iterator->sourceStation,iterator->destinationStation,iterator->departureHr,iterator->departureMin,iterator->arrivalHr,iterator->arrivalMin);
        for(int i=0;i<iterator->noOfStations;i++)
        {
            if(i==0)
                printf("%-15s  %-2d:%-2d          %-2d:%-2d",iterator->stationName[i],iterator->arrHr[i],iterator->arrMin[i],iterator->depHr[i],iterator->depMin[i]);
            else
                printf("\n%-87s %-15s      %-2d:%-2d      %d:%d"," ",iterator->stationName[i],iterator->arrHr[i],iterator->arrMin[i],iterator->depHr[i],iterator->depMin[i]);

        }
        iterator=iterator->next;
    }
}
void addToFile()
{
    FILE *f;
    f=fopen("traindetails.txt","a+");
    FILE *f1;
    f1=fopen("routedetails.txt","a+");

    if(f==NULL)
    {
        printf("File does not exists");
        return 1;
    }
    fprintf(f,"\n");
    fprintf(f,"\n\n%-8d %-15s %-15s %-15s      %d:%d           %d:%d",last->trainNo,last->trainName,last->sourceStation,last->destinationStation,last->departureHr,last->departureMin,last->arrivalHr,last->arrivalMin);
    if(f1==NULL)
    {
        printf("File does not exists");
        return 1;
    }
    if(last->noOfStations==0)
        fprintf(f1,"\n  %d  %d",last->trainNo,last->noOfStations);
    for(int i=0;i<last->noOfStations;i++)
    {
        if(i==0)
            fprintf(f1,"\n  %d  %d %-15s      %d:%d      %d:%d",last->trainNo,last->noOfStations,last->stationName[i],last->arrHr[i],last->arrMin[i],last->depHr[i],last->depMin[i]);
        else
            fprintf(f1,"\n         %-15s      %d:%d      %d:%d",last->stationName[i],last->arrHr[i],last->arrMin[i],last->depHr[i],last->depMin[i]);
    }
    fclose(f);
    fclose(f1);
}

int addoperator()
{
    char username[20],password[20];
    printf("\nEnter the username : ");
    scanf("\n%s",username);
    printf("\nEnter the password : ");
    scanf("\n%s",password);
    FILE *f;
    f=fopen("userlogin.txt","a+");
    if(f==NULL)
    {
        printf("\nError open the file");
        return 1;
    }
    fprintf(f,"\n%s %s Operator",username,password);
    printf("\nOperator added successfully");
    fclose(f);
}

int subMenuAdmin()
{
    int choice=0;
    printf("\nWelcome Admin!");

    while(choice!=3)
    {
        printf("\nPress 1 to Add Operator\nPress 2 to Display Train\nPress 3 to Log Out");
        printf("\nYour choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            addoperator();
            break;
        case 2:
            displayTrainDetails();
            break;
        case 3:
            printf("\nLogging Out...\n");
            MainMenu();
            break;
        default:
            printf("\nWrong choice.");
        }
    }
}

int subMenuOperator()
{
    printf("\nWelcome Operator!");
    int choice;
    printf("\nPress 1 to Add Train\nPress 2 to Log Out");
    printf("\nYour choice : ");
    scanf("%d",&choice);
    if(choice==1)
    {
        getTrainDetails();
        getStationDetails();
    }
    else
        MainMenu();
}

int subMenuPassenger()
{
    printf("\nWelcome Passenger");
    int choice=1;
    while(choice==1)
    {
    printf("\nPress 1 to Display Train\nPress 2 to Log Out");
    printf("\nYour choice : ");
    scanf("%d",&choice);
    if(choice==1)
    {
        displayTrainDetails();
    }
    else
        MainMenu();
    }
}

int MainMenu()
{
    int choice;
    printf("\nPress 1 to Login\nPress 2 to Exit");
    printf("\nYour choice : ");
    scanf("%d",&choice);
    if(choice==1)
    {
        char *userallowed;
        userallowed=userlogin();
        if(strcmp(userallowed,"Admin")==0)
        {
            subMenuAdmin();
        }
        else if(strcmp(userallowed,"Operator")==0)
        {
            subMenuOperator();
        }
        else if(strcmp(userallowed,"Passenger")==0)
        {
            subMenuPassenger();
        }
        else
        {
            printf("\nSorry! Wrong username or password");
            printf("\nTry Again");
            MainMenu();
        }
    }
    else
        return 0;
}


int main()
{
    printf("\n------------------------------------------");
    printf("\n   Welcome to Train Console Application ");
    printf("\n------------------------------------------\n");
    int choice;

    MainMenu();

    printf("\n\n------------------------------------------------");
    printf("\nThanks for using the Train Console Application");
    printf("\n------------------------------------------------\n\n");
    return 1;
}

