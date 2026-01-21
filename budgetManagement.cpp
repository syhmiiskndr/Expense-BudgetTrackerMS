// budgetManagement.cpp
#include "globals.h"

void budgetManagementMenu() {
    int choice;
    do {
        clearScreen();
        displayHeader("BUDGET MANAGEMENT", BRIGHT_CYAN);

        displayMenuOption(1, "Set Budget", true);
        displayMenuOption(2, "View Performance", true);
        displayMenuOption(3, "All Budgets", true);
        displayMenuOption(4, "Delete Budget", true);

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
        cout << "Enter choice: ";
        resetColor();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1: setBudget(); break;
        case 2: generatePerformanceReport(); break;
        case 3: viewAllBudgets(); break;
        case 4: deleteBudget(); break;
        case 0: return;
        default:
            displayError("Invalid choice!");
            pressAnyKey();
        }
    } while (choice != 0);
}

void setBudget() {
    clearScreen();
    displayHeader("SET BUDGET", BRIGHT_GREEN);

    string category;
    int month, year, categoryChoice;
    double plannedAmount;

    do {
        displaySectionTitle("CATEGORIES");

        displayMenuOption(1, "FOOD & BEVERAGE", true);
        displayMenuOption(2, "GROCERIES", true);
        displayMenuOption(3, "SHOPPING", true);
        displayMenuOption(4, "ENTERTAINMENT", true);
        displayMenuOption(5, "BILLS & FEES", true);
        displayMenuOption(6, "TRAVEL", true);
        displayMenuOption(7, "OTHERS", true);
        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "+";
        for (int i = 0; i < 68; i++) cout << "-";
        cout << "+\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Enter category choice : ";
        resetColor();
        cin >> categoryChoice;
        //getline(cin, categoryChoice);

        switch (categoryChoice) {
        case 1: category = "FOOD & BEVERAGE";
            break;
        case 2: category = "GROCERIES";
            break;
        case 3: category = "SHOPPING";
            break;
        case 4: category = "ENTERTAINMENT";
            break;
        case 5: category = "BILLS & FEES";
            break;
        case 6: category = "TRAVEL";
            break;
        case 7: category = "OTHERS";
        default:
            displayError("Invalid choice! Choose (1 - 7)");
        }
    } while (categoryChoice < 1 || categoryChoice > 7);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Month (1-12) : ";
    resetColor();
    cin >> month;

    if (month < 1 || month > 12) {
        cin.ignore(10000, '\n');
        displayError("Invalid month!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Year : ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Budget Amount (RM) : ";
    resetColor();
    cin >> plannedAmount;
    cin.ignore(10000, '\n');

    if (plannedAmount <= 0) {
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Setting budget");

    stringstream query_ss;
    query_ss << "INSERT INTO Budget(userID, category, month, year, plannedAmount) VALUES('"
        << CURRENT_USER_ID << "', '" << category << "', '" << month << "', '"
        << year << "', '" << fixed << setprecision(2) << plannedAmount << "') "
        << "ON DUPLICATE KEY UPDATE plannedAmount = '" << plannedAmount << "';";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        displaySuccess("Budget RM " + to_string(plannedAmount) + " set for " + category);
    }
    else {
        displayError("Failed to set budget!");
    }

    pressAnyKey();
}

void generatePerformanceReport() {
    clearScreen();
    displayHeader("BUDGET PERFORMANCE", BRIGHT_CYAN);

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

    loadingAnimation("                         Generating report");

    stringstream query_ss;
    query_ss << "SELECT B.category, B.plannedAmount, IFNULL(SUM(E.amount), 0) AS actualSpent "
        << "FROM Budget B LEFT JOIN Expenses E ON B.category = E.category "
        << "AND E.userID = B.userID AND E.date LIKE '" << year << "-"
        << setw(2) << setfill('0') << month << "-%' "
        << "WHERE B.userID = " << CURRENT_USER_ID << " AND B.month = " << month
        << " AND B.year = " << year << " GROUP BY B.category, B.plannedAmount;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No budget data for " + to_string(month) + "/" + to_string(year));
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        string months[] = { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                          "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

        displayStatusBar("Period: " + string(months[month]) + " " + to_string(year), "");

        cout << "\n";

        double totalPlanned = 0.0;
        double totalActual = 0.0;
        vector<string> categories;
        vector<double> values;

        while ((row = mysql_fetch_row(res))) {
            string category = row[0];
            double planned = stod(row[1]);
            double actual = stod(row[2]);
            double variance = planned - actual;

            categories.push_back(category);
            values.push_back(actual);

            totalPlanned += planned;
            totalActual += actual;

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << category << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_GREEN);
            cout << "Budget:  RM " << fixed << setprecision(2) << planned << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            if (actual > planned) {
                setColor(BRIGHT_RED);
                cout << "Spent:   RM " << actual << " [OVER]\n";
            }
            else {
                setColor(BRIGHT_YELLOW);
                cout << "Spent:   RM " << actual << " [GOOD]\n";
            }

            for (int i = 0; i < 25; i++) cout << " ";
            if (variance >= 0) {
                setColor(BRIGHT_GREEN);
                cout << "Balance: RM +" << variance << "\n\n";
            }
            else {
                setColor(BRIGHT_RED);
                cout << "Over by: RM " << abs(variance) << "\n\n";
            }
            resetColor();
        }

        double overallVariance = totalPlanned - totalActual;

        displaySectionTitle("SUMMARY");

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Total Budget: RM " << totalPlanned << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Total Spent:  RM " << totalActual << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        if (overallVariance >= 0) {
            setColor(BRIGHT_GREEN);
            cout << "Remaining:    RM +" << overallVariance << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            cout << "Status:       WITHIN BUDGET\n";
        }
        else {
            setColor(BRIGHT_RED);
            cout << "Over by:      RM " << abs(overallVariance) << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            cout << "Status:       OVER BUDGET\n";
        }
        resetColor();

        // Visual Chart
        if (!categories.empty()) {
            cout << "\n";
            displaySubHeader("VISUAL BREAKDOWN");

            double maxVal = *max_element(values.begin(), values.end());
            if (maxVal == 0) maxVal = 1;

            for (size_t i = 0; i < categories.size(); i++) {
                drawCleanBar(categories[i], values[i], maxVal, BRIGHT_YELLOW);
            }
        }

        mysql_free_result(res);
    }

    pressAnyKey();
}

