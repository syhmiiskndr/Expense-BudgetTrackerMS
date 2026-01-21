#include "globals.h"

void financialManagementMenu() {
    int choice;
    do {
        clearScreen();
        displayHeader("FINANCIAL MANAGEMENT", BRIGHT_GREEN);

        displaySectionTitle("RECORD TRANSACTIONS");

        displayMenuOption(1, "Add Income", true);
        displayMenuOption(2, "Add Expense", true);
        displayMenuOption(3, "Add Commitment", true);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "+";
        for (int i = 0; i < 68; i++) cout << "-";
        cout << "+\n";

        displaySectionTitle("VIEW RECORDS");

        displayMenuOption(4, "All Transactions", true);
        displayMenuOption(5, "Income History", true);
        displayMenuOption(6, "Expense History", true);
        displayMenuOption(7, "Commitments", true);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "+";
        for (int i = 0; i < 68; i++) cout << "-";
        cout << "+\n";

        displaySectionTitle("MANAGE RECORDS");

        displayMenuOption(8, "Edit/Delete Income", true);
        displayMenuOption(9, "Edit/Delete Expense", true);
        displayMenuOption(10, "Edit/Delete Commitment", true);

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
        case 1: addIncomeEntry(); break;
        case 2: addVariableExpense(); break;
        case 3: addFixedCommitment(); break;
        case 4: viewAllTransactions(); break;
        case 5: viewIncomeHistory(); break;
        case 6: viewExpenseHistory(); break;
        case 7: viewCommitmentHistory(); break;
        case 8: manageIncomeRecords(); break;
        case 9: manageExpenseRecords(); break;
        case 10: manageCommitmentRecords(); break;
        case 0: return;
        default:
            displayError("Invalid choice!");
            pressAnyKey();
        }
    } while (choice != 0);
}

void addIncomeEntry() {
    clearScreen();
    displayHeader("ADD INCOME", BRIGHT_GREEN);

    string source;
    double amount;
    string date = getCurrentDate();

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "Date : ";
    setColor(BRIGHT_WHITE);
    cout << date << "\n\n";
    resetColor();

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Source : ";
    resetColor();
    getline(cin, source);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Amount (RM) : ";
    resetColor();
    cin >> amount;
    cin.ignore(10000, '\n');

    if (amount <= 0) {
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Recording income");

    stringstream query_ss;
    query_ss << "INSERT INTO Income(userID, amount, source, date) VALUES('"
        << CURRENT_USER_ID << "', '" << fixed << setprecision(2) << amount
        << "', '" << source << "', '" << date << "');";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        displaySuccess("Income RM " + to_string(amount) + " recorded!");
    }
    else {
        displayError("Failed to add income!");
    }

    pressAnyKey();
}

void addVariableExpense() {
    clearScreen();
    displayHeader("ADD EXPENSE", BRIGHT_RED);

    string category, description;
    int categoryChoice;
    double amount;
    string date = getCurrentDate();

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "Date: ";
    setColor(BRIGHT_WHITE);
    cout << date << "\n";
    resetColor();
  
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
    cout << "Amount (RM) : ";
    resetColor();
    cin >> amount;
    cin.ignore(10000, '\n');

    if (amount <= 0) {
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Description : ";
    resetColor();
    getline(cin, description);

    loadingAnimation("                         Recording expense");

    stringstream query_ss;
    query_ss << "INSERT INTO Expenses(userID, amount, category, description, date) VALUES('"
        << CURRENT_USER_ID << "', '" << fixed << setprecision(2) << amount
        << "', '" << category << "', '" << description << "', '" << date << "');";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        displaySuccess("Expense RM " + to_string(amount) + " recorded!");
    }
    else {
        displayError("Failed to add expense!");
        cerr << "\n Error : " << mysql_error(conn) << endl;
    }

    pressAnyKey();
}

