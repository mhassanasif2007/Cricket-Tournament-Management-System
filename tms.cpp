#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstring>
using namespace std;

// Function declarations
bool printc(int row);
bool printt(int row);
bool printm(int row);
bool prints(int row);
bool signup();
bool login();
void admin();
void user();

void addTeams(char name[][50], string password[], char captain[][50], int &count);
void retrieveTeams(char name[][50], string password[], char captain[][50], int &count);
string updateTeams(char name[][50], string password[], char captain[][50], int &count);
void deleteTeams(char name[][50], string password[], char captain[][50], int &count);

int listofMatches();
void createMatches();
void viewMatches();
void createTeams();
void viewTeams();
void pointsTable();
void squadEntry();
void viewSquad();

void role();
int adminMenu();
int userMenu();
int menu();

void saveToFile(char name[][50], string password[], char captain[][50], int &count);
void loadFromFile(char name[][50], string password[], char captain[][50], int &count);

int main() {
    for(int i=0; i<5; i++) {
        if(printc(i))
            cout << "\t \t \t";
        printt(i);
        cout << "\t \t \t";
        printm(i);
        cout << "\t \t \t";
        prints(i);
        cout << endl;
    }
    
    while(true) {
        int choice = menu();
        if(choice == 1) {
            if(signup())
                cout << "Signup Successful!\n";
            else
                cout << "Signup Failed!\n";
        }
        else if(choice == 2) {
            if(login()) {
                cout << "Login Successful!\n";
                role();
            }
            else
                cout << "Login Failed!\n";
        }
        else if(choice == 3) {
            cout << "Exiting...\n";
            break;
        }
    }
    
    return 0;
}

bool printc(int row) {
    if(row == 0 || row == 4) {
        cout << " CCCCC ";
        return true;
    }
    else if(row == 1 || row == 3) {
        cout << "C      ";
        return true;
    }
    else if(row == 2) {
        cout << "C      ";
        return true;
    }
    return false;
}

bool printt(int row) {
    if(row == 0) {
        cout << "TTTTTTT";
        return true;
    }
    else {
        cout << "   T   ";
        return true;
    }
}

bool printm(int row) {
    if(row == 0) {
        cout << "M     M";
        return true;
    }
    else if(row == 1) {
        cout << "MM   MM";
        return true;
    }
    else if(row == 2) {
        cout << "M M M M";
        return true;
    }
    else {
        cout << "M  M  M";
        return true;
    }
}

bool prints(int row) {
    if(row == 0 || row == 2 || row == 4) {
        cout << " SSSSS ";
        return true;
    }
    else if(row == 1) {
        cout << "S      ";
        return true;
    }
    else if(row == 3) {
        cout << "      S";
        return true;
    }
    return false;
}

bool signup() {
    string username, password, captain, role;
    
    start:
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    cout << "Enter team name: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);
    cout << "Enter captain name: ";
    getline(cin, captain);
    cout << "Enter role (admin/user): ";
    getline(cin, role);
    
    if(role != "admin" && role != "ADMIN" && role != "user" && role != "USER") {
        cout << "Invalid input!" << endl;
        goto start;
    }
    
    fstream file;
    file.open("Users.txt", ios::app);
    if(!file) {
        return false;
    }
    
    file << username << endl;
    file << password << endl;
    file << captain << endl;
    file << role << endl;
    file.close();
    
    return true;
}

