#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int noOfTrains;
int MainMenu();

struct TrainDetails
{
    int trainNo,noOfTickets,departureHr,departureMin,arrivalHr,arrivalMin;
    char trainName[15],sourceStation[15],destinationStation[15],departureTime[15],arrivalTime[15],depTime[15],arrTime[15];;
    char stationName[10][15];
    int noOfStations,arrHr[10],arrMin[10],depHr[10],depMin[10];
    struct TrainDetails *next;
};

struct TrainDetails *last = NULL;

char* userLoginAndReturnRole()
{
    char username[20],password[20];
    printf("\nEnter your username : ");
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
    fclose(f);
    return (char*)"0";
}

void getTrainDetails()
{
    printf("\nEnter Train Number : ");
    scanf("%d",&last->trainNo);
    printf("\nEnter number of tickets in train : ");
    scanf("%d",&last->noOfTickets);
    printf("\nEnter Train Name : ");
    scanf("\n%s",last->trainName);
    printf("\nEnter Source Station : ");
    scanf("\n%s",last->sourceStation);
    printf("\nEnter Destination Station : ");
    scanf("\n%s",last->destinationStation);
    printf("\nEnter Departure Time as hh:mm format : ");
    scanf("%02d:%02d",&last->departureHr,&last->departureMin);
    printf("\nEnter Arrival Time as hh:mm format : ");
    scanf("%02d:%02d",&last->arrivalHr,&last->arrivalMin);
    last->next = NULL;
}

void getStationDetails()
{
    printf("\nEnter the no. of stations (less than 10): ");
    scanf("%d",&last->noOfStations);
    for(int i=0;i<last->noOfStations;i++)
    {
        printf("\nEnter station name : ");
        scanf("\n%s",last->stationName[i]);
        printf("\nEnter Arrival Time as hh:mm format : ");
        scanf("%02d:%02d",&last->arrHr[i],&last->arrMin[i]);
        printf("\nEnter Departure Time as hh:mm format : ");
        scanf("%02d:%02d",&last->depHr[i],&last->depMin[i]);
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
        return;
    }
    fprintf(f,"%-8d %-4d %-15s %-15s %-15s %d:%d %d:%d\n",last->trainNo,last->noOfTickets,last->trainName,last->sourceStation,last->destinationStation,last->departureHr,last->departureMin,last->arrivalHr,last->arrivalMin);
    if(f1==NULL)
    {
        printf("File does not exists");
        return;
    }
    for(int i=0;i<last->noOfStations;i++)
    {
        fprintf(f1,"%d %-15s %d:%d %d:%d\n",last->trainNo,last->stationName[i],last->arrHr[i],last->arrMin[i],last->depHr[i],last->depMin[i]);
    }
    fclose(f);
    fclose(f1);
}

void displayStationDetails(int trainNo)
{
    FILE *f1;
    f1=fopen("routedetails.txt","r");

    int no_of_lines=0;
    for (int c=getc(f1);c!=EOF;c=getc(f1))
    {
        if (c=='\n')
        {
            no_of_lines=no_of_lines+1;
        }
    }

    fseek(f1,0,SEEK_SET);

    while(no_of_lines>0)
    {
        int n;
        fscanf(f1,"%d",&n);
        fscanf(f1," ");
        char word[20];

        if(n==trainNo)
        {
            fscanf(f1,"%s",word);
            printf("%-15s",word);
            fscanf(f1," ");
            fscanf(f1,"%s",word);
            printf("%-15s",word);
            fscanf(f1,"%s",word);
            printf("%-15s\n",word);
            printf("%-111s"," ");
        }
        else
        {
            fscanf(f1,"%s",word);
            fscanf(f1,"%s",word);
            fscanf(f1,"%s",word);
        }
        no_of_lines--;
    }

    fclose(f1);
}

void displayTrainDetails()
{
    printf("\n%-15s %-15s %-15s %-15s %-15s %-15s %-15s","Train Number","No Of Tickets","Train Name","Source","Destination","Departure Time","Arrival Time");
    printf("%-15s %-15s %-15s","Station Name","ArrivalTime","DestinationTime");
    last = (struct TrainDetails *)malloc(1*sizeof(struct TrainDetails));

    FILE *f1;
    f1=fopen("traindetails.txt","r");

    int no_of_lines=0;
    for (int c=getc(f1);c!=EOF;c=getc(f1))
    {
        if (c=='\n')
        {
            no_of_lines=no_of_lines+1;
        }
    }

    fseek(f1,0,SEEK_SET);

    while(no_of_lines>0)
    {
        fscanf(f1,"%d %d %s %s %s %s %s\n",&last->trainNo,&last->noOfTickets,last->trainName,last->sourceStation,last->destinationStation,last->departureTime,last->arrivalTime);
        printf("\n%-15d %-15d %-15s %-15s %-15s %-15s %-15s",last->trainNo,last->noOfTickets,last->trainName,last->sourceStation,last->destinationStation,last->departureTime,last->arrivalTime);
        displayStationDetails(last->trainNo);
        no_of_lines--;
    }
    fclose(f1);
}

int addTrain()
{
    last = (struct TrainDetails *)malloc(1*sizeof(struct TrainDetails));
    getTrainDetails();
    getStationDetails();
    addToFile();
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
        printf("\n1 to Add Operator\n2 to Display Train\n3 to Log Out");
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
    int choice=1;
    while(choice!=2)
    {
        printf("\n1 to Add Train\n2 to Log Out");
        printf("\nYour choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            addTrain();
            break;
        case 2:
            printf("\nLogging Out...\n");
            MainMenu();
            break;
        default:
            printf("\nWrong choice");
        }
    }
}

int subMenuPassenger()
{
    printf("\nWelcome Passenger");
    int choice=1;
    while(choice==1)
    {
        printf("\n1 to Display Train\n2 to Log Out");
        printf("\nYour choice : ");
        scanf("%d",&choice);
        switch(choice)
        {
        case 1:
            displayTrainDetails();
            break;
        case 2:
            printf("\nLogging Out...\n");
            MainMenu();
            break;
        default:
            printf("\nWrong choice ");
        }
    }
}

int MainMenu()
{
    int choice=1;
    while(choice!=2)
    {
        printf("\n1 to Login\n2 to Exit");
        printf("\nYour choice : ");
        scanf("%d",&choice);
        char *roleofuser;
        switch(choice)
        {
        case 1:
            roleofuser=userLoginAndReturnRole();
            if(strcmp(roleofuser,"Admin")==0)
            {
                subMenuAdmin();
            }
            else if(strcmp(roleofuser,"Operator")==0)
            {
                subMenuOperator();
            }
            else if(strcmp(roleofuser,"Passenger")==0)
            {
                subMenuPassenger();
            }
            else
            {
                printf("\nSorry! Wrong username or password");
                printf("\nTry Again");
            }
            break;
        case 2:
            break;
        default:
            printf("\nWrong Choice");
        }
    }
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
