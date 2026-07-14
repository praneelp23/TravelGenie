#ifndef TRANSPORT_H
#define TRANSPORT_H

#include "common.h"

int load_transports(const char *filename, Transport transports[], int max_transports);
int get_transports_for_destination(const char *destination, const Transport transports[], int num_transports, Transport dest_transports[], int max_dest_transports);
void print_transports(const Transport transports[], int num_transports);

#endif // TRANSPORT_H