bool login() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string username, password;
    
    cout << "Enter team name: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);
    
    fstream file("Users.txt", ios::in);
    string u, p, cap, r;
    
    while(getline(file, u) && getline(file, p) && getline(file, cap) && getline(file, r)) {
        if(u == username && p == password) {
            fstream current("current.txt", ios::out | ios::trunc);
            current << r;
            current.close();
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void admin() {
    char name[100][50];
    string password[100];
    char captain[100][50];
    int count = 0;
    
    while(true) {
        int choice = adminMenu();
        
        if(choice == 1)
            createTeams();
        else if(choice == 2)
            viewTeams();
        else if(choice == 3)
            createMatches();
        else if(choice == 4)
            viewMatches();
        else if(choice == 5)
            pointsTable();
        else if(choice == 6)
            addTeams(name, password, captain, count);
        else if(choice == 7)
            retrieveTeams(name, password, captain, count);
        else if(choice == 8)
            cout << updateTeams(name, password, captain, count) << endl;
        else if(choice == 9)
            deleteTeams(name, password, captain, count);
        else if(choice == 10)
            break;
        else
            cout << "Invalid Input!!!\n";
    }
}

void user() {
    while(true) {
        int choice = userMenu();
        
        if(choice == 1)
            viewTeams();
        else if(choice == 2)
            viewMatches();
        else if(choice == 3)
            pointsTable();
        else if(choice == 4)
            listofMatches();
        else if(choice == 5)
            squadEntry();
        else if(choice == 6)
            viewSquad();
        else if(choice == 7)
            break;
        else
            cout << "Invalid Input!!!";
    }
}

void createTeams() {
    string name, captain;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    cout << "Enter the name of your team: ";
    getline(cin, name);
    cout << "Enter the name of your captain: ";
    getline(cin, captain);
    
    fstream file;
    file.open("teams.txt", ios::app);
    file << name << endl;
    file << captain << endl;
    file.close();
    
    cout << "Team has been created successfully!" << endl;
}

void viewTeams() {
    fstream file;
    file.open("teams.txt", ios::in);
    
    if(!file) {
        cout << "No teams found!" << endl;
        return;
    }
    
    string team, captain;
    while(getline(file, team) && getline(file, captain)) {
        cout << "Team: " << team << "\nCaptain: " << captain << "\n\n";
    }
    file.close();
}

void createMatches() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string team1, team2, date;
    
    cout << "Enter the first team: ";
    getline(cin, team1);
    cout << "Enter the second team: ";
    getline(cin, team2);
    cout << "Enter the date of the match: ";
    getline(cin, date);
    
    fstream file;
    file.open("matches.txt", ios::app);
    file << team1 << endl;
    file << team2 << endl;
    file << date << endl;
    file.close();
    
    cout << "The match has been held successfully" << endl;
}

void viewMatches() {
    fstream file;
    file.open("matches.txt", ios::in);
    
    if(!file) {
        cout << "No matches found!" << endl;
        return;
    }
    
    string team1, team2, date;
    while(getline(file, team1) && getline(file, team2) && getline(file, date)) {
        cout << "Team1: " << team1 << endl;
        cout << "Team2: " << team2 << endl;
        cout << "Dated: " << date << endl << endl;
    }
    file.close();
}

void pointsTable() {
    int win, loss, draw, result;
    
    cout << "Enter the number of wins: ";
    cin >> win;
    cout << "Enter the number of losses: ";
    cin >> loss;
    cout << "Enter the number of draws: ";
    cin >> draw;
    
    result = win * 2 + draw * 1;
    
    cout << "Wins: " << win << endl;
    cout << "Losses: " << loss << endl;
    cout << "Draws: " << draw << endl;
    cout << "Result: " << result << endl;
    
    fstream file;
    file.open("PointsTable.txt", ios::app);
    file << win << endl;
    file << loss << endl;
    file << draw << endl;
    file.close();
}

void addTeams(char name[][50], string password[], char captain[][50], int &count) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    cout << "Enter the name of your team: ";
    cin.getline(name[count], 50);
    cout << "Enter the password: ";
    getline(cin, password[count]);
    cout << "Enter the name of your captain: ";
    cin.getline(captain[count], 50);
    
    fstream file;
    file.open("teams.txt", ios::app);
    file << name[count] << endl;
    file << password[count] << endl;
    file << captain[count] << endl;
    file.close();
    
    count++;
    cout << "Your team has been added successfully!" << endl;
}