void addFixedCommitment() {
    clearScreen();
    displayHeader("ADD COMMITMENT", BRIGHT_MAGENTA);

    string name;
    double amount;
    int month, year;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Commitment Name : ";
    resetColor();
    getline(cin, name);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Amount (RM) : ";
    resetColor();
    cin >> amount;

    if (amount <= 0) {
        cin.ignore(10000, '\n');
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Due Month (1-12) : ";
    resetColor();
    cin >> month;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Due Year : ";
    resetColor();
    cin >> year;
    cin.ignore(10000, '\n');

    if (month < 1 || month > 12) {
        displayError("Invalid month!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Recording commitment");

    stringstream query_ss;
    query_ss << "INSERT INTO Commitment(userID, name, amount, dueMonth, dueYear) VALUES('"
        << CURRENT_USER_ID << "', '" << name << "', '" << fixed << setprecision(2)
        << amount << "', '" << month << "', '" << year << "');";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        displaySuccess("Commitment RM " + to_string(amount) + " added!");
    }
    else {
        displayError("Failed to add commitment!");
    }

    pressAnyKey();
}

void viewAllTransactions() {
    clearScreen();
    displayHeader("ALL TRANSACTIONS", BRIGHT_CYAN);

    // Income Section
    displaySectionTitle("RECENT INCOME");

    stringstream income_query;
    income_query << "SELECT date, source, amount FROM Income WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY date DESC LIMIT 5;";

    qstate = mysql_query(conn, income_query.str().c_str());
    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) > 0) {
            while ((row = mysql_fetch_row(res))) {
                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_WHITE);
                cout << row[0] << " | " << row[1] << "\n";

                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_GREEN);
                cout << "RM " << fixed << setprecision(2) << stod(row[2]) << "\n\n";
                resetColor();
            }
        }
        else {
            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_YELLOW);
            cout << "No income records\n\n";
            resetColor();
        }
        mysql_free_result(res);
    }

    // Expense Section
    displaySectionTitle("RECENT EXPENSES");

    stringstream expense_query;
    expense_query << "SELECT date, category, amount FROM Expenses WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY date DESC LIMIT 5;";

    qstate = mysql_query(conn, expense_query.str().c_str());
    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) > 0) {
            while ((row = mysql_fetch_row(res))) {
                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_WHITE);
                cout << row[0] << " | " << row[1] << "\n";

                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_RED);
                cout << "RM " << fixed << setprecision(2) << stod(row[2]) << "\n\n";
                resetColor();
            }
        }
        else {
            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_YELLOW);
            cout << "No expense records\n\n";
            resetColor();
        }
        mysql_free_result(res);
    }

    pressAnyKey();
}

void viewIncomeHistory() {
    clearScreen();
    displayHeader("INCOME HISTORY", BRIGHT_GREEN);

    stringstream query_ss;
    query_ss << "SELECT date, source, amount FROM Income WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY date DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No income records found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        double total = 0.0;
        int count = 0;

        while ((row = mysql_fetch_row(res))) {
            double amount = stod(row[2]);
            total += amount;
            count++;

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << row[0] << " | " << row[1] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_GREEN);
            cout << "RM " << fixed << setprecision(2) << amount << "\n\n";
            resetColor();
        }

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Records: " << count << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "TOTAL: RM " << fixed << setprecision(2) << total << "\n";

        drawSeparator(2);
        resetColor();

        mysql_free_result(res);
    }

    pressAnyKey();
}

void viewExpenseHistory() {
    clearScreen();
    displayHeader("EXPENSE HISTORY", BRIGHT_RED);

    stringstream query_ss;
    query_ss << "SELECT date, category, amount, description FROM Expenses WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY date DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No expense records found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        double total = 0.0;
        int count = 0;

        while ((row = mysql_fetch_row(res))) {
            double amount = stod(row[2]);
            total += amount;
            count++;

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << row[0] << " | " << row[1] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_RED);
            cout << "RM " << fixed << setprecision(2) << amount << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_BLACK);
            cout << (row[3] ? row[3] : "N/A") << "\n\n";
            resetColor();
        }

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Records: " << count << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "TOTAL: RM " << fixed << setprecision(2) << total << "\n";

        drawSeparator(2);
        resetColor();

        mysql_free_result(res);
    }

    pressAnyKey();
}

