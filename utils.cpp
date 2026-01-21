#include "globals.h"

int qstate = 0;
MYSQL* conn = NULL;
MYSQL_ROW row;
MYSQL_RES* res;
int CURRENT_USER_ID = -1;
string CURRENT_USERNAME = "";

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void setColor(int color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
#else
    const char* colors[] = {
        "\033[0;30m", "\033[0;34m", "\033[0;32m", "\033[0;36m",
        "\033[0;31m", "\033[0;35m", "\033[0;33m", "\033[0;37m",
        "\033[1;30m", "\033[1;34m", "\033[1;32m", "\033[1;36m",
        "\033[1;31m", "\033[1;35m", "\033[1;33m", "\033[1;37m"
    };
    cout << colors[color];
#endif
}

void resetColor() {
#ifdef _WIN32
    setColor(WHITE);
#else
    cout << "\033[0m";
#endif
}

void drawSeparator(int style) {
    setColor(BRIGHT_CYAN);
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";

    if (style == 1) {
        for (int i = 0; i < 70; i++) cout << "-";
    }
    else if (style == 2) {
        for (int i = 0; i < 70; i++) cout << "=";
    }
    else if (style == 3) {
        for (int i = 0; i < 70; i++) cout << ".";
    }
    cout << "\n";
    resetColor();
}

void drawBorder(int style) {
    setColor(BRIGHT_CYAN);
    for (int i = 0; i < 25; i++) cout << " ";

    if (style == 1) {
        cout << "+";
        for (int i = 0; i < 68; i++) cout << "-";
        cout << "+\n";
    }
    else if (style == 2) {
        for (int i = 0; i < 70; i++) cout << "=";
        cout << "\n";
    }
    resetColor();
}

void displayMenuOption(int number, const string& text, bool enabled) {
    for (int i = 0; i < 25; i++) cout << " ";

    if (enabled) {
        setColor(BRIGHT_CYAN);
        cout << "| ";
        setColor(BRIGHT_YELLOW);
        cout << "[" << number << "]";
        setColor(BRIGHT_WHITE);
        cout << "  " << text;

        if (number < 10) {
            int spaces = 59 - text.length();
            for (int i = 0; i < spaces; i++) cout << " ";
        }
        else {
            int spaces = 58 - text.length();
            for (int i = 0; i < spaces; i++) cout << " ";
        }
        setColor(BRIGHT_CYAN);
        cout << "   |\n";
    }
    else {
        setColor(BRIGHT_BLACK);
        cout << "| ";
        cout << "[" << number << "]";
        cout << "  " << text;

        int spaces = 62 - text.length();
        for (int i = 0; i < spaces; i++) cout << " ";

        cout << "|\n";
    }
    resetColor();
}

