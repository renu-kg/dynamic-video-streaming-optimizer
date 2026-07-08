#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <math.h>

#define MAX_QUALITIES 6

/* Structure to store video quality information */
struct Quality
{
    char name[20];
    int bitrate;
};

/* Function to select best quality */
int selectQuality(struct Quality qualities[], int count, int bandwidth)
{
    int selected = 0;

    for(int i = 0; i < count; i++)
    {
        if(qualities[i].bitrate <= bandwidth)
            selected = i;
        else
            break;
    }

    return selected;
}

/* Function to check buffer health */
char* getBufferHealth(int buffer)
{
    if(buffer < 5)
        return "Poor";

    else if(buffer <= 10)
        return "Moderate";

    else if(buffer <= 20)
        return "Good";

    return "Excellent";
}

/* Function to check network status */
char* getNetworkStatus(int bandwidth)
{
    if(bandwidth < 1000)
        return "Poor";

    else if(bandwidth <= 3000)
        return "Moderate";

    else if(bandwidth <= 8000)
        return "Good";

    return "Excellent";
}

/* Helper function to clear the standard input buffer */
void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Main Function */
int main()
{
    struct Quality qualities[MAX_QUALITIES] =
    {
        {"240p", 300},
        {"360p", 700},
        {"480p", 1500},
        {"720p", 3000},
        {"1080p", 6000},
        {"4K", 15000}
    };

    int bufferSize = 0;
    int readings = 0;
    int bandwidth = 0;
    int totalBandwidth = 0;

    printf("Enter buffer size (seconds): ");
    while (1)
    {
        if (scanf("%d", &bufferSize) != 1)
        {
            printf("Invalid input. Please enter a valid integer for buffer size: ");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        if (bufferSize <= 0)
        {
            printf("Invalid buffer size. Must be greater than 0: ");
            continue;
        }
        break;
    }

    printf("Enter number of bandwidth readings: ");
    while (1)
    {
        if (scanf("%d", &readings) != 1)
        {
            printf("Invalid input. Please enter a valid integer for readings: ");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        if (readings <= 0)
        {
            printf("Invalid number of readings. Must be greater than 0: ");
            continue;
        }
        break;
    }

    printf("\n========== STREAMING OPTIMIZATION ==========\n");

    for(int i = 1; i <= readings; i++)
    {
        printf("\nEnter bandwidth reading %d (Kbps): ", i);
        while (1)
        {
            if (scanf("%d", &bandwidth) != 1)
            {
                printf("Invalid input. Please enter a valid integer for bandwidth: ");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            if (bandwidth <= 0)
            {
                printf("Invalid bandwidth. Must be greater than 0: ");
                continue;
            }
            break;
        }

        // Guard against cumulative overflow using INT_MAX limit
        if (totalBandwidth > INT_MAX - bandwidth)
        {
            printf("Warning: Bandwidth readings sum exceeded limit capacity. Capping total.\n");
            totalBandwidth = INT_MAX;
        }
        else
        {
            totalBandwidth += bandwidth;
        }

        int selected = selectQuality(qualities, MAX_QUALITIES, bandwidth);

        printf("Bandwidth       : %d Kbps\n", bandwidth);
        printf("Selected Quality: %s\n", qualities[selected].name);
        printf("Bitrate         : %d Kbps\n", qualities[selected].bitrate);
    }

    double averageBandwidth = (double)totalBandwidth / readings;

    // Epsilon bounds check for floating-point averageBandwidth
    if (fabs(averageBandwidth) < 1e-9)
    {
        averageBandwidth = 0.0;
    }

    int finalQuality = selectQuality(qualities, MAX_QUALITIES, (int)averageBandwidth);

    printf("\n========== FINAL STREAMING REPORT ==========\n");
    printf("Average Bandwidth : %.2f Kbps\n", averageBandwidth);
    printf("Selected Quality  : %s\n", qualities[finalQuality].name);
    printf("Required Bitrate  : %d Kbps\n", qualities[finalQuality].bitrate);
    printf("Buffer Health     : %s\n", getBufferHealth(bufferSize));
    printf("Network Status    : %s\n", getNetworkStatus((int)averageBandwidth));

    printf("\n========== OPTIMIZATION RESULT ==========\n");
    printf("Adaptive bitrate selection completed successfully.\n");
    printf("Video quality optimized according to bandwidth conditions.\n");
    printf("Streaming performance monitored using bandwidth and buffer analysis.\n");

    return 0;
}