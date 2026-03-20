#include <stdio.h>

int main() {
    int arrival_times[] = {1, 2, 3, 5, 6, 8, 11, 12, 15, 16, 19};
    int n = 11;

    int bucket_size = 10;       // Maximum queue size (bytes)
    int output_rate = 1;        // 1 byte per second
    int packet_size = 4;        // Each packet size

    int bucket_content = 0;     // Current bytes in bucket
    int current_time = 0;
    int i = 0;

    printf("Time\tBucket_Content\tStatus\n");
    printf("-------------------------------------------------\n");

    // Simulate until last packet is processed
    while (current_time <= 25) {

        // Leak bytes (1 byte per second)
        if (bucket_content > 0) {
            bucket_content -= output_rate;
            if (bucket_content < 0)
                bucket_content = 0;
        }

        // Check if packet arrives at this time
        if (i < n && current_time == arrival_times[i]) {

            if (bucket_content + packet_size <= bucket_size) {
                bucket_content += packet_size;
                printf("%d\t%d\t\tPacket %d Conforming (Accepted)\n",
                       current_time, bucket_content, i+1);
            } else {
                printf("%d\t%d\t\tPacket %d Non-Conforming (Dropped)\n",
                       current_time, bucket_content, i+1);
            }
            i++;
        }

        current_time++;
    }

    return 0;
}