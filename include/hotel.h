#ifndef HOTEL_H
#define HOTEL_H

#include "common.h"

int load_hotels(const char *filename, Hotel hotels[], int max_hotels);
int get_hotels_for_destination(const char *destination, const Hotel hotels[], int num_hotels, Hotel dest_hotels[], int max_dest_hotels);
void print_hotels(const Hotel hotels[], int num_hotels);

#endif // HOTEL_H
