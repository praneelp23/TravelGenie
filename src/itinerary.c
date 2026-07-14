#include "../include/itinerary.h"

int load_attractions(const char *filename, Attraction attractions[], int max_attractions) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open attractions database at '%s'\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Read header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) && count < max_attractions) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        // Destination,Attraction
        char *dest = strtok(line, ",");
        char *attr = strtok(NULL, ",");

        if (dest && attr) {
            strncpy(attractions[count].destination, dest, sizeof(attractions[count].destination) - 1);
            attractions[count].destination[sizeof(attractions[count].destination) - 1] = '\0';

            strncpy(attractions[count].attraction_name, attr, sizeof(attractions[count].attraction_name) - 1);
            attractions[count].attraction_name[sizeof(attractions[count].attraction_name) - 1] = '\0';
            count++;
        }
    }

    fclose(file);
    return count;
}

int get_attractions_for_destination(const char *destination, const Attraction attractions[], int num_attractions, Attraction dest_attractions[], int max_dest_attractions) {
    int count = 0;
    for (int i = 0; i < num_attractions; i++) {
        if (strcasecmp(attractions[i].destination, destination) == 0) {
            if (count < max_dest_attractions) {
                dest_attractions[count] = attractions[i];
                count++;
            }
        }
    }
    return count;
}

void generate_itinerary(const char *destination, const Attraction dest_attractions[], int num_dest_attractions, int days) {
    printf("\n==================================\n");
    printf("   DAY-WISE ITINERARY FOR %s\n", destination);
    printf("==================================\n");

    if (num_dest_attractions == 0) {
        printf("No specific attractions listed. Enjoy a free-form leisure vacation!\n");
        printf("==================================\n");
        return;
    }

    int attr_idx = 0;
    for (int d = 1; d <= days; d++) {
        printf("DAY %d:\n", d);
        
        // Morning Slot
        printf("  [Morning]   : ");
        if (attr_idx < num_dest_attractions) {
            printf("Visit %s\n", dest_attractions[attr_idx++].attraction_name);
        } else {
            printf("Leisurely walk around town, local breakfast, and relaxation.\n");
        }

        // Afternoon Slot
        printf("  [Afternoon] : ");
        if (attr_idx < num_dest_attractions) {
            printf("Explore %s\n", dest_attractions[attr_idx++].attraction_name);
        } else {
            printf("Lunch at a traditional local restaurant and local market shopping.\n");
        }

        // Evening Slot
        printf("  [Evening]   : ");
        if (attr_idx < num_dest_attractions) {
            printf("Check out %s followed by street food tasting.\n", dest_attractions[attr_idx++].attraction_name);
        } else {
            printf("Enjoy the sunset view and unwind at your hotel.\n");
        }

        printf("----------------------------------\n");
    }
    printf("==================================\n");
}