void retrieveTeams(char name[][50], string password[], char captain[][50], int &count) {
    fstream file;
    file.open("teams.txt", ios::in);
    
    if(!file) {
        cout << "File did not find!!" << endl;
        return;
    }
    
    string team, pass, cap;
    while(getline(file, team) && getline(file, pass) && getline(file, cap)) {
        cout << "Team: " << team << endl;
        cout << "Password: " << pass << endl;
        cout << "Captain: " << cap << endl;
        cout << "--------------------------" << endl;
    }
    file.close();
}

string updateTeams(char name[][50], string password[], char captain[][50], int &count) {
    const int MAX = 100;
    string teams[MAX][3];
    
    fstream file("teams.txt", ios::in);
    if(!file.is_open()) {
        return "Error opening teams file.";
    }
    
    int cnt = 0;
    while(getline(file, teams[cnt][0]) && 
          getline(file, teams[cnt][1]) && 
          getline(file, teams[cnt][2]) && cnt < MAX) {
        cnt++;
    }
    file.close();
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string searchTeam;
    cout << "Enter team name to update: ";
    getline(cin, searchTeam);
    
    bool found = false;
    for(int i = 0; i < cnt; i++) {
        if(teams[i][0] == searchTeam) {
            found = true;
            cout << "Current Team Name: " << teams[i][0] << "\nEnter new Team Name (Enter to keep): ";
            string input;
            getline(cin, input);
            if(!input.empty()) teams[i][0] = input;
            
            cout << "Current Captain: " << teams[i][2] << "\nEnter new Captain (Enter to keep): ";
            getline(cin, input);
            if(!input.empty()) teams[i][2] = input;
            
            cout << "Current Password: " << teams[i][1] << "\nEnter new Password (Enter to keep): ";
            getline(cin, input);
            if(!input.empty()) teams[i][1] = input;
            break;
        }
    }
    
    if(!found) return "Team not found.";
    
    fstream out("teams.txt", ios::out);
    for(int i = 0; i < cnt; i++) {
        out << teams[i][0] << "\n" << teams[i][1] << "\n" << teams[i][2] << "\n";
    }
    out.close();
    
    return "Team updated successfully.";
}

void deleteTeams(char name[][50], string password[], char captain[][50], int &count) {
    char team[50];
    
    top:
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter the team which you want to delete: ";
    cin.getline(team, 50);
    
    int position = -1;
    for(int i = 0; i < count; i++) {
        if(strcmp(name[i], team) == 0) {
            position = i;
            break;
        }
    }
    
    if(position == -1) {
        cout << "Team cannot be found!" << endl;
        goto top;
    }
    
    cout << "Deleted Team: " << name[position] << endl;
    
    for(int i = position; i < count - 1; i++) {
        password[i] = password[i + 1];
        strcpy(captain[i], captain[i + 1]);
        strcpy(name[i], name[i + 1]);
    }
    
    count--;
    cout << "Team has been deleted successfully!" << endl;
}

int listofMatches() {
    string team;
    cout << "Enter your team name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, team);
    
    if(team == "pakistan" || team == "PAKISTAN") {
        cout << "Pakistan VS Netherlands Dated:6-12-2025 time:3:00 pm" << endl;
    }
    else if(team == "india" || team == "INDIA") {
        cout << "India VS Australia Dated:7-12-2025 time:4:00 pm" << endl;
    }
    else if(team == "england" || team == "ENGLAND") {
        cout << "England VS South Africa Dated:8-12-2025 time:5:00 pm" << endl;
    }
    else {
        cout << "No matches scheduled for this team." << endl;
    }
    
    return 0;
}

void squadEntry() {
    string name, captain;
    string squad[15];
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    cout << "Enter the name of your team: ";
    getline(cin, name);
    cout << "Enter the name of your captain: ";
    getline(cin, captain);
    
    for(int i = 0; i < 15; i++) {
        cout << "Enter squad member " << (i+1) << ": ";
        getline(cin, squad[i]);
    }
    
    fstream file;
    file.open("Squad.txt", ios::app);
    
    if(!file) {
        cout << "Squad file not found" << endl;
        return;
    }
    
    file << name << endl;
    file << captain << endl;
    for(int i = 0; i < 15; i++) {
        file << squad[i] << endl;
    }
    file.close();
    
    cout << "Squad entered successfully!" << endl;
}