void viewCommitmentHistory() {
    clearScreen();
    displayHeader("COMMITMENTS", BRIGHT_MAGENTA);

    stringstream query_ss;
    query_ss << "SELECT name, amount, dueMonth, dueYear FROM Commitment WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY dueYear DESC, dueMonth DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No commitments found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        double total = 0.0;
        int count = 0;

        while ((row = mysql_fetch_row(res))) {
            double amount = stod(row[1]);
            total += amount;
            count++;

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_WHITE);
            cout << row[0] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_MAGENTA);
            cout << "RM " << fixed << setprecision(2) << amount << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "Due: " << row[2] << "/" << row[3] << "\n\n";
            resetColor();
        }

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Records: " << count << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "TOTAL: RM " << fixed << setprecision(2) << total << "\n";

        drawSeparator(2);
        resetColor();

        mysql_free_result(res);
    }

    pressAnyKey();
}

void viewEditDeleteEntry() {
    clearScreen();
    displayHeader("EDIT/DELETE", BRIGHT_YELLOW);
    displayInfo("Feature coming in next update!");
    pressAnyKey();
}

void manageIncomeRecords() {
    clearScreen();
    displayHeader("MANAGE INCOME RECORDS", BRIGHT_GREEN);

    stringstream query_ss;
    query_ss << "SELECT incomeID, date, source, amount FROM Income WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY date DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No income records found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        vector<string> incomeIDs;
        int displayNum = 1;

        while ((row = mysql_fetch_row(res))) {
            incomeIDs.push_back(row[0]);

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_YELLOW);
            cout << "[" << displayNum++ << "] ";
            setColor(BRIGHT_WHITE);
            cout << row[1] << " | " << row[2] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_GREEN);
            cout << "    RM " << fixed << setprecision(2) << stod(row[3]) << "\n\n";
            resetColor();
        }
        mysql_free_result(res);

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Select record number (0 to cancel): ";
        resetColor();

        int selection;
        cin >> selection;
        cin.ignore(10000, '\n');

        if (selection < 1 || selection > incomeIDs.size()) {
            return;
        }

        string selectedID = incomeIDs[selection - 1];
        editDeleteIncomeMenu(selectedID);
    }
}

void editDeleteIncomeMenu(string incomeID) {
    clearScreen();
    displayHeader("MANAGE INCOME", BRIGHT_GREEN);

    stringstream query_ss;
    query_ss << "SELECT date, source, amount FROM Income WHERE incomeID = " << incomeID << ";";

    qstate = mysql_query(conn, query_ss.str().c_str());
    if (!qstate) {
        res = mysql_store_result(conn);
        row = mysql_fetch_row(res);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Date: " << row[0] << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Source: " << row[1] << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_GREEN);
        cout << "Amount: RM " << fixed << setprecision(2) << stod(row[2]) << "\n\n";
        resetColor();

        mysql_free_result(res);
    }

    drawSeparator(2);

    displayMenuOption(1, "Edit Record", true);
    displayMenuOption(2, "Delete Record", true);
    displayMenuOption(0, "Cancel", true);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";
    resetColor();

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Enter choice: ";
    resetColor();

    int choice;
    cin >> choice;
    cin.ignore(10000, '\n');

    switch (choice) {
    case 1:
        editIncomeRecord(incomeID);
        break;
    case 2:
        deleteIncomeRecord(incomeID);
        break;
    default:
        return;
    }
}

