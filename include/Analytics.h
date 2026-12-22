
#ifndef ANALYTICS_H
#define ANALYTICS_H

#include <string>
#include <unordered_map>

using namespace std;

class Analytics {
private:
    struct SalesData {
        string description;
        int quantity = 0;
        double revenue = 0;
    };

    unordered_map<string, SalesData> productSales;

public:
    bool loadSales(const string& filename);

    void generateDailyReport(const string& date);

    void displayPopularProducts();

    void displayOverallSummary();
};

#endif
