#include "globals.h"

void reportingModule() {
    int choice;
    do {
        clearScreen();
        displayHeader("REPORTS & ANALYTICS", BRIGHT_MAGENTA);

        displayMenuOption(1, "Monthly Summary", true);
        displayMenuOption(2, "Yearly Summary", true);
        displayMenuOption(3, "Category Analysis", true);
        displayMenuOption(4, "Savings Report", true);
        displayMenuOption(5, "Export to File", true);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "|";
        for (int i = 0; i < 68; i++) cout << " ";
        cout << "|\n";

        displayMenuOption(0, "Back", true);

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "+";
        for (int i = 0; i < 68; i++) cout << "-";
        cout << "+\n";
        resetColor();

        cout << "\n";
        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Enter choice : ";
        resetColor();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1: generateMonthlySummary(); break;
        case 2: generateYearlySummary(); break;
        case 3: generateCategoryAnalysis(); break;
        case 4: generateSavingsReport(); break;
        case 5: exportReportToFile(); break;
        case 0: return;
        default:
            displayError("Invalid choice!");
            pressAnyKey();
        }
    } while (choice != 0);
}

double executeSumQuery(const string& table, const string& dateFilter) {
    stringstream query_ss;
    query_ss << "SELECT IFNULL(SUM(amount), 0) FROM " << table
        << " WHERE userID = " << CURRENT_USER_ID << " AND " << dateFilter << ";";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);
        if (mysql_num_rows(res) > 0) {
            row = mysql_fetch_row(res);
            double result = stod(row[0]);
            mysql_free_result(res);
            return result;
        }
        mysql_free_result(res);
    }
    return 0.0;
}

void generateMonthlySummary() {
    clearScreen();
    displayHeader("MONTHLY SUMMARY", BRIGHT_CYAN);

    int month, year;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Month (1-12): ";
    resetColor();
    cin >> month;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Year: ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    loadingAnimation("                         Analyzing data");

    stringstream monthStr;
    monthStr << year << "-" << setw(2) << setfill('0') << month << "-%";

    string monthFilterIncome = "date LIKE '" + monthStr.str() + "'";
    string monthFilterExpense = "date LIKE '" + monthStr.str() + "'";
    string monthFilterCommitment = "dueMonth = " + to_string(month) +
        " AND dueYear = " + to_string(year);

    double totalIncome = executeSumQuery("Income", monthFilterIncome);
    double totalFixedCommitment = executeSumQuery("Commitment", monthFilterCommitment);
    double totalVariableExpense = executeSumQuery("Expenses", monthFilterExpense);
    double totalSpending = totalFixedCommitment + totalVariableExpense;
    double remainBalance = totalIncome - totalSpending;
    double savingRatio = (totalIncome > 0) ? (remainBalance / totalIncome) * 100 : 0.0;

    string months[] = { "", "January", "February", "March", "April", "May", "June",
                      "July", "August", "September", "October", "November", "December" };

    displayStatusBar("Period: " + string(months[month]) + " " + to_string(year), "");

    cout << "\n";

    drawStatCard("INCOME", "RM", totalIncome, BRIGHT_GREEN);
    cout << "\n";

    // Expenses breakdown
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << "+";
    for (int i = 0; i < 48; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    string expTitle = "EXPENSES";
    int padding = (46 - expTitle.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << expTitle;
    for (int i = 0; i < 46 - padding - expTitle.length(); i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 48; i++) cout << "-";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << "Variable :  RM " << fixed << setprecision(2) << totalVariableExpense;
    int spaces = 50 - 14 - to_string(totalVariableExpense).length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << "Fixed :     RM " << totalFixedCommitment;
    spaces = 50 - 14 - to_string(totalFixedCommitment).length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 48; i++) cout << "-";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_RED);
    cout << "Total:     RM " << totalSpending;
    spaces = 51 - 14 - to_string(totalSpending).length();
    for (int i = 0; i < spaces; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 48; i++) cout << "=";
    cout << "+\n";
    resetColor();

    cout << "\n";

    if (remainBalance >= 0) {
        drawStatCard("NET BALANCE", "RM", remainBalance, BRIGHT_GREEN);
    }
    else {
        drawStatCard("DEFICIT", "RM", abs(remainBalance), BRIGHT_RED);
    }

    cout << "\n";

    // Financial Health
    displaySectionTitle("FINANCIAL HEALTH");

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Savings Rate: ";
    setColor(BRIGHT_YELLOW);
    cout << fixed << setprecision(1) << savingRatio << "%\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Status:       ";

    if (savingRatio >= 20) {
        setColor(BRIGHT_GREEN);
        cout << "EXCELLENT\n";
    }
    else if (savingRatio >= 10) {
        setColor(BRIGHT_YELLOW);
        cout << "GOOD\n";
    }
    else if (savingRatio > 0) {
        setColor(YELLOW);
        cout << "FAIR\n";
    }
    else {
        setColor(BRIGHT_RED);
        cout << "CRITICAL\n";
    }
    resetColor();

    pressAnyKey();
}

