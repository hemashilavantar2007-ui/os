#include <stdio.h>

struct process
{
    char process_name;
    int arr_time, bst_time, ct;
    int waiting_time, turn_around_time;
    int priority;
    int status;
} process_queue[10];

int main()
{
    int i, time = 0, completed = 0;
    int largest, limit;
    float wait_time = 0, turn_around_time = 0;
    float average_waiting_time, average_turn_around_time;

    printf("Enter Total Number of Processes: ");
    scanf("%d", &limit);

    if(limit <= 0 || limit > 10)
    {
        printf("Invalid number of processes\n");
        return 0;
    }

    for(i = 0; i < limit; i++)
    {
        process_queue[i].process_name = 'A' + i;

        printf("\nEnter Details For Process[%c]:\n",
               process_queue[i].process_name);

        printf("Enter Arrival Time: ");
        scanf("%d", &process_queue[i].arr_time);

        printf("Enter Burst Time: ");
        scanf("%d", &process_queue[i].bst_time);

        printf("Enter Priority: ");
        scanf("%d", &process_queue[i].priority);

        process_queue[i].status = 0;
    }

    printf("\nProcess Name\tAT\tBT\tPriority\tWT\tTAT");

    while(completed < limit)
    {
        largest = -1;

        for(i = 0; i < limit; i++)
        {
            if(process_queue[i].arr_time <= time &&
               process_queue[i].status == 0)
            {
                if(largest == -1 ||
                   process_queue[i].priority <
                   process_queue[largest].priority)
                {
                    largest = i;
                }
            }
        }

        if(largest == -1)
        {
            time++;
            continue;
        }

        time += process_queue[largest].bst_time;

        process_queue[largest].ct = time;

        process_queue[largest].waiting_time =
            time - process_queue[largest].arr_time -
            process_queue[largest].bst_time;

        process_queue[largest].turn_around_time =
            time - process_queue[largest].arr_time;

        process_queue[largest].status = 1;

        wait_time += process_queue[largest].waiting_time;
        turn_around_time +=
            process_queue[largest].turn_around_time;

        completed++;

        printf("\n%c\t\t%d\t%d\t%d\t\t%d\t%d",
            process_queue[largest].process_name,
            process_queue[largest].arr_time,
            process_queue[largest].bst_time,
            process_queue[largest].priority,
            process_queue[largest].waiting_time,
            process_queue[largest].turn_around_time);
    }

    average_waiting_time = wait_time / limit;
    average_turn_around_time = turn_around_time / limit;

    printf("\n\nAverage Waiting Time: %f",
           average_waiting_time);

    printf("\nAverage Turnaround Time: %f\n",
           average_turn_around_time);

    return 0;
}