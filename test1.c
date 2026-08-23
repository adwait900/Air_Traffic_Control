#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int Id = 10;
typedef struct 
{
    int hours;
    int minutes;
} TIME;

typedef struct FlightPlan
{
    int flight_id;
    TIME departure_time;
    TIME ETA;
    struct FlightPlan* next;
} FlightPlan;

typedef struct Bucket 
{
    int bucket_id;
    TIME start_time;
    TIME end_time;
    FlightPlan* flight_plans;
    struct Bucket* next;
} Bucket;

int timediff(TIME A, TIME B) 
{
    return (A.hours - B.hours) * 60 + (A.minutes - B.minutes);
}

int maxtime(TIME A, TIME B) 
{
    if (A.hours == B.hours && A.minutes == B.minutes)
        return 0;
    else if (A.hours > B.hours || (A.hours == B.hours && A.minutes > B.minutes))
        return -1;
    else
        return 1;
}

void cancel_flight_plan(Bucket* dashboard, int flight_id) 
{
    Bucket* current_bucket = dashboard;
    while (current_bucket != NULL) 
    {
        FlightPlan* prev = NULL;
        FlightPlan* current = current_bucket->flight_plans;
        while (current != NULL && current->flight_id != flight_id) 
        {
            prev = current;
            current = current->next;
        }

        if (current != NULL) 
        {
            if (prev == NULL) 
            {
                current_bucket->flight_plans = current->next;
            } else 
            {
                prev->next = current->next;
            }
            free(current);
            break;
        }

        current_bucket = current_bucket->next;
    }
}

void show_flight_status(Bucket* dashboard, int flight_id) 
{
    Bucket* current_bucket = dashboard;
    while (current_bucket != NULL) 
    {
        FlightPlan* current = current_bucket->flight_plans;
        while (current != NULL && current->flight_id != flight_id) 
        {
            current = current->next;
        }

        if (current != NULL) 
        {
            printf("Flight ID: %d\n", current->flight_id);
            printf("Departure Time: %d:%d\n", current->departure_time.hours, current->departure_time.minutes);
            printf("ETA: %d:%d\n", current->ETA.hours, current->ETA.minutes);
            return;
        }

        current_bucket = current_bucket->next;
    }

    printf("Flight ID %d not found.\n", flight_id);
}

void show_flight_plans_within_hour(Bucket* dashboard, TIME current_time) 
{
    TIME next_hour = current_time;
    next_hour.minutes = 0;
    next_hour.hours++;

    Bucket* current_bucket = dashboard;
    while (current_bucket != NULL) 
    {
        if (timediff(current_bucket->start_time, current_time) <= 0 &&
            timediff(current_bucket->end_time, next_hour) <= 0) 
            {
            printf("Bucket ID: %d\n", current_bucket->bucket_id);
            FlightPlan* current_flight = current_bucket->flight_plans;
            while (current_flight != NULL) 
            {
                printf("Flight ID: %d\n", current_flight->flight_id);
                printf("Departure Time: %d:%d\n", current_flight->departure_time.hours, current_flight->departure_time.minutes);
                printf("ETA: %d:%d\n", current_flight->ETA.hours, current_flight->ETA.minutes);
                current_flight = current_flight->next;
            }
        }
        current_bucket = current_bucket->next;
    }
}

Bucket* create_bucket(int bucket_id, TIME start_time, TIME end_time) 
{
    Bucket* new_bucket = (Bucket*)malloc(sizeof(Bucket));
    new_bucket->bucket_id = bucket_id;
    new_bucket->start_time = start_time;
    new_bucket->end_time = end_time;
    new_bucket->flight_plans = NULL;
    new_bucket->next = NULL;
    return new_bucket;
}

FlightPlan* create_flight_plan(int flight_id, TIME departure_time, TIME ETA) 
{
    FlightPlan* new_flight_plan = (FlightPlan*)malloc(sizeof(FlightPlan));
    new_flight_plan->flight_id = flight_id;
    new_flight_plan->departure_time = departure_time;
    new_flight_plan->ETA = ETA;
    new_flight_plan->next = NULL;
    return new_flight_plan;
}

