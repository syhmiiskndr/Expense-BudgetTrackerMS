#include "globals.h"

void displayWelcomeBanner() {
    clearScreen();

    cout << "\n\n";

    // Top status bar
    for (int i = 0; i < 20; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 78; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 20; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << getCurrentTime() << "           ";
    setColor(BRIGHT_CYAN);
    cout << "\t\tWELCOME";
    setColor(BRIGHT_WHITE);
    cout << "         \t\t" << getCurrentDate(); // add \t
    //for (int i = 0; i < 5; i++) cout << " "; // i < 25
    setColor(BRIGHT_CYAN);
    cout << " |\n";

    for (int i = 0; i < 20; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 78; i++) cout << "=";
    cout << "+\n\n\n";
    resetColor();

    // ASCII Art Title
    for (int i = 0; i < 12; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "  _____ __  __ ___  _____ _   _ ____  _____   _____ ____      _    ____ _  _______ ____  \n";
    for (int i = 0; i < 12; i++) cout << " ";
    cout << " | ____\\ \\/ /| _ \\| ____| \\ | / ___|| ____| |_   _|  _ \\    / \\  / ___| |/ / ____|  _ \\ \n";
    for (int i = 0; i < 12; i++) cout << " ";
    cout << " |  _|  \\  / |  _/|  _| |  \\| \\___ \\|  _|     | | | |_) |  / _ \\| |   | ' /|  _| | |_) |\n";
    for (int i = 0; i < 12; i++) cout << " ";
    cout << " | |___ /  \\ | |  | |___| |\\  |___) | |___    | | |  _ <  / ___ \\ |___| . \\| |___|  _ < \n";
    for (int i = 0; i < 12; i++) cout << " ";
    cout << " |_____/_/\\_\\|_|  |_____|_| \\_|____/|_____|   |_| |_| \\_\\/_/   \\_\\____|_|\\_\\_____|_| \\_\\\n\n";
    resetColor();

    // Subtitle box
    for (int i = 0; i < 20; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "+";
    for (int i = 0; i < 78; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 20; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 78; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 20; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_GREEN);
    string subtitle = "BUDGET MANAGEMENT SYSTEM";
    int padding = (76 - subtitle.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << subtitle;
    for (int i = 0; i < 76 - padding - subtitle.length(); i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << " |\n";

    for (int i = 0; i < 20; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 78; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 20; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 78; i++) cout << "-";
    cout << "+\n\n";
    resetColor();

    for (int i = 0; i < 20; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    string tagline = ">> Your Personal Finance Assistant <<";
    padding = (80 - tagline.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << tagline << "\n";

    for (int i = 0; i < 20; i++) cout << " ";
    string motto = "Track . Budget . Grow";
    padding = (80 - motto.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << motto << "\n\n";
    resetColor();
}

void showDashboard() {
    clearScreen();

    displayHeader("FINANCIAL DASHBOARD", BRIGHT_CYAN);

    if (CURRENT_USER_ID <= 0) {
        displayWarning("Please login to view dashboard");
        pressAnyKey();
        return;
    }

    time_t t = time(0);
    struct tm now;
#ifdef _WIN32
    localtime_s(&now, &t);
#else
    localtime_r(&t, &now);
#endif

    int month = now.tm_mon + 1;
    int year = now.tm_year + 1900;

    string months[] = { "", "January", "February", "March", "April", "May", 
        "June","July", "August", "September", "October", "November", "December" };

    stringstream query_ss;
    query_ss << "SELECT "
        << "(SELECT IFNULL(SUM(amount), 0) FROM Income WHERE userID = '" << CURRENT_USER_ID
        << "' AND MONTH(date) = '" << month << "' AND YEAR(date) = '" << year << "') as income, "
        << "(SELECT IFNULL(SUM(amount), 0) FROM Expenses WHERE userID = '" << CURRENT_USER_ID
        << "' AND MONTH(date) = '" << month << "' AND YEAR(date) = '" << year << "') as expenses, "
        << "(SELECT IFNULL(SUM(amount), 0) FROM Commitment WHERE userID = '" << CURRENT_USER_ID
        << "' AND dueMonth = '" << month << "' AND dueYear = '" << year << "') as commitments;";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);
        if ((row = mysql_fetch_row(res))) {
            double income = stod(row[0]);
            double expenses = stod(row[1]);
            double commitments = stod(row[2]);
            double total_spending = expenses + commitments;
            double balance = income - total_spending;

            // User info banner
            displayStatusBar("User: " + CURRENT_USERNAME, "Period: " + months[month] + " " + to_string(year));

            cout << "\n";

            // Income Card
            drawStatCard("TOTAL INCOME", "RM", income, BRIGHT_GREEN);
            cout << "\n";

            // Expenses Card
            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_RED);
            cout << "+";
            for (int i = 0; i < 48; i++) cout << "=";
            cout << "+\n";

            for (int i = 0; i < 25; i++) cout << " ";
            cout << "| ";
            setColor(BRIGHT_WHITE);
            string expTitle = "TOTAL EXPENSES";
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
            cout << "Variable:  RM " << fixed << setprecision(2) << expenses;
            int spaces = 51 - 14 - to_string(expenses).length();
            for (int i = 0; i < spaces; i++) cout << " ";
            setColor(BRIGHT_RED);
            cout << "|\n";

            for (int i = 0; i < 25; i++) cout << " ";
            cout << "| ";
            setColor(BRIGHT_WHITE);
            cout << "Fixed:     RM " << commitments;
            spaces = 51 - 14 - to_string(commitments).length();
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
            cout << "Total:     RM " << total_spending;
            spaces = 51 - 14 - to_string(total_spending).length();
            for (int i = 0; i < spaces; i++) cout << " ";
            cout << "|\n";

            for (int i = 0; i < 25; i++) cout << " ";
            cout << "+";
            for (int i = 0; i < 48; i++) cout << "=";
            cout << "+\n";
            resetColor();

            cout << "\n";

            // Balance Card
            if (balance >= 0) {
                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_GREEN);
                cout << "+";
                for (int i = 0; i < 48; i++) cout << "=";
                cout << "+\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "| ";
                setColor(BRIGHT_WHITE);
                string balTitle = "NET BALANCE";
                padding = (46 - balTitle.length()) / 2;
                for (int i = 0; i < padding; i++) cout << " ";
                cout << balTitle;
                for (int i = 0; i < 46 - padding - balTitle.length(); i++) cout << " ";
                setColor(BRIGHT_GREEN);
                cout << " |\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "| ";
                string balStr = "RM " + to_string(balance).substr(0, to_string(balance).find('.') + 3);
                padding = (46 - balStr.length()) / 2;
                for (int i = 0; i < padding; i++) cout << " ";
                cout << balStr;
                for (int i = 0; i < 46 - padding - balStr.length(); i++) cout << " ";
                cout << " |\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "|";
                for (int i = 0; i < 48; i++) cout << "-";
                cout << "|\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "| ";
                setColor(BRIGHT_WHITE);
                string status = "[POSITIVE]";
                padding = (46 - status.length()) / 2;
                for (int i = 0; i < padding; i++) cout << " ";
                cout << status;
                for (int i = 0; i < 46 - padding - status.length(); i++) cout << " ";
                setColor(BRIGHT_GREEN);
                cout << " |\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "+";
                for (int i = 0; i < 48; i++) cout << "=";
                cout << "+\n";
                resetColor();
            }
            else {
                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_RED);
                cout << "+";
                for (int i = 0; i < 48; i++) cout << "=";
                cout << "+\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "| ";
                setColor(BRIGHT_WHITE);
                string defTitle = "BUDGET DEFICIT";
                padding = (46 - defTitle.length()) / 2;
                for (int i = 0; i < padding; i++) cout << " ";
                cout << defTitle;
                for (int i = 0; i < 46 - padding - defTitle.length(); i++) cout << " ";
                setColor(BRIGHT_RED);
                cout << " |\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "| ";
                string defStr = "RM " + to_string(abs(balance)).substr(0, to_string(abs(balance)).find('.') + 3);
                padding = (46 - defStr.length()) / 2;
                for (int i = 0; i < padding; i++) cout << " ";
                cout << defStr;
                for (int i = 0; i < 46 - padding - defStr.length(); i++) cout << " ";
                cout << " |\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "|";
                for (int i = 0; i < 48; i++) cout << "-";
                cout << "|\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "| ";
                setColor(BRIGHT_WHITE);
                string status = "[OVER BUDGET]";
                padding = (46 - status.length()) / 2;
                for (int i = 0; i < padding; i++) cout << " ";
                cout << status;
                for (int i = 0; i < 46 - padding - status.length(); i++) cout << " ";
                setColor(BRIGHT_RED);
                cout << " |\n";

                for (int i = 0; i < 25; i++) cout << " ";
                cout << "+";
                for (int i = 0; i < 48; i++) cout << "=";
                cout << "+\n";
                resetColor();
            }

            cout << "\n";

            // Financial Health
            if (income > 0) {
                double savingsRate = (balance / income) * 100;

                displaySectionTitle("FINANCIAL HEALTH");

                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_WHITE);
                cout << "Savings Rate: ";
                setColor(BRIGHT_YELLOW);
                cout << fixed << setprecision(1) << savingsRate << "%\n";

                for (int i = 0; i < 25; i++) cout << " ";
                setColor(BRIGHT_WHITE);
                cout << "Status:       ";

                if (savingsRate >= 20) {
                    setColor(BRIGHT_GREEN);
                    cout << "EXCELLENT\n";
                }
                else if (savingsRate >= 10) {
                    setColor(BRIGHT_YELLOW);
                    cout << "GOOD\n";
                }
                else if (savingsRate > 0) {
                    setColor(YELLOW);
                    cout << "FAIR\n";
                }
                else {
                    setColor(BRIGHT_RED);
                    cout << "CRITICAL\n";
                }
                resetColor();

                cout << "\n";
                displaySubHeader("VISUAL BREAKDOWN");

                drawCleanBar("Income", income, income > 0 ? income : 1, BRIGHT_GREEN);
                drawCleanBar("Spending", total_spending, income > 0 ? income : 1, BRIGHT_RED);
                if (balance > 0) {
                    drawCleanBar("Savings", balance, income > 0 ? income : 1, BRIGHT_YELLOW);
                }
            }
        }
        mysql_free_result(res);
    }

    cout << "\n";
    pressAnyKey();
}

void mainMenu() {
    int choice;

    do {
        if (CURRENT_USER_ID == -2) {
            displayError("Database connection failed");
            choice = 6;
            continue;
        }

        displayWelcomeBanner();

        // Status indicator
        for (int i = 0; i < 20; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "+";
        for (int i = 0; i < 78; i++) cout << "-";
        cout << "+\n";

        for (int i = 0; i < 20; i++) cout << " ";
        cout << "| ";

        if (CURRENT_USER_ID > 0) {
            setColor(BRIGHT_GREEN);
            cout << "Status: Logged In | User: " << CURRENT_USERNAME;
            int spaces = 75 - 24 - CURRENT_USERNAME.length();
            for (int i = 0; i < spaces; i++) cout << " ";
        }
        else {
            setColor(BRIGHT_YELLOW);
            cout << "Status: Guest Mode | Please Login";
            for (int i = 0; i < 44; i++) cout << " ";
        }

        setColor(BRIGHT_CYAN);
        cout << "|\n";

        for (int i = 0; i < 20; i++) cout << " ";
        cout << "+";
        for (int i = 0; i < 78; i++) cout << "-";
        cout << "+\n\n\n";
        resetColor();

        // Main menu box
        displaySectionTitle("MAIN MENU");

        displayMenuOption(1, "User Management", true);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "|";
        for (int i = 0; i < 68; i++) cout << " ";
        cout << "|\n";

        displayMenuOption(2, "Financial Management", CURRENT_USER_ID > 0);
        displayMenuOption(3, "Budget Control", CURRENT_USER_ID > 0);
        displayMenuOption(4, "Reports & Analytics", CURRENT_USER_ID > 0);
        displayMenuOption(5, "Dashboard", CURRENT_USER_ID > 0);

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "|";
        for (int i = 0; i < 68; i++) cout << " ";
        cout << "|\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_RED);
        cout << "| [6]  Exit System";
        for (int i = 0; i < 50; i++) cout << " ";
        cout << " |\n";

        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "+";
        for (int i = 0; i < 68; i++) cout << "-";
        cout << "+\n";
        resetColor();

        cout << "\n";
        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_YELLOW);
        cout << "Enter your choice (1-6): ";
        resetColor();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }
        cin.ignore(10000, '\n');

        if (choice > 1 && choice < 6 && CURRENT_USER_ID <= 0) {
            displayError("Please login first!");
            pressAnyKey();
            continue;
        }

        switch (choice) {
        case 1: userManagementMenu(); break;
        case 2: financialManagementMenu(); break;
        case 3: budgetManagementMenu(); break;
        case 4: reportingModule(); break;
        case 5: showDashboard(); break;
        case 6: exitSystem(); break;
        default:
            displayError("Invalid choice! Select 1-6");
            pressAnyKey();
        }

    } while (choice != 6);
}

void exitSystem() {
    clearScreen();
    cout << "\n\n\n\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 68; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    string thanks = "THANK YOU!";
    int padding = (66 - thanks.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << thanks;
    for (int i = 0; i < 66 - padding - thanks.length(); i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 68; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_GREEN);
    string motto = "Save Smart, Live Better";
    padding = (66 - motto.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << motto;
    for (int i = 0; i < 66 - padding - motto.length(); i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 68; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n\n";
    resetColor();

    loadingAnimation("                         Closing connection");
    disconnectFunction();

    cout << "\n\n";
}

int main() {
    connectionFunction();

    if (CURRENT_USER_ID != -2) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    mainMenu();
    return 0;
}