void generateYearlySummary() {
    clearScreen();
    displayHeader("YEARLY SUMMARY", BRIGHT_CYAN);

    int year;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Year: ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    loadingAnimation("                         Analyzing yearly data");

    string months[] = { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                      "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

    double yearlyIncome = 0.0;
    double yearlyExpenses = 0.0;

    displayStatusBar("Year: " + to_string(year), "");

    for (int m = 1; m <= 12; m++) {
        stringstream monthStr;
        monthStr << year << "-" << setw(2) << setfill('0') << m << "-%";

        string filter = "date LIKE '" + monthStr.str() + "'";
        string commitFilter = "dueMonth = " + to_string(m) + " AND dueYear = " + to_string(year);

        double income = executeSumQuery("Income", filter);
        double expenses = executeSumQuery("Expenses", filter);
        double commitments = executeSumQuery("Commitment", commitFilter);
        double totalExp = expenses + commitments;
        double balance = income - totalExp;

        yearlyIncome += income;
        yearlyExpenses += totalExp;

        if (income > 0 || totalExp > 0) {
            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << months[m] << "  ";
            setColor(BRIGHT_GREEN);
            cout << "In: " << setw(8) << right << fixed << setprecision(2) << income;
            setColor(BRIGHT_RED);
            cout << "  Out: " << setw(8) << totalExp;

            if (balance >= 0) {
                setColor(BRIGHT_GREEN);
                cout << "  [+" << setw(8) << balance << "]\n";
            }
            else {
                setColor(BRIGHT_RED);
                cout << "  [-" << setw(8) << abs(balance) << "]\n";
            }
            resetColor();
        }
    }

    double yearlyBalance = yearlyIncome - yearlyExpenses;

    cout << "\n";
    displaySectionTitle("YEARLY TOTAL");

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_GREEN);
    cout << "Income:   RM " << yearlyIncome << "\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << "Expenses: RM " << yearlyExpenses << "\n";

    for (int i = 0; i < 25; i++) cout << " ";
    if (yearlyBalance >= 0) {
        setColor(BRIGHT_GREEN);
        cout << "Savings:  RM " << yearlyBalance << "\n";
    }
    else {
        setColor(BRIGHT_RED);
        cout << "Deficit:  RM " << abs(yearlyBalance) << "\n";
    }
    resetColor();

    pressAnyKey();
}

void generateCategoryAnalysis() {
    clearScreen();
    displayHeader("CATEGORY ANALYSIS", BRIGHT_MAGENTA);

    int month, year;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Month (1-12): ";
    resetColor();
    cin >> month;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Year: ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    loadingAnimation("                         Analyzing categories");

    stringstream query_ss;
    query_ss << "SELECT category, SUM(amount) as total, COUNT(*) as count "
        << "FROM Expenses WHERE userID = " << CURRENT_USER_ID
        << " AND date LIKE '" << year << "-" << setw(2) << setfill('0') << month << "-%' "
        << "GROUP BY category ORDER BY total DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No expense data found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        string months[] = { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                          "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

        displayStatusBar("Period: " + string(months[month]) + " " + to_string(year), "");

        cout << "\n";

        double grandTotal = 0.0;
        vector<string> categories;
        vector<double> amounts;

        while ((row = mysql_fetch_row(res))) {
            grandTotal += stod(row[1]);
        }
        mysql_data_seek(res, 0);

        while ((row = mysql_fetch_row(res))) {
            string category = row[0];
            double total = stod(row[1]);
            int count = stoi(row[2]);
            double percentage = (grandTotal > 0) ? (total / grandTotal * 100) : 0.0;

            categories.push_back(category);
            amounts.push_back(total);

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << category << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_YELLOW);
            cout << "RM " << fixed << setprecision(2) << total;
            setColor(BRIGHT_CYAN);
            cout << " (" << fixed << setprecision(1) << percentage << "%)\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_BLACK);
            cout << count << " transactions\n\n";
            resetColor();
        }

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "TOTAL: RM " << fixed << setprecision(2) << grandTotal << "\n";

        drawSeparator(2);
        resetColor();

        // Visual Chart
        if (!categories.empty()) {
            cout << "\n";
            displaySubHeader("VISUAL BREAKDOWN");

            double maxVal = *max_element(amounts.begin(), amounts.end());
            if (maxVal == 0) maxVal = 1;

            for (size_t i = 0; i < categories.size(); i++) {
                drawCleanBar(categories[i], amounts[i], maxVal, BRIGHT_RED);
            }
        }

        mysql_free_result(res);
    }

    pressAnyKey();
}

