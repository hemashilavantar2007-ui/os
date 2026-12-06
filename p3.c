#include <stdio.h>

int main()
{
    int time, burst_time[10], at[10];
    int sum_burst_time = 0, smallest, n, i;
    int sumt = 0, sumw = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        printf("Enter arrival time for P%d: ", i+1);
        scanf("%d", &at[i]);

        printf("Enter burst time for P%d: ", i+1);
        scanf("%d", &burst_time[i]);

        sum_burst_time += burst_time[i];
    }

    burst_time[9] = 9999;

    for(time = 0; time < sum_burst_time;)
    {
        smallest = 9;

        for(i = 0; i < n; i++)
        {
            if(at[i] <= time &&
               burst_time[i] > 0 &&
               burst_time[i] < burst_time[smallest])
            {
                smallest = i;
            }
        }

        printf("P[%d]\t| Completion Time: %d\t| Waiting Time: %d\n",
        smallest+1,
        time + burst_time[smallest],
        time - at[smallest]);

        sumt += time + burst_time[smallest] - at[smallest];
        sumw += time - at[smallest];

        time += burst_time[smallest];
        burst_time[smallest] = 0;
    }

    printf("\nAverage Waiting Time = %f", sumw * 1.0 / n);
    printf("\nAverage Turnaround Time = %f\n", sumt * 1.0 / n);

    return 0;
}