void displaySectionTitle(const string& title) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";

    setColor(BRIGHT_WHITE);
    int padding = (66 - title.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << title;
    for (int i = 0; i < 66 - padding - title.length(); i++) cout << " ";

    setColor(BRIGHT_CYAN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void drawCard(const string& title, const string& content, int color) {
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(color);
    cout << "+";
    for (int i = 0; i < 48; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << title;
    int spaces = 46 - title.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(color);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 48; i++) cout << "-";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << content;
    spaces = 46 - content.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(color);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 48; i++) cout << "-";
    cout << "+\n";
    resetColor();
}

void drawStatCard(const string& label, const string& unit, double value, int color) {
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(color);
    cout << "+";
    for (int i = 0; i < 48; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);

    int padding = (46 - label.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << label;
    for (int i = 0; i < 46 - padding - label.length(); i++) cout << " ";

    setColor(color);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";

    setColor(color);
    stringstream ss;
    ss << unit << " " << fixed << setprecision(2) << value;
    string valueStr = ss.str();

    padding = (46 - valueStr.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << valueStr;
    for (int i = 0; i < 46 - padding - valueStr.length(); i++) cout << " ";

    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 48; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void displayMetricBox(const string& label, const string& value, int color) {
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(color);
    cout << "[ ";
    setColor(BRIGHT_WHITE);
    cout << label << ": ";
    setColor(color);
    cout << value;
    cout << " ]";
    resetColor();
    cout << "\n";
}

void drawProgressBar(double current, double max, int width) {
    for (int i = 0; i < 25; i++) cout << " ";

    double percentage = (max > 0) ? (current / max) : 0;
    int filled = (int)(percentage * width);

    setColor(BRIGHT_CYAN);
    cout << "[";

    setColor(BRIGHT_GREEN);
    for (int i = 0; i < filled; i++) cout << "=";

    if (filled < width) {
        setColor(BRIGHT_GREEN);
        cout << ">";
        filled++;
    }

    setColor(BRIGHT_BLACK);
    for (int i = filled; i < width; i++) cout << "-";

    setColor(BRIGHT_CYAN);
    cout << "] ";

    setColor(BRIGHT_YELLOW);
    cout << fixed << setprecision(1) << (percentage * 100) << "%";

    resetColor();
    cout << "\n";
}

void displayStatusBar(const string& leftText, const string& rightText) {
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << leftText;

    int spaces = 66 - leftText.length() - rightText.length();
    for (int i = 0; i < spaces; i++) cout << " ";

    setColor(BRIGHT_YELLOW);
    cout << rightText;

    setColor(BRIGHT_CYAN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";
    resetColor();
}

void displayHeader(const string& title, int color) {
    cout << "\n\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(color);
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
    int padding = (66 - title.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << title;
    for (int i = 0; i < 66 - padding - title.length(); i++) cout << " ";

    setColor(color);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 68; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void displaySubHeader(const string& title) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    for (int i = 0; i < 70; i++) cout << "-";
    cout << "\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << "  " << title << "\n";

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    for (int i = 0; i < 70; i++) cout << "-";
    cout << "\n\n";
    resetColor();
}

void displaySuccess(const string& message) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_GREEN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << "SUCCESS";
    for (int i = 0; i < 59; i++) cout << " ";
    setColor(BRIGHT_GREEN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << message;
    int spaces = 66 - message.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(BRIGHT_GREEN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void displayError(const string& message) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << "ERROR!!";
    for (int i = 0; i < 60; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << message;
    int spaces = 66 - message.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(BRIGHT_RED);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void displayWarning(const string& message) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << "WARNING";
    for (int i = 0; i < 59; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << message;
    int spaces = 66 - message.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void displayInfo(const string& message) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << "INFO";
    for (int i = 0; i < 62; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << message;
    int spaces = 66 - message.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();
}

void drawLine(char ch, int length) {
    for (int i = 0; i < length; i++) {
        cout << ch;
    }
}

void drawDoubleLine(int length) {
    for (int i = 0; i < 25; i++) cout << " ";
    drawLine('=', length);
    cout << "\n";
}

void pressAnyKey() {
    cout << "\n\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_YELLOW);
    cout << "Press Enter to continue...";
    resetColor();
    cin.get();
}

string getCurrentDate() {
    time_t t = time(0);
    struct tm now;

#ifdef _WIN32
    localtime_s(&now, &t);
#else
    localtime_r(&t, &now);
#endif

    stringstream ss;
    ss << (now.tm_year + 1900) << "-"
        << setw(2) << setfill('0') << (now.tm_mon + 1) << "-"
        << setw(2) << setfill('0') << now.tm_mday;

    return ss.str();
}

string getCurrentTime() {
    time_t t = time(0);
    struct tm now;

#ifdef _WIN32
    localtime_s(&now, &t);
#else
    localtime_r(&t, &now);
#endif

    stringstream ss;
    ss << setw(2) << setfill('0') << now.tm_hour << ":"
        << setw(2) << setfill('0') << now.tm_min << ":"
        << setw(2) << setfill('0') << now.tm_sec;

    return ss.str();
}

void loadingAnimation(const string& message) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << message;
    for (int i = 0; i < 3; i++) {
        cout << ".";
        cout.flush();
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }
    setColor(BRIGHT_GREEN);
    cout << " Done!";
    resetColor();
    cout << "\n";
}

void showProgress(int current, int total) {
    int barWidth = 40;
    float progress = (float)current / total;
    int pos = barWidth * progress;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_GREEN);
    cout << "[";
    for (int i = 0; i < barWidth; i++) {
        if (i < pos) cout << "=";
        else if (i == pos) cout << ">";
        else cout << " ";
    }
    cout << "] " << int(progress * 100.0) << "%\r";
    cout.flush();
    resetColor();
}

void displayBoxedText(const string& text, int color) {
    cout << "\n";
    for (int i = 0; i < 25; i++) cout << " ";
    setColor(color);
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "| ";
    setColor(BRIGHT_WHITE);
    cout << text;
    int spaces = 66 - text.length();
    for (int i = 0; i < spaces; i++) cout << " ";
    setColor(color);
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "-";
    cout << "+\n";
    resetColor();
}

void drawCleanBar(const string& label, double value, double maxValue, int color) {
    int barWidth = 30;
    int filledLength = (maxValue > 0) ? (int)((value / maxValue) * barWidth) : 0;

    for (int i = 0; i < 25; i++) cout << " ";
    setColor(BRIGHT_WHITE);
    cout << setw(15) << left << label << " [";

    setColor(color);
    for (int i = 0; i < filledLength; i++) cout << "=";
    setColor(BRIGHT_BLACK);
    for (int i = filledLength; i < barWidth; i++) cout << "-";

    resetColor();
    setColor(BRIGHT_WHITE);
    cout << "] RM " << fixed << setprecision(2) << value << "\n";
    resetColor();
}

void drawEnhancedBar(const string& label, double value, double maxValue, int color) {
    drawCleanBar(label, value, maxValue, color);
}

void drawBarChart(vector<string> labels, vector<double> values, const string& title) {
    displaySubHeader(title);

    if (labels.empty() || values.empty()) {
        displayWarning("No data available");
        return;
    }

    double maxValue = *max_element(values.begin(), values.end());
    if (maxValue == 0) maxValue = 1;

    for (size_t i = 0; i < labels.size() && i < values.size(); i++) {
        drawCleanBar(labels[i], values[i], maxValue, BRIGHT_GREEN);
    }

    cout << "\n";
}

void connectionFunction() {
    clearScreen();
    cout << "\n\n\n";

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
    string title = "EXPENSE TRACKER SYSTEM v3.0";
    int padding = (66 - title.length()) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << title;
    for (int i = 0; i < 66 - padding - title.length(); i++) cout << " ";
    setColor(BRIGHT_CYAN);
    cout << " |\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "|";
    for (int i = 0; i < 68; i++) cout << " ";
    cout << "|\n";

    for (int i = 0; i < 25; i++) cout << " ";
    cout << "+";
    for (int i = 0; i < 68; i++) cout << "=";
    cout << "+\n";
    resetColor();

    loadingAnimation("                         Initializing system");
    loadingAnimation("                         Connecting to database");

    conn = mysql_init(0);
    if (!conn) {
        displayError("Failed to initialize database");
        CURRENT_USER_ID = -2;
        pressAnyKey();
        return;
    }

    conn = mysql_real_connect(conn, "localhost", "root", "", "expensesbudgettrackerdb", 3306, NULL, 0);

    if (conn) {
        displaySuccess("Connected successfully!");
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
    }
    else {
        displayError(string("Connection failed: ") + mysql_error(conn));
        CURRENT_USER_ID = -2;
        pressAnyKey();
    }
}

void disconnectFunction() {
    if (conn) {
        mysql_close(conn);
        cout << "\n";
        for (int i = 0; i < 25; i++) cout << " ";
        setColor(BRIGHT_CYAN);
        cout << "Connection closed safely\n";
        resetColor();
    }
}