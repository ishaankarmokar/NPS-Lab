#include <stdio.h>

int main() {

    int n;
    double arrival[100];

    // Token bucket parameters
    double r = 10.0;            // Token rate (KB/sec)
    double bucket_size = 50.0;  // Bucket capacity (KB)
    double tokens = 50.0;       // Initially full
    double packet_size = 15.0;  // Packet size (KB)

    double last_time = 0.0;

    printf("Enter number of packets: ");
    scanf("%d", &n);

    printf("Enter arrival times of packets (in seconds):\n");
    for(int i = 0; i < n; i++) {
        scanf("%lf", &arrival[i]);
    }

    printf("\nTime\tTokens Before\tStatus\t\tTokens After\n");
    printf("-----------------------------------------------------------\n");

    for(int i = 0; i < n; i++) {

        double current_time = arrival[i];

        // Add tokens based on time difference
        double time_diff = current_time - last_time;
        tokens += r * time_diff;

        if(tokens > bucket_size)
            tokens = bucket_size;

        printf("%.2f\t%.2f\t\t", current_time, tokens);

        if(tokens >= packet_size) {
            tokens -= packet_size;
            printf("Sent\t\t%.2f\n", tokens);
        } else {
            printf("Queued (Not enough tokens)\t%.2f\n", tokens);
        }

        last_time = current_time;
    }

    return 0;
}