void viewSquad() {
    fstream file;
    file.open("Squad.txt", ios::in);
    
    if(!file) {
        cout << "Squad file not found!" << endl;
        return;
    }
    
    string name, captain, squad[15];
    
    while(getline(file, name) && getline(file, captain)) {
        cout << "Team: " << name << endl;
        cout << "Captain: " << captain << endl;
        
        for(int i = 0; i < 15; i++) {
            if(getline(file, squad[i])) {
                cout << "Squad " << (i+1) << ": " << squad[i] << endl;
            }
        }
        cout << "-----------------" << endl;
    }
    file.close();
}

int menu() {
    int choice;
    bool result = true;
    
    cout << "\n-----------CRICKET TOURNAMENT MANAGEMENT SYSTEM---------------------------\n";
    cout << "1. SIGNUP" << endl;
    cout << "2. LOGIN" << endl;
    cout << "3. EXIT" << endl;
    cout << "\nEnter your choice(1,2,3): ";
    
    do {
        cin >> choice;
        if(choice == 1 || choice == 2 || choice == 3) {
            result = false;
        }
        else {
            result = true;
            cout << "Invalid input" << endl;
            cout << "Enter your Choice Again: ";
        }
    } while(result);
    
    return choice;
}

int adminMenu() {
    int choice;
    
    cout << "\n------ ADMIN MENU ------\n";
    cout << "1. Create Teams\n";
    cout << "2. View Teams\n";
    cout << "3. Create Matches\n";
    cout << "4. View Matches\n";
    cout << "5. Points Table\n";
    cout << "6. Add Teams\n";
    cout << "7. Retrieve Teams\n";
    cout << "8. Update Teams\n";
    cout << "9. Delete Teams\n";
    cout << "10. Logout\n";
    
    first:
    cout << "Enter your choice: ";
    cin >> choice;
    
    if(choice < 1 || choice > 10) {
        cout << "Invalid Input!" << endl;
        goto first;
    }
    
    return choice;
}

int userMenu() {
    int choice;
    
    cout << "\n------ USER MENU ------\n";
    cout << "1. View Teams\n";
    cout << "2. View Matches\n";
    cout << "3. Points Table\n";
    cout << "4. List of Matches\n";
    cout << "5. Squad Entry\n";
    cout << "6. View Squad\n";
    cout << "7. Logout\n";
    
    first:
    cout << "Enter your choice: ";
    cin >> choice;
    
    if(choice < 1 || choice > 7) {
        cout << "Invalid input!" << endl;
        goto first;
    }
    
    return choice;
}

void role() {
    string r;
    fstream file("current.txt", ios::in);
    
    if(!file) {
        cout << "Error reading current role!" << endl;
        return;
    }
    
    file >> r;
    file.close();
    
    if(r == "admin" || r == "ADMIN")
        admin();
    else if(r == "user" || r == "USER")
        user();
    else
        cout << "Invalid Role!\n";
}

void saveToFile(char name[][50], string password[], char captain[][50], int &count) {
    ofstream file_out("teams.txt", ios::out);
    
    if(!file_out) {
        cout << "Error opening file!\n";
        return;
    }
    
    for(int i = 0; i < count; i++) {
        file_out << name[i] << endl;
        file_out << password[i] << endl;
        file_out << captain[i] << endl;
    }
    
    file_out.close();
    cout << "Data saved to file successfully!\n";
}

void loadFromFile(char name[][50], string password[], char captain[][50], int &count) {
    ifstream file_in("teams.txt", ios::in);
    
    if(!file_in) {
        cout << "Error in loading the file!\n";
        return;
    }
    
    count = 0;
    string temp;
    
    while(getline(file_in, temp) && count < 100) {
        strcpy(name[count], temp.c_str());
        getline(file_in, password[count]);
        getline(file_in, temp);
        strcpy(captain[count], temp.c_str());
        count++;
    }
    
    file_in.close();
    cout << "Data Loaded!\n";
}