void insert_flight_plan(Bucket **dashboard, FlightPlan *newFlightPlan)
{
    Bucket *Temp = *dashboard;
    Bucket *prev;
    while(Temp->start_time.hours < newFlightPlan->ETA.hours )
    {
        Temp = Temp->next;
    }
    if(Temp->start_time.hours == newFlightPlan->ETA.hours)
    {
        if(Temp->flight_plans == NULL)
        {
            Temp->flight_plans = newFlightPlan;
        }
        else
        {
            FlightPlan *current = Temp->flight_plans;
            FlightPlan *previous = NULL;

// If the flight plan list is empty or the new flight plan has the earliest departure time
            if(!current || current->departure_time.hours > newFlightPlan->departure_time.hours || (current->departure_time.hours == newFlightPlan->departure_time.hours && current->departure_time.minutes > newFlightPlan->departure_time.minutes))
            {
                newFlightPlan->next = current;
                Temp->flight_plans = newFlightPlan;
            }
            else
            {
                // Traverse the list to find the correct position for the new flight plan
                while(current && (current->departure_time.hours < newFlightPlan->departure_time.hours || (current->departure_time.hours == newFlightPlan->departure_time.hours && current->departure_time.minutes < newFlightPlan->departure_time.minutes)))
                {
                    previous = current;
                    current = current->next;
                }

                // Insert the new flight plan into the correct position
                newFlightPlan->next = current;
                if(previous)
                    previous->next = newFlightPlan;
                else
                    Temp->flight_plans = newFlightPlan;
            }

        }
    }

    
}
void Print(Bucket *bucket)  
{
    Bucket *temp = bucket;
    while (temp)
    {
        printf("\n");
        printf("Bucket ID: %d\n", temp->bucket_id);
        printf("Start Time: %d:%d\n", temp->start_time.hours, temp->start_time.minutes);
        printf("End Time: %d:%d\n", temp->end_time.hours, temp->end_time.minutes);
        FlightPlan *temp2 = temp->flight_plans;
        while (temp2)
        {
            printf("Flight ID: %d\n", temp2->flight_id);
            printf("Departure Time: %d:%d\n", temp2->departure_time.hours, temp2->departure_time.minutes);
            printf("ETA: %d:%d\n", temp2->ETA.hours, temp2->ETA.minutes);
            printf("\n");
            temp2 = temp2->next;
        }
        temp = temp->next;
        printf("\n");
    }
}
int main() 
{
    Bucket* dashboard = NULL;

    // Sample usage
    TIME current_time = {14, 0};
    int choice;
    Bucket *temp;
    temp = dashboard;

      for (int i = 0; i < 24; i++) 
      {
        Bucket* newBucket = malloc(sizeof(Bucket));
        newBucket->bucket_id = Id + i;
        newBucket->start_time.hours = i;
        newBucket->start_time.minutes = 0;
        newBucket->end_time.hours = i + 1;
        newBucket->end_time.minutes = 0;
        newBucket->flight_plans = NULL;   // Initially, no flight plans
        newBucket->next = NULL;

        // Link the new bucket to the existing list
        if(temp != NULL)
        {
            temp->next = newBucket;
            temp = temp->next;   
        }
        else if(temp == NULL)
        {
            temp = newBucket;
            dashboard = temp;
        }
    }


    // Sample flight plans

        int flightPlans[11][5] = {
        {101, 13, 45, 14, 15},   
        {102, 14, 0, 15, 45},   
        {103, 20, 30, 20, 4},   // Flight ID 103, departure time: 3:30 pm, ETA: 4:45 pm
        {104, 16, 15, 17, 30},   // Flight ID 104, departure time: 4:15 pm, ETA: 5:30 pm                    // Add 20 more flight plans with varying departure times and ETAs
        {105, 17, 0, 18, 30},
        {106, 18, 30, 19, 45},
        {107, 19, 15, 20, 30},
        {108, 0, 20, 0, 30},
        {109, 0, 40, 0, 28},
        {123, 11, 0, 12, 15},
        {124, 20, 0, 20, 45},
        };

    // Insert flight plans into the dashboard
    for (int i = 0; i < 11; i++) 
    {
        TIME ETA;
        TIME Depart;
        ETA.hours = flightPlans[i][3];
        ETA.minutes = flightPlans[i][4];
        Depart.hours = flightPlans[i][1];
        Depart.minutes = flightPlans[i][2];
        FlightPlan *a = create_flight_plan(flightPlans[i][0],Depart,ETA);
        insert_flight_plan(&dashboard,a);

    }

    printf("\n");
    Print(dashboard);
    while (1) 
    {
        printf("\n1. Insert a new flight plan\n");
        printf("2. Cancel a flight plan\n");
        printf("3. Show flight status\n");
        printf("4. Show flight plans within next hour\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1: 
            {
                int bucket_id, flight_id, dep_hour, dep_min, eta_hour, eta_min;
                printf("Enter flight ID: ");
                scanf("%d", &flight_id);
                printf("Enter departure time (hh:mm): ");
                scanf("%d %d", &dep_hour, &dep_min);
                printf("Enter ETA (hh:mm): ");
                scanf("%d %d", &eta_hour, &eta_min);
                TIME departure_time = {dep_hour, dep_min};
                TIME ETA = {eta_hour, eta_min};
                FlightPlan* new_flight_plan = create_flight_plan(flight_id, departure_time, ETA);
                if (dashboard == NULL) 
                {
                    TIME start_time = {dep_hour, 0};
                    TIME end_time = {start_time.hours + 1, 0};
                    dashboard = create_bucket(bucket_id, start_time, end_time);
                }
                insert_flight_plan(&dashboard, new_flight_plan);
                Print(dashboard);
                break;
            }
            case 2: 
            {
                int flight_id;
                printf("Enter flight ID to cancel: ");
                scanf("%d", &flight_id);
                cancel_flight_plan(dashboard, flight_id);
                Print(dashboard);
                break;
            }
            case 3: 
            {
                int flight_id;
                printf("Enter flight ID to show status: ");
                scanf("%d", &flight_id);
                show_flight_status(dashboard, flight_id);
                break;
            }
            case 4: 
            {
                printf("Showing flight plans within next hour:\n");
               
                break;
            }
            case 5: 
            {
                // Free allocated memory
                while (dashboard != NULL) 
                {
                    Bucket* temp = dashboard;
                    dashboard = dashboard->next;
                    FlightPlan* current_flight = temp->flight_plans;
                    while (current_flight != NULL) {
                        FlightPlan* temp_flight = current_flight;
                        current_flight = current_flight->next;
                        free(temp_flight);
                    }
                    free(temp);
                }
                return 0;
            }
            default: 
            {
                printf("Invalid choice! Please enter a valid option.\n");
                break;
            }
        }
    }

    return 0;
}