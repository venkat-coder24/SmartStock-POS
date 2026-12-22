
#include "Analytics.h"
#include <iostream>

using namespace std;

int main() {
    Analytics analytics;

    cout << "===== SMARTSTOCK POS =====\n";
    cout << "SALES ANALYTICS\n";

    if (!analytics.loadSales("data/sales.csv")) {
        cout << "Complete at least one successful checkout first.\n";
        return 1;
    }

    string date;
    cout << "\nEnter report date (YYYY-MM-DD): ";
    cin >> date;

    analytics.generateDailyReport(date);
    analytics.displayOverallSummary();
    analytics.displayPopularProducts();

    return 0;
}
