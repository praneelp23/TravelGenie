#include "../include/transport.h"

int load_transports(const char *filename, Transport transports[], int max_transports) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open transport database at '%s'\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Read header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) && count < max_transports) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        // Destination,TransportType,Cost
        char *dest = strtok(line, ",");
        char *type = strtok(NULL, ",");
        char *cost_str = strtok(NULL, ",");

        if (dest && type && cost_str) {
            strncpy(transports[count].destination, dest, sizeof(transports[count].destination) - 1);
            transports[count].destination[sizeof(transports[count].destination) - 1] = '\0';

            strncpy(transports[count].transport_type, type, sizeof(transports[count].transport_type) - 1);
            transports[count].transport_type[sizeof(transports[count].transport_type) - 1] = '\0';

            transports[count].cost = atof(cost_str);
            count++;
        }
    }

    fclose(file);
    return count;
}

int get_transports_for_destination(const char *destination, const Transport transports[], int num_transports, Transport dest_transports[], int max_dest_transports) {
    int count = 0;
    for (int i = 0; i < num_transports; i++) {
        if (strcasecmp(transports[i].destination, destination) == 0) {
            if (count < max_dest_transports) {
                dest_transports[count] = transports[i];
                count++;
            }
        }
    }
    return count;
}

void print_transports(const Transport transports[], int num_transports) {
    printf("\n--- Available Transport Modes ---\n");
    if (num_transports == 0) {
        printf("No transport database found for this destination.\n");
        return;
    }
    for (int i = 0; i < num_transports; i++) {
        printf("  %d. %s | Cost: %.2f INR\n", 
               i + 1, 
               transports[i].transport_type, 
               transports[i].cost);
    }
}
