#ifndef HISTORY_H
#define HISTORY_H

#include "common.h"

int load_history(const char *filename, TripHistory history[], int max_history);
bool save_trip(const char *filename, const char *username, const char *destination);
void display_user_history(const char *username, const TripHistory history[], int num_history);

#endif // HISTORY_H
