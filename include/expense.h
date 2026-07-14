#ifndef EXPENSE_H
#define EXPENSE_H

#include "common.h"

double estimate_expenses(int days, double transport_cost, double hotel_price_per_day, double *food_activities);
void print_expense_breakdown(int days, double transport_cost, double hotel_price_per_day, double food_activities, double total_budget);

#endif // EXPENSE_H
