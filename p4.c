#include <stdio.h>

struct process
{
    char name;
    int at, bt, rt, wt, tt, ct;
} p[10];

int main()
{
    int n, tq, time = 0;
    int i, j, completed = 0;
    int q[1000], front = 0, rear = 0;
    int temp;
    float avgwt = 0, avgtt = 0;

    printf("Enter no of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        p[i].name = 'A' + i;

        printf("Enter arrival time and burst time of process %c: ",
               p[i].name);
        scanf("%d%d", &p[i].at, &p[i].bt);

        p[i].rt = p[i].bt;
    }

    printf("Enter the time quantum: ");
    scanf("%d", &tq);

    if(tq <= 0 || n <= 0 || n > 10)
    {
        printf("Invalid input\n");
        return 0;
    }

    // Sort processes by arrival time
    for(i = 0; i < n-1; i++)
    {
        for(j = i+1; j < n; j++)
        {
            if(p[i].at > p[j].at)
            {
                struct process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    time = p[0].at;
    i = 0;

    // Insert arrived processes
    while(i < n && p[i].at <= time)
    {
        q[rear++] = i++;
    }

    printf("\nProcess execution order: ");

    while(completed < n)
    {
        if(front == rear)
        {
            time = p[i].at;

            while(i < n && p[i].at <= time)
                q[rear++] = i++;
        }

        int k = q[front++];

        int run;

        if(p[k].rt <= tq)
            run = p[k].rt;
        else
            run = tq;

        time += run;
        p[k].rt -= run;

        printf("%c ", p[k].name);

        // Add newly arrived processes
        while(i < n && p[i].at <= time)
            q[rear++] = i++;

        if(p[k].rt == 0)
        {
            p[k].ct = time;
            p[k].tt = p[k].ct - p[k].at;
            p[k].wt = p[k].tt - p[k].bt;
            completed++;
        }
        else
        {
            q[rear++] = k;
        }
    }

    printf("\n\nName\tAT\tBT\tWT\tTAT\n");

    for(i = 0; i < n; i++)
    {
        avgwt += p[i].wt;
        avgtt += p[i].tt;

        printf("%c\t%d\t%d\t%d\t%d\n",
        p[i].name, p[i].at, p[i].bt,
        p[i].wt, p[i].tt);
    }

    printf("\nAverage waiting time: %f", avgwt/n);
    printf("\nAverage turnaround time: %f\n", avgtt/n);

    return 0;
}