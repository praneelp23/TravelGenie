#ifndef DESTINATION_H
#define DESTINATION_H

#include "common.h"

int load_destinations(const char *filename, Destination destinations[], int max_dest);
void print_destination(const Destination *dest);

#endif // DESTINATION_H