void viewAllBudgets() {
    clearScreen();
    displayHeader("ALL BUDGETS", BRIGHT_CYAN);

    stringstream query_ss;
    query_ss << "SELECT category, plannedAmount, month, year FROM Budget "
        << "WHERE userID = " << CURRENT_USER_ID
        << " ORDER BY year DESC, month DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No budgets found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        int count = 0;
        double total = 0.0;

        while ((row = mysql_fetch_row(res))) {
            double amount = stod(row[1]);
            total += amount;
            count++;

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << row[0] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_GREEN);
            cout << "RM " << fixed << setprecision(2) << amount << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "Period: " << row[2] << "/" << row[3] << "\n\n";
            resetColor();
        }

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Total Budgets: " << count << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Total Amount:  RM " << fixed << setprecision(2) << total << "\n";

        drawSeparator(2);
        resetColor();

        mysql_free_result(res);
    }

    pressAnyKey();
}

void deleteBudget() {
    clearScreen();
    displayHeader("DELETE BUDGET", BRIGHT_RED);

    stringstream query_ss;
    query_ss << "SELECT category, month, year, plannedAmount FROM Budget "
        << "WHERE userID = " << CURRENT_USER_ID
        << " ORDER BY year DESC, month DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No budgets to delete");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        int index = 1;
        vector<std::tuple<string, int, int>> budgetList;

        while ((row = mysql_fetch_row(res))) {
            budgetList.push_back(std::make_tuple(row[0], stoi(row[1]), stoi(row[2])));

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << index++ << ". " << row[0] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "   " << row[1] << "/" << row[2] << " - ";
            setColor(BRIGHT_GREEN);
            cout << "RM " << row[3] << "\n\n";
            resetColor();
        }

        mysql_free_result(res);

        int choice;
        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Enter number (0=cancel): ";
        resetColor();
        cin >> choice;
        cin.ignore(10000, '\n');

        if (choice > 0 && choice <= budgetList.size()) {
            auto budget = budgetList[choice - 1];

            stringstream delete_ss;
            delete_ss << "DELETE FROM Budget WHERE userID = " << CURRENT_USER_ID
                << " AND category = '" << std::get<0>(budget) << "' AND month = " 
                << std::get<1>(budget) << " AND year = " << std::get<2>(budget) << ";";

            qstate = mysql_query(conn, delete_ss.str().c_str());

            if (!qstate) {
                displaySuccess("Budget deleted!");
            }
            else {
                displayError("Failed to delete!");
            }
        }
    }

    pressAnyKey();
}