void generateSavingsReport() {
    clearScreen();
    displayHeader("SAVINGS REPORT", BRIGHT_GREEN);

    int month, year;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Month (1-12): ";
    resetColor();
    cin >> month;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Year: ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    loadingAnimation("                         Calculating savings");

    stringstream monthStr;
    monthStr << year << "-" << setw(2) << setfill('0') << month << "-%";

    string filter = "date LIKE '" + monthStr.str() + "'";
    string commitFilter = "dueMonth = " + to_string(month) + " AND dueYear = " + to_string(year);

    double income = executeSumQuery("Income", filter);
    double expenses = executeSumQuery("Expenses", filter);
    double commitments = executeSumQuery("Commitment", commitFilter);
    double savings = income - expenses - commitments;
    double savingsRate = (income > 0) ? (savings / income * 100) : 0.0;

    string months[] = { "", "January", "February", "March", "April", "May", "June",
                      "July", "August", "September", "October", "November", "December" };

    displayStatusBar("Period: " + string(months[month]) + " " + to_string(year), "");

    cout << "\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Income:    RM " << fixed << setprecision(2) << income << "\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "Expenses:  RM " << (expenses + commitments) << "\n";

    drawSeparator(1);

    for (int i = 0; i < 25; i++) cout << " ";
    if (savings >= 0) {
        setColor(BRIGHT_GREEN);
        cout << "Savings:   RM " << savings << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Rate:      " << fixed << setprecision(1) << savingsRate << "%\n\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Status: ";

        if (savingsRate >= 20) {
            cout << "EXCELLENT\n";
        }
        else if (savingsRate >= 10) {
            cout << "GOOD\n";
        }
        else {
            cout << "FAIR\n";
        }
    }
    else {
        setColor(BRIGHT_RED);
        cout << "Deficit:   RM " << abs(savings) << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Rate:      " << fixed << setprecision(1) << abs(savingsRate) << "%\n\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Status: OVER BUDGET\n";
    }
    resetColor();

    pressAnyKey();
}

void generateTrendAnalysis() {
    // Placeholder for future implementation
    displayInfo("Feature coming soon!");
    pressAnyKey();
}

void generateComparisonReport() {
    // Placeholder for future implementation
    displayInfo("Feature coming soon!");
    pressAnyKey();
}

void exportReportToFile() {
    clearScreen();
    displayHeader("EXPORT REPORT", BRIGHT_GREEN);

    int month, year;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Month (1-12): ";
    resetColor();
    cin >> month;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Year: ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    string filename = "Report_" + to_string(month) + "_" + to_string(year) + ".txt";

    loadingAnimation("                         Generating file");

    ofstream outFile(filename);

    if (!outFile.is_open()) {
        displayError("Failed to create file!");
        pressAnyKey();
        return;
    }

    stringstream monthStr;
    monthStr << year << "-" << setw(2) << setfill('0') << month << "-%";

    string filter = "date LIKE '" + monthStr.str() + "'";
    string commitFilter = "dueMonth = " + to_string(month) + " AND dueYear = " + to_string(year);

    double income = executeSumQuery("Income", filter);
    double expenses = executeSumQuery("Expenses", filter);
    double commitments = executeSumQuery("Commitment", commitFilter);
    double balance = income - expenses - commitments;

    outFile << "========================================\n";
    outFile << "   FINANCIAL REPORT: " << month << "/" << year << "\n";
    outFile << "   Generated: " << getCurrentDate() << "\n";
    outFile << "========================================\n\n";
    outFile << "Total Income:         RM " << fixed << setprecision(2) << income << "\n";
    outFile << "Variable Expenses:    RM " << expenses << "\n";
    outFile << "Fixed Commitments:    RM " << commitments << "\n";
    outFile << "----------------------------------------\n";
    outFile << "Net Balance:          RM " << balance << "\n";

    if (income > 0) {
        double savingsRate = (balance / income) * 100;
        outFile << "Savings Rate:         " << savingsRate << "%\n";
    }

    outFile.close();

    displaySuccess("Report saved to " + filename);

    pressAnyKey();
}