void editIncomeRecord(string incomeID) {
    clearScreen();
    displayHeader("EDIT INCOME", BRIGHT_GREEN);

    string newSource;
    double newAmount;
    string newDate;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Date (YYYY-MM-DD, or press Enter for current): ";
    resetColor();
    getline(cin, newDate);
    if (newDate.empty()) {
        newDate = getCurrentDate();
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Source: ";
    resetColor();
    getline(cin, newSource);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Amount (RM): ";
    resetColor();
    cin >> newAmount;
    cin.ignore(10000, '\n');

    if (newAmount <= 0) {
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Updating income");

    stringstream update_query;
    update_query << "UPDATE Income SET date = '" << newDate
        << "', source = '" << newSource
        << "', amount = '" << fixed << setprecision(2) << newAmount
        << "' WHERE incomeID = " << incomeID << ";";

    qstate = mysql_query(conn, update_query.str().c_str());

    if (!qstate) {
        displaySuccess("Income record updated successfully!");
    }
    else {
        displayError("Failed to update income!");
    }

    pressAnyKey();
}

void deleteIncomeRecord(string incomeID) {
    clearScreen();
    displayHeader("DELETE INCOME", BRIGHT_RED);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Are you sure you want to delete this record? (Y/N): ";
    resetColor();

    char confirm;
    cin >> confirm;
    cin.ignore(10000, '\n');

    if (confirm != 'Y' && confirm != 'y') {
        displayWarning("Deletion cancelled");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Deleting income");

    stringstream delete_query;
    delete_query << "DELETE FROM Income WHERE incomeID = " << incomeID << ";";

    qstate = mysql_query(conn, delete_query.str().c_str());

    if (!qstate) {
        displaySuccess("Income record deleted successfully!");
    }
    else {
        displayError("Failed to delete income!");
    }

    pressAnyKey();
}

void manageExpenseRecords() {
    clearScreen();
    displayHeader("MANAGE EXPENSE RECORDS", BRIGHT_RED);

    stringstream query_ss;
    query_ss << "SELECT expenseID, date, category, description, amount FROM Expenses WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY date DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No expense records found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        vector<string> expenseIDs;
        int displayNum = 1;

        while ((row = mysql_fetch_row(res))) {
            expenseIDs.push_back(row[0]);

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_YELLOW);
            cout << "[" << displayNum++ << "] ";
            setColor(BRIGHT_WHITE);
            cout << row[1] << " | " << row[2] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_RED);
            cout << "    RM " << fixed << setprecision(2) << stod(row[4]) << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_BLACK);
            cout << "    " << (row[3] ? row[3] : "N/A") << "\n\n";
            resetColor();
        }
        mysql_free_result(res);

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Select record number (0 to cancel): ";
        resetColor();

        int selection;
        cin >> selection;
        cin.ignore(10000, '\n');

        if (selection < 1 || selection > expenseIDs.size()) {
            return;
        }

        string selectedID = expenseIDs[selection - 1];
        editDeleteExpenseMenu(selectedID);
    }
}

void editDeleteExpenseMenu(string expenseID) {
    clearScreen();
    displayHeader("MANAGE EXPENSE", BRIGHT_RED);

    stringstream query_ss;
    query_ss << "SELECT date, category, description, amount FROM Expenses WHERE expenseID = " << expenseID << ";";

    qstate = mysql_query(conn, query_ss.str().c_str());
    if (!qstate) {
        res = mysql_store_result(conn);
        row = mysql_fetch_row(res);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Date: " << row[0] << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Category: " << row[1] << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        cout << "Description: " << (row[2] ? row[2] : "N/A") << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_RED);
        cout << "Amount: RM " << fixed << setprecision(2) << stod(row[3]) << "\n\n";
        resetColor();

        mysql_free_result(res);
    }

    drawSeparator(2);

    displayMenuOption(1, "Edit Record", true);
    displayMenuOption(2, "Delete Record", true);
    displayMenuOption(0, "Cancel", true);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";
    resetColor();

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Enter choice: ";
    resetColor();

    int choice;
    cin >> choice;
    cin.ignore(10000, '\n');

    switch (choice) {
    case 1:
        editExpenseRecord(expenseID);
        break;
    case 2:
        deleteExpenseRecord(expenseID);
        break;
    default:
        return;
    }
}

