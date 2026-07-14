#ifndef ITINERARY_H
#define ITINERARY_H

#include "common.h"

int load_attractions(const char *filename, Attraction attractions[], int max_attractions);
int get_attractions_for_destination(const char *destination, const Attraction attractions[], int num_attractions, Attraction dest_attractions[], int max_dest_attractions);
void generate_itinerary(const char *destination, const Attraction dest_attractions[], int num_dest_attractions, int days);

#endif // ITINERARY_H
