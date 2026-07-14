#include "../include/expense.h"

double estimate_expenses(int days, double transport_cost, double hotel_price_per_day, double *food_activities) {
    // Estimate daily food and activity cost at 1800 INR per day
    *food_activities = 1800.0 * days;
    double total = transport_cost + (hotel_price_per_day * days) + (*food_activities);
    return total;
}

void print_expense_breakdown(int days, double transport_cost, double hotel_price_per_day, double food_activities, double total_budget) {
    double hotel_total = hotel_price_per_day * days;
    double total_estimated = transport_cost + hotel_total + food_activities;
    
    printf("\n==================================\n");
    printf("         EXPENSE BREAKDOWN\n");
    printf("==================================\n");
    printf("  Transport Mode Cost    : %.2f INR\n", transport_cost);
    printf("  Hotel Stay (%d Days)   : %.2f INR (%.2f/day)\n", days, hotel_total, hotel_price_per_day);
    printf("  Food & Sightseeing     : %.2f INR (1800/day)\n", food_activities);
    printf("----------------------------------\n");
    printf("  Total Estimated Cost   : %.2f INR\n", total_estimated);
    printf("  Your Budget            : %.2f INR\n", total_budget);
    printf("----------------------------------\n");

    double diff = total_budget - total_estimated;
    if (diff >= 0) {
        printf("  Status: WITHIN BUDGET (Remaining: %.2f INR)\n", diff);
    } else {
        printf("  Status: WARNING! EXCEEDS BUDGET BY %.2f INR\n", -diff);
        printf("  Suggestion: Choose a lower-cost hotel or cheaper transport mode.\n");
    }
    printf("==================================\n");
}