void editExpenseRecord(string expenseID) {
    clearScreen();
    displayHeader("EDIT EXPENSE", BRIGHT_RED);

    string newDate, newCategory, newDescription;
    double newAmount;
    int categoryChoice;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Date (YYYY-MM-DD, or press Enter for current): ";
    resetColor();
    getline(cin, newDate);
    if (newDate.empty()) {
        newDate = getCurrentDate();
    }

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
        cout << "Enter new category choice: ";
        resetColor();
        cin >> categoryChoice;

        switch (categoryChoice) {
        case 1: newCategory = "FOOD & BEVERAGE"; break;
        case 2: newCategory = "GROCERIES"; break;
        case 3: newCategory = "SHOPPING"; break;
        case 4: newCategory = "ENTERTAINMENT"; break;
        case 5: newCategory = "BILLS & FEES"; break;
        case 6: newCategory = "TRAVEL"; break;
        case 7: newCategory = "OTHERS"; break;
        default:
            displayError("Invalid choice! Choose (1 - 7)");
        }
    } while (categoryChoice < 1 || categoryChoice > 7);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Amount (RM): ";
    resetColor();
    cin >> newAmount;
    cin.ignore(10000, '\n');

    if (newAmount <= 0) {
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Description: ";
    resetColor();
    getline(cin, newDescription);

    loadingAnimation("                         Updating expense");

    stringstream update_query;
    update_query << "UPDATE Expenses SET date = '" << newDate
        << "', category = '" << newCategory
        << "', description = '" << newDescription
        << "', amount = '" << fixed << setprecision(2) << newAmount
        << "' WHERE expenseID = " << expenseID << ";";

    qstate = mysql_query(conn, update_query.str().c_str());

    if (!qstate) {
        displaySuccess("Expense record updated successfully!");
    }
    else {
        displayError("Failed to update expense!");
    }

    pressAnyKey();
}

void deleteExpenseRecord(string expenseID) {
    clearScreen();
    displayHeader("DELETE EXPENSE", BRIGHT_RED);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Are you sure you want to delete this record? (Y/N): ";
    resetColor();

    char confirm;
    cin >> confirm;
    cin.ignore(10000, '\n');

    if (confirm != 'Y' && confirm != 'y') {
        displayWarning("Deletion cancelled");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Deleting expense");

    stringstream delete_query;
    delete_query << "DELETE FROM Expenses WHERE expenseID = " << expenseID << ";";

    qstate = mysql_query(conn, delete_query.str().c_str());

    if (!qstate) {
        displaySuccess("Expense record deleted successfully!");
    }
    else {
        displayError("Failed to delete expense!");
    }

    pressAnyKey();
}

// ============================================================================
// COMMITMENT MANAGEMENT FUNCTIONS
// ============================================================================

void manageCommitmentRecords() {
    clearScreen();
    displayHeader("MANAGE COMMITMENTS", BRIGHT_MAGENTA);

    stringstream query_ss;
    query_ss << "SELECT commitmentID, name, amount, dueMonth, dueYear FROM Commitment WHERE userID = "
        << CURRENT_USER_ID << " ORDER BY dueYear DESC, dueMonth DESC;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 0) {
            displayWarning("No commitment records found");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }

        vector<string> commitmentIDs;
        int displayNum = 1;

        while ((row = mysql_fetch_row(res))) {
            commitmentIDs.push_back(row[0]);

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_YELLOW);
            cout << "[" << displayNum++ << "] ";
            setColor(BRIGHT_WHITE);
            cout << row[1] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_MAGENTA);
            cout << "    RM " << fixed << setprecision(2) << stod(row[2]) << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "    Due: " << row[3] << "/" << row[4] << "\n\n";
            resetColor();
        }
        mysql_free_result(res);

        drawSeparator(2);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Select record number (0 to cancel): ";
        resetColor();

        int selection;
        cin >> selection;
        cin.ignore(10000, '\n');

        if (selection < 1 || selection > commitmentIDs.size()) {
            return;
        }

        string selectedID = commitmentIDs[selection - 1];
        editDeleteCommitmentMenu(selectedID);
    }
}

