#include<stdio.h>
#include<stdlib.h>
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

int userlogin()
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
        return 1;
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

    while(no_of_lines>0)
    {
        char un[20],pw[20];
        fscanf(f,"%s",un);
        fscanf(f," ");
        fscanf(f,"%s",pw);
        int a = strcmp(username,un);
        int b=strcmp(password,pw);
        if((a==0)&&(b==0))
        {
            return 1;
        }
        no_of_lines--;
    }
    return 0;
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
    for(int i=0;i<last->noOfStations;i++)
    {
        if(i==0)
            fprintf(f1,"\n  %d  %-15s      %d:%d      %d:%d",last->trainNo,last->stationName[i],last->arrHr[i],last->arrMin[i],last->depHr[i],last->depMin[i]);
        else
            fprintf(f1,"\n        %-15s      %d:%d      %d:%d",last->stationName[i],last->arrHr[i],last->arrMin[i],last->depHr[i],last->depMin[i]);
    }
    fclose(f);
    fclose(f1);
}

int main()
{
    printf("\n------------------------------------------");
    printf("\n   Welcome to Train Console Application ");
    printf("\n------------------------------------------\n");
    int choice;
    int userallowed=userlogin();
    while((choice!=3)&&(userallowed==1))
    {
        printf("\n------------------------------------------");
        printf("\nWhat would you like to do :");
        printf("\nPress 1 to Add Train\nPress 2 to Display Train\nPress 3 to Exit\n");
        printf("\nYour choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            getTrainDetails();
            getStationDetails();
            break;
        case 2:
            if(first!=NULL)
            {
                printf("\n\n%-8s %-15s %-15s %-15s %-15s %-15s","Train No","Train Name","Source station","Dest Station","Departure Time","Arrival Time");
                printf("%-15s %-15s %-15s","Station Name","Arrival Time","Departure Time");
                displayTrainDetails();
            }
            else
            {
                printf("\nThere are no trains available yet.");
            }
            break;
        case 3:
            break;
        default:
            printf("\nYou have entered a wrong choice.");
            break;
        }
    }
    if(userallowed==0)
        printf("\nYou have entered wrong username or password");
    printf("\n\n------------------------------------------------");
    printf("\nThanks for using the Train Console Application");
    printf("\n------------------------------------------------\n\n");
    return 1;
}
