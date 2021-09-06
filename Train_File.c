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
}

void displayTrainDetails()
{
    struct TrainDetails *iterator = (struct TrainDetails *)malloc(1*sizeof(struct TrainDetails));
    iterator=first;
    printf("\n------------------------------------------------------------");
    printf("\n%-15s %s"," ","Train Details");
    for(int i=0;i<noOfTrains;i++)
    {
        printf("\n---------------------------------------------------------------");
        printf("\nTrain %d",i+1);
        printf("\n\n%-8s %-15s %-15s %-15s %-15s %-15s","Train No","Train Name","Source station","Dest Station","Departure Time","Arrival Time");
        printf("\n\n  %d   %-15s %-15s %-15s      %d:%d           %d:%d",iterator->trainNo,iterator->trainName,iterator->sourceStation,iterator->destinationStation,iterator->departureHr,iterator->departureMin,iterator->arrivalHr,iterator->arrivalMin);
        printf("\n\n\t\tRoute Details");
        printf("\n\n\t%-15s %-15s %-15s","Station Name","Arrival Time","Departure Time");
        for(int i=0;i<iterator->noOfStations;i++)
        {
            printf("\n\t%-15s      %d:%d      %d:%d",iterator->stationName[i],iterator->arrHr[i],iterator->arrMin[i],iterator->depHr[i],iterator->depMin[i]);
        }
        iterator=iterator->next;
    }
}

void addToFile(FILE *f)
{
    fprintf(f,"\n");
    fprintf(f,"\n---------------------------------------------------------------");
    fprintf(f,"\n\n%-8s %-15s %-15s %-15s %-15s %-15s","Train No","Train Name","Source station","Dest Station","Departure Time","Arrival Time");
    fprintf(f,"\n\n  %d   %-15s %-15s %-15s      %d:%d           %d:%d",last->trainNo,last->trainName,last->sourceStation,last->destinationStation,last->departureHr,last->departureMin,last->arrivalHr,last->arrivalMin);
    fprintf(f,"\n\n\t\tRoute Details");
    fprintf(f,"\n\n\t%-15s %-15s %-15s","Station Name","Arrival Time","Departure Time");
    for(int i=0;i<last->noOfStations;i++)
    {
        fprintf(f,"\n\t%-15s      %d:%d      %d:%d",last->stationName[i],last->arrHr[i],last->arrMin[i],last->depHr[i],last->depMin[i]);
    }
}

void displayFromFile(FILE *f1)
{
    printf("\n");
    fseek(f1, 0, SEEK_SET);
    if(f1==NULL)
    {
        printf("File does not exists");
    }
    else
    {
        char line[256];
        while (fgets(line, sizeof(line), f1))
        {
            printf("%s", line);
        }
    }
}

int main()
{
    FILE *f;
    f=fopen("train.txt","a+");
    if(f==NULL)
    {
        printf("File does not exists");
        return 1;
    }
    printf("\n------------------------------------------");
    printf("\n   Welcome to Train Console Application");
    int choice;
    while(choice!=4)
    {
        printf("\n------------------------------------------");
        printf("\nWhat would you like to do :");
        printf("\nPress 1 to Add Train\nPress 2 to Display Train\nPress 3 to Display From File\nPress 4 to Exit\n");
        printf("\nYour choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            getTrainDetails();
            getStationDetails();
            addToFile(f);
            break;
        case 2:
            if(first!=NULL)
            {
                displayTrainDetails();
            }
            else
            {
                printf("\nThere are no trains available yet.");
            }
            break;
        case 3:
            displayFromFile(f);
            break;
        case 4:
            fclose(f);
            break;
        default:
            printf("\nYou have entered a wrong choice.");
            break;
        }
    }
    printf("\n\n------------------------------------------------");
    printf("\nThanks for using the Train Console Application");
    printf("\n------------------------------------------------\n\n");
    return 1;
}