void editDeleteCommitmentMenu(string commitmentID) {
    clearScreen();
    displayHeader("MANAGE COMMITMENT", BRIGHT_MAGENTA);

    stringstream query_ss;
    query_ss << "SELECT name, amount, dueMonth, dueYear FROM Commitment WHERE commitmentID = " << commitmentID << ";";

    qstate = mysql_query(conn, query_ss.str().c_str());
    if (!qstate) {
        res = mysql_store_result(conn);
        row = mysql_fetch_row(res);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_WHITE);
        cout << "Name: " << row[0] << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_MAGENTA);
        cout << "Amount: RM " << fixed << setprecision(2) << stod(row[1]) << "\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "Due Date: " << row[2] << "/" << row[3] << "\n\n";
        resetColor();

        mysql_free_result(res);
    }

    drawSeparator(2);

    displayMenuOption(1, "Edit Record", true);
    displayMenuOption(2, "Delete Record", true);
    displayMenuOption(0, "Cancel", true);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";
    resetColor();

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Enter choice: ";
    resetColor();

    int choice;
    cin >> choice;
    cin.ignore(10000, '\n');

    switch (choice) {
    case 1:
        editCommitmentRecord(commitmentID);
        break;
    case 2:
        deleteCommitmentRecord(commitmentID);
        break;
    default:
        return;
    }
}

void editCommitmentRecord(string commitmentID) {
    clearScreen();
    displayHeader("EDIT COMMITMENT", BRIGHT_MAGENTA);

    string newName;
    double newAmount;
    int newMonth, newYear;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Commitment Name: ";
    resetColor();
    getline(cin, newName);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Amount (RM): ";
    resetColor();
    cin >> newAmount;

    if (newAmount <= 0) {
        cin.ignore(10000, '\n');
        displayError("Invalid amount!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Due Month (1-12): ";
    resetColor();
    cin >> newMonth;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Due Year: ";
    resetColor();
    cin >> newYear;
    cin.ignore(10000, '\n');

    if (newMonth < 1 || newMonth > 12) {
        displayError("Invalid month!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Updating commitment");

    stringstream update_query;
    update_query << "UPDATE Commitment SET name = '" << newName
        << "', amount = '" << fixed << setprecision(2) << newAmount
        << "', dueMonth = '" << newMonth
        << "', dueYear = '" << newYear
        << "' WHERE commitmentID = " << commitmentID << ";";

    qstate = mysql_query(conn, update_query.str().c_str());

    if (!qstate) {
        displaySuccess("Commitment record updated successfully!");
    }
    else {
        displayError("Failed to update commitment!");
    }

    pressAnyKey();
}

void deleteCommitmentRecord(string commitmentID) {
    clearScreen();
    displayHeader("DELETE COMMITMENT", BRIGHT_RED);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Are you sure you want to delete this record? (Y/N): ";
    resetColor();

    char confirm;
    cin >> confirm;
    cin.ignore(10000, '\n');

    if (confirm != 'Y' && confirm != 'y') {
        displayWarning("Deletion cancelled");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Deleting commitment");

    stringstream delete_query;
    delete_query << "DELETE FROM Commitment WHERE commitmentID = " << commitmentID << ";";

    qstate = mysql_query(conn, delete_query.str().c_str());

    if (!qstate) {
        displaySuccess("Commitment record deleted successfully!");
    }
    else {
        displayError("Failed to delete commitment!");
    }

    pressAnyKey();
}