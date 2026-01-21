#ifndef GLOBALS_H
#define GLOBALS_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <tuple>
#include <thread>
#include <chrono>
#include <fstream>
#include <mysql.h>
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#endif

using namespace std;

// Database globals
extern int qstate;
extern MYSQL* conn;
extern MYSQL_ROW row;
extern MYSQL_RES* res;
extern int CURRENT_USER_ID;
extern string CURRENT_USERNAME;

// Color codes for enhanced UI
enum Color {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3,
    RED = 4, MAGENTA = 5, YELLOW = 6, WHITE = 7,
    BRIGHT_BLACK = 8, BRIGHT_BLUE = 9, BRIGHT_GREEN = 10,
    BRIGHT_CYAN = 11, BRIGHT_RED = 12, BRIGHT_MAGENTA = 13,
    BRIGHT_YELLOW = 14, BRIGHT_WHITE = 15
};

// Utility functions
void clearScreen();
void setColor(int color);
void resetColor();
void displayHeader(const string& title, int color = BRIGHT_CYAN);
void displaySubHeader(const string& title);
void displaySuccess(const string& message);
void displayError(const string& message);
void displayWarning(const string& message);
void displayInfo(const string& message);
void drawLine(char ch = '=', int length = 80);
void drawDoubleLine(int length = 80);
void pressAnyKey();
string getCurrentDate();
string getCurrentTime();
void loadingAnimation(const string& message = "Processing");
void showProgress(int current, int total);
void connectionFunction();
void disconnectFunction();

// Enhanced UI Components
void drawCard(const string& title, const string& content, int color);
void drawStatCard(const string& label, const string& unit, double value, int color);
void drawSeparator(int style = 1);
void drawBorder(int style = 1);
void displayMenuOption(int number, const string& text, bool enabled = true);
void displaySectionTitle(const string& title);
void drawProgressBar(double current, double max, int width = 40);
void displayMetricBox(const string& label, const string& value, int color);
void drawGradientBox(const string& content, int startColor, int endColor);
void displayStatusBar(const string& leftText, const string& rightText);

// Chart and visualization
void drawBarChart(vector<string> labels, vector<double> values, const string& title);
void drawCleanBar(const string& label, double value, double maxValue, int color);
void drawEnhancedBar(const string& label, double value, double maxValue, int color);
void displayBoxedText(const string& text, int color = BRIGHT_WHITE);

// Main menu
void mainMenu();
void exitSystem();
void displayWelcomeBanner();

// User management module
void userManagementMenu();
void loginUser();
void registerUser();
void viewProfile();
void changePassword();

// Financial management module
void financialManagementMenu();
void addIncomeEntry();
void addVariableExpense();
void addFixedCommitment();
void viewEditDeleteEntry();
void viewAllTransactions();
void viewIncomeHistory();
void viewExpenseHistory();
void viewCommitmentHistory();
// Income management
void manageIncomeRecords();
void editDeleteIncomeMenu(string incomeID);
void editIncomeRecord(string incomeID);
void deleteIncomeRecord(string incomeID);

// Expense management
void manageExpenseRecords();
void editDeleteExpenseMenu(string expenseID);
void editExpenseRecord(string expenseID);
void deleteExpenseRecord(string expenseID);

// Commitment management
void manageCommitmentRecords();
void editDeleteCommitmentMenu(string commitmentID);
void editCommitmentRecord(string commitmentID);
void deleteCommitmentRecord(string commitmentID);

// Budget management module
void budgetManagementMenu();
void setBudget();
void generatePerformanceReport();
void viewAllBudgets();
void deleteBudget();

// Reporting module
void reportingModule();
void generateMonthlySummary();
void generateYearlySummary();
void generateCategoryAnalysis();
void generateTrendAnalysis();
void generateSavingsReport();
void generateComparisonReport();
void exportReportToFile();
double executeSumQuery(const string& table, const string& dateFilter);

// Dashboard
void showDashboard();
void showQuickStats();

#endif