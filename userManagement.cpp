#include "globals.h"

void userManagementMenu() {
    clearScreen();
    displayHeader("USER MANAGEMENT", BRIGHT_CYAN);

    int choice;

    displayMenuOption(1, "Login to Account", true);
    displayMenuOption(2, "Register New Account", true);

    if (CURRENT_USER_ID > 0) {
        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "|";
        for (int i = 0; i < 68; i++) cout << " ";
        cout << "|\n";

        displayMenuOption(3, "View Profile", true);
        displayMenuOption(4, "Change Password", true);
        displayMenuOption(5, "Logout", true);
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "|";
    for (int i = 0; i < 68; i++) cout << " ";
    cout << "|\n";

    displayMenuOption(0, "Back to Main Menu", true);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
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
        return;
    }
    cin.ignore(10000, '\n');

    switch (choice) {
    case 1: loginUser(); break;
    case 2: registerUser(); break;
    case 3: if (CURRENT_USER_ID > 0) viewProfile(); break;
    case 4: if (CURRENT_USER_ID > 0) changePassword(); break;
    case 5:
        if (CURRENT_USER_ID > 0) {
            CURRENT_USER_ID = -1;
            CURRENT_USERNAME = "";
            displaySuccess("Logged out successfully!");
            pressAnyKey();
        }
        break;
    case 0: return;
    default:
        displayError("Invalid choice!");
        pressAnyKey();
    }
}

void loginUser() {
    clearScreen();
    displayHeader("LOGIN", BRIGHT_GREEN);

    string username, password;

    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Username : ";
    resetColor();
    getline(cin, username);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Password : ";
    resetColor();
    getline(cin, password);

    if (username.empty() || password.empty()) {
        displayError("Fields cannot be empty!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Authenticating");

    stringstream query_ss;
    query_ss << "SELECT userId, username FROM User WHERE username = '"
        << username << "' AND password = '" << password << "';";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);
        if (mysql_num_rows(res) > 0) {
            row = mysql_fetch_row(res);
            CURRENT_USER_ID = stoi(row[0]);
            CURRENT_USERNAME = row[1];

            displaySuccess("Welcome back, " + CURRENT_USERNAME + "!");
        }
        else {
            displayError("Invalid credentials!");
        }
        mysql_free_result(res);
    }
    else {
        displayError("Login failed!");
    }

    pressAnyKey();
}

void registerUser() {
    clearScreen();
    displayHeader("REGISTER", BRIGHT_GREEN);

    string username, password, confirmPassword, email;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Username (min 3 chars): ";
    resetColor();
    getline(cin, username);

    if (username.length() < 3) {
        displayError("Username too short!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Email: ";
    resetColor();
    getline(cin, email);

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Password (min 4 chars): ";
    resetColor();
    getline(cin, password);

    if (password.length() < 4) {
        displayError("Password too short!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Confirm Password: ";
    resetColor();
    getline(cin, confirmPassword);

    if (password != confirmPassword) {
        displayError("Passwords don't match!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Creating account");

    stringstream query_ss;
    query_ss << "INSERT INTO User(username, password, email) VALUES('"
        << username << "', '" << password << "', '" << email << "');";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        displaySuccess("Account created! You can now login");
    }
    else {
        displayError("Registration failed! Username may exist");
    }

    pressAnyKey();
}

void viewProfile() {
    clearScreen();
    displayHeader("PROFILE", BRIGHT_CYAN);

    stringstream query_ss;
    query_ss << "SELECT username, email, "
        << "(SELECT COUNT(*) FROM Income WHERE userID = " << CURRENT_USER_ID << ") as income_count, "
        << "(SELECT COUNT(*) FROM Expenses WHERE userID = " << CURRENT_USER_ID << ") as expense_count, "
        << "(SELECT COUNT(*) FROM Commitment WHERE userID = " << CURRENT_USER_ID << ") as commitment_count, "
        << "(SELECT COUNT(*) FROM Budget WHERE userID = " << CURRENT_USER_ID << ") as budget_count "
        << "FROM User WHERE userId = " << CURRENT_USER_ID << ";";

    qstate = mysql_query(conn, query_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);
        if ((row = mysql_fetch_row(res))) {
            displaySectionTitle("ACCOUNT DETAILS");

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "User ID:    ";
            setColor(BRIGHT_WHITE);
            cout << CURRENT_USER_ID << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "Username:   ";
            setColor(BRIGHT_WHITE);
            cout << row[0] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "Email:      ";
            setColor(BRIGHT_WHITE);
            cout << row[1] << "\n";

            resetColor();

            cout << "\n";
            displaySectionTitle("ACTIVITY STATS");

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_GREEN);
            cout << "Income Records:     ";
            setColor(BRIGHT_WHITE);
            cout << row[2] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_RED);
            cout << "Expense Records:    ";
            setColor(BRIGHT_WHITE);
            cout << row[3] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_MAGENTA);
            cout << "Commitments:        ";
            setColor(BRIGHT_WHITE);
            cout << row[4] << "\n";

            for (int i = 0; i < 25; i++) cout << " ";
            setColor(BRIGHT_CYAN);
            cout << "Active Budgets:     ";
            setColor(BRIGHT_WHITE);
            cout << row[5] << "\n";

            resetColor();
        }
        mysql_free_result(res);
    }

    pressAnyKey();
}

void changePassword() {
    clearScreen();
    displayHeader("CHANGE PASSWORD", BRIGHT_YELLOW);

    string currentPassword, newPassword, confirmPassword;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Current Password: ";
    resetColor();
    getline(cin, currentPassword);

    // Verify current password
    stringstream verify_ss;
    verify_ss << "SELECT userId FROM User WHERE userId = " << CURRENT_USER_ID
        << " AND password = '" << currentPassword << "';";

    qstate = mysql_query(conn, verify_ss.str().c_str());

    if (!qstate) {
        res = mysql_store_result(conn);
        if (mysql_num_rows(res) == 0) {
            displayError("Current password incorrect!");
            mysql_free_result(res);
            pressAnyKey();
            return;
        }
        mysql_free_result(res);
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "New Password: ";
    resetColor();
    getline(cin, newPassword);

    if (newPassword.length() < 4) {
        displayError("Password too short!");
        pressAnyKey();
        return;
    }

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "Confirm New Password: ";
    resetColor();
    getline(cin, confirmPassword);

    if (newPassword != confirmPassword) {
        displayError("Passwords don't match!");
        pressAnyKey();
        return;
    }

    loadingAnimation("                         Updating password");

    stringstream update_ss;
    update_ss << "UPDATE User SET password = '" << newPassword
        << "' WHERE userId = " << CURRENT_USER_ID << ";";

    qstate = mysql_query(conn, update_ss.str().c_str());

    if (!qstate) {
        displaySuccess("Password updated successfully!");
    }
    else {
        displayError("Failed to update password!");
    }

    pressAnyKey();
}