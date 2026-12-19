#include <iostream>  // this library will help me to use cin and cout for taking input and displaying output
#include <fstream>   // this library will help me to use fstream for reading data from files and writing data into files
#include <string>    // this library will help me to use string, getline(), find() and string::npos for working with text
#include <cstdio>    // this library will help me to use remove() and rename() for deleting and renaming files
#include <sstream>  // this library will help me to use stringstream for checking and validating numeric input
#include <cmath>    // this library will help me to use isfinite() to ensure that ticket fare is a valid finite number
#include <cctype>   // this library will help me to use isalpha() to ensure that the train name starts with an alphabet
#include <cstdlib>  // this library will help me to use system() for clearing the screen and changing console settings
#include <conio.h>  // this library will help me to use getch() for taking a character input without pressing Enter
#include <windows.h> // this library will help me to use Windows console functions like SetConsoleCursorPosition() and GetStdHandle()

using namespace std;

void writeLog(string message);
int resetPassengerPassword(string UserName[], string Password[], string UserRole[], int Count);
void loadAdminPassword(string &adminPass);
void resetAdminPassword(string &adminPass);

void pauseForKey()
{
    cout << "\n\nPress any key to continue...";

    if (cin.peek() == '\n') // peek() checks the next character without removing it from the input buffer
        cin.ignore(1000, '\n'); // ignore() removes the leftover input characters until it finds a newline

    getch(); // getch() waits for the user to press any key without requiring Enter
}

void gotoxy(int x, int y) // this will help me in controling my cursor position
{
    COORD positions;
    positions.X = x;
    positions.Y = y;

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), positions); // these Windows functions help me move the cursor to the required console position
}

void loadUsers(string UserName[], string Password[], string UserRole[], int &Count) // this help in loading users
{
    fstream f;
    f.open("users.txt", ios::in);

    Count = 0;

    while (Count < 100 && f >> UserName[Count] >> Password[Count] >> UserRole[Count])
    {
        Count++;
    }

    f.close(); // close() closes the file after reading the user records
}

// Passenger Signup
void SignUp(string UserName[], string Password[], string UserRole[], int &Count)
{
    string username, password;

    system("cls"); // system() is used to clear the console screen

    cout << endl;
    cout << "\t\t====== Welcome to Passenger sign up Portal ======";
    cout << endl;

    if (Count >= 100)
    {
        cout << "\nAccount Limit Has Reached Already ! \n No new Account registration allowed";
        return;
    }

    cout << "\nPlease create your account to access railway services.";

    cout << endl << "\nEnter user's name: ";
    cin >> username;

    for (int i = 0; i < Count; i++)
    {
        if (UserName[i] == username)
        {
            cout << "\nUsername already exists!";
            cout << "\nPlease try another username.";
            return;
        }
    }

    cout << endl << "Enter strong Password: ";
    cin >> password;

    UserName[Count] = username;
    Password[Count] = password;
    UserRole[Count] = "Passenger";

    Count++;

    fstream f;
    f.open("users.txt", ios::app);

    f << username << " " << password << " Passenger\n";

    f.close();

    cout << "\nAccount created successfully!";
    cout << "\nYou can now login using your username and password.";

    writeLog("New passenger registered: " + username);
}

// Passenger Sign In
int SignIn(string UserName[], string Password[], string UserRole[], int Count)
{
    string username, password;
    char choice;

    system("cls");

    cout << endl << "\t\t====== Welcome to Sign in ======\n";

    cout << "\nEnter your registered username: ";
    cin >> username;

    cout << "Enter your password: ";
    cin >> password;

    for (int i = 0; i < Count; i++)
    {
        if (UserName[i] == username && Password[i] == password)
        {
            cout << "\nLogin Successful!";
            cout << "\nWelcome to Railway Services!";
            return i;
        }
    }

    cout << "\nInvalid Username or Password!";

    cout << "\n\nForgot your password?";
    cout << "\nEnter Y to reset your password.";
    cout << "\nEnter N to return to main menu.";
    cout << "\nYour choice: ";

    cin >> choice;

    if (choice == 'Y' || choice == 'y')
    {
        int result = resetPassengerPassword(UserName, Password, UserRole, Count);

        if (result == 1)
        {
            return -2;
        }
        else if (result == 0)
        {
            return -3;
        }
    }
    else if (choice == 'N' || choice == 'n')
    {
        cout << "\nReturning to main menu...";
        pauseForKey();
        return -1;
    }
    else
    {
        cout << "\nInvalid choice!";
        pauseForKey();
    }

    return -1;
}

// Load Trains
void loadTrains(string numbers[], string names[], string sources[], string destinations[], int seats[], float fares[], int &count)
{
    fstream f;
    f.open("trains.txt", ios::in);

    count = 0;

    while (count < 100 && getline(f, numbers[count], '|')) // getline() reads train data until it finds the | separator
    {
        if (!getline(f, names[count], '|') ||
            !getline(f, sources[count], '|') ||
            !getline(f, destinations[count], '|'))
            break;

        if (!(f >> seats[count]))
            break;

        f.ignore(); // ignore() removes the separator or newline left after reading the seats

        if (!(f >> fares[count]))
            break;

        f.ignore();

        count++;
    }

    f.close();
}

// Save train records this is admin function
void saveTrains(string numbers[], string names[], string sources[], string destinations[], int seats[], float fares[], int count)
{
    fstream f;
    f.open("trains.txt", ios::out);

    for (int i = 0; i < count; i++)
    {
        f << numbers[i] << "|"
          << names[i] << "|"
          << sources[i] << "|"
          << destinations[i] << "|"
          << seats[i] << "\n"
          << fares[i] << "\n";
    }

    f.close();
}

// Puts 10 ready-made trains in trains.txt when the file is empty or missing
void addDefaultTrains()
{
    string numbers[100], names[100], sources[100], destinations[100];
    int seats[100], count;
    float fares[100];

    loadTrains(numbers, names, sources, destinations, seats, fares, count);

    if (count > 0)
        return;

    string defNumbers[10] = {"101", "102", "103", "104", "105", "106", "107", "108", "109", "110"};

    string defNames[10] = {"Green_Line", "Karakoram_Express", "Awam_Express", "Tezgam", "Jaffar_Express",
                           "Allama_Iqbal_Express", "Shalimar_Express", "Rawal_Express", "Millat_Express", "Khyber_Mail"};

    string defSources[10] = {"Karachi", "Karachi", "Lahore", "Karachi", "Quetta",
                             "Karachi", "Lahore", "Lahore", "Karachi", "Karachi"};

    string defDestinations[10] = {"Islamabad", "Lahore", "Karachi", "Rawalpindi", "Peshawar",
                                  "Sialkot", "Multan", "Rawalpindi", "Faisalabad", "Peshawar"};

    int defSeats[10] = {120, 150, 150, 130, 90, 100, 110, 140, 120, 100};

    float defFares[10] = {8500, 4500, 4200, 5200, 6000, 5000, 1800, 1500, 4000, 6500};

    for (int i = 0; i < 10; i++)
    {
        numbers[i] = defNumbers[i];
        names[i] = defNames[i];
        sources[i] = defSources[i];
        destinations[i] = defDestinations[i];
        seats[i] = defSeats[i];
        fares[i] = defFares[i];
    }

    saveTrains(numbers, names, sources, destinations, seats, fares, 10);
}

// Admin adds a train
void addTrain()
{
    string numbers[100], names[100], sources[100], destinations[100];
    int seats[100], count;
    float fares[100];

    loadTrains(numbers, names, sources, destinations, seats, fares, count);

    system("cls");

    cout << "\n\t\t===== ADD NEW TRAIN =====\n";

    if (count >= 100)
    {
        cout << "\nSorry! The maximum train limit has been reached.";
        cout << "\nNo more trains can be registered.";
        return;
    }

    cout << "\nPlease enter the following details to register a new train.";
    cout << "\nAll fields are required.";
    cout << "\n\nInput Guidelines:";
    cout << "\n1. Train Number: Enter a unique train number.";
    cout << "\n2. Train Name: Must start with an English alphabet (A-Z or a-z).";
    cout << "\n   Use underscore (_) instead of spaces.";
    cout << "\n   Example: Green_Line or Pakistan_Express.";
    cout << "\n3. Departure City: Enter a city name.";
    cout << "\n4. Destination City: Enter a different city name.";
    cout << "\n5. Available Seats: Enter a positive whole number.";
    cout << "\n   Example: 120.";
    cout << "\n6. Ticket Fare: Enter a positive number.";
    cout << "\n   Example: 2500 or 2500.50.";
    cout << "\n\nNote: Do not use the | character in text fields.\n";

    // Clear the previous menu input
    cin.ignore(1000, '\n');

    // Train Number Validation
    while (true)
    {
        cout << "\nTrain Number: ";
        getline(cin, numbers[count]);

        if (numbers[count].empty()) // empty() checks whether the user entered an empty string
        {
            cout << "\nTrain number cannot be empty!";
            cout << "\nPlease enter a valid train number.\n";
            continue;
        }

        if (numbers[count].find('|') != string::npos) // find() searches for | and npos means that the character was not found
        {
            cout << "\nThe character | is not allowed!";
            cout << "\nPlease enter another train number.\n";
            continue;
        }

        bool duplicate = false;

        for (int i = 0; i < count; i++)
        {
            if (numbers[i] == numbers[count])
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            cout << "\nThis train number already exists!";
            cout << "\nPlease enter a different train number.\n";
        }
        else
        {
            break;
        }
    }

    // Train Name Validation
    while (true)
    {
        cout << "\nTrain Name (use _ instead of spaces): ";
        getline(cin, names[count]);

        if (names[count].empty())
        {
            cout << "\nTrain name cannot be empty!";
            cout << "\nPlease enter the train name again.\n";
        }
        else if (!isalpha(static_cast<unsigned char>(names[count][0]))) // isalpha() checks whether the first character is an alphabet; static_cast converts it to a safe character value
        {
            cout << "\nInvalid Train Name!";
            cout << "\nThe train name must start with an alphabet (A-Z or a-z).";
            cout << "\nExamples: Green_Line, Karakoram_Express\n";
        }
        else if (names[count].find('|') != string::npos)
        {
            cout << "\nThe character | is not allowed in the train name!";
            cout << "\nPlease enter the train name again.\n";
        }
        else
        {
            break;
        }
    }

    // Departure City Validation
    while (true)
    {
        cout << "\nDeparture City: ";
        getline(cin, sources[count]);

        if (sources[count].empty())
        {
            cout << "\nDeparture city cannot be empty!";
            cout << "\nPlease enter the departure city again.\n";
        }
        else if (sources[count].find('|') != string::npos)
        {
            cout << "\nThe character | is not allowed!";
            cout << "\nPlease enter the departure city again.\n";
        }
        else
        {
            break;
        }
    }

    // Destination City Validation
    while (true)
    {
        cout << "\nDestination City: ";
        getline(cin, destinations[count]);

        if (destinations[count].empty())
        {
            cout << "\nDestination city cannot be empty!";
            cout << "\nPlease enter the destination city again.\n";
        }
        else if (destinations[count].find('|') != string::npos)
        {
            cout << "\nThe character | is not allowed!";
            cout << "\nPlease enter the destination city again.\n";
        }
        else if (sources[count] == destinations[count])
        {
            cout << "\nDeparture and destination cities cannot be the same!";
            cout << "\nPlease enter a different destination city.\n";
        }
        else
        {
            break;
        }
    }

    // Available Seats Validation
    while (true)
    {
        string input;
        stringstream ss;
        char extra;

        cout << "\nAvailable Seats: ";
        getline(cin, input);

        ss.str(input); // str() places the entered text inside the stringstream for validation

        if (!(ss >> seats[count]) || (ss >> extra))
        {
            cout << "\nInvalid input!";
            cout << "\nPlease enter a whole number for available seats.\n";
        }
        else if (seats[count] <= 0)
        {
            cout << "\nAvailable seats must be greater than zero!";
            cout << "\nPlease enter a valid seat quantity.\n";
        }
        else
        {
            break;
        }
    }

    // Ticket Fare Validation
    while (true)
    {
        string input;
        stringstream ss;
        char extra;

        cout << "\nTicket Fare: ";
        getline(cin, input);

        ss.str(input);

        if (!(ss >> fares[count]) || (ss >> extra) || !isfinite(fares[count])) // isfinite() checks that the entered fare is not infinity or NaN
        {
            cout << "\nInvalid input!";
            cout << "\nPlease enter a valid numeric ticket fare.\n";
        }
        else if (fares[count] <= 0)
        {
            cout << "\nTicket fare must be greater than zero!";
            cout << "\nPlease enter a valid fare.\n";
        }
        else
        {
            break;
        }
    }

    count++;

    saveTrains(numbers, names, sources, destinations, seats, fares, count);

    cout << "\n\n======================================";
    cout << "\n       TRAIN ADDED SUCCESSFULLY!";
    cout << "\n======================================";

    cout << "\n\nTrain Number: " << numbers[count - 1];
    cout << "\nTrain Name: " << names[count - 1];
    cout << "\nDeparture City: " << sources[count - 1];
    cout << "\nDestination City: " << destinations[count - 1];
    cout << "\nAvailable Seats: " << seats[count - 1];
    cout << "\nTicket Fare: " << fares[count - 1];

    cout << "\n\nThe new train has been saved successfully.";

    writeLog("New train added: " + numbers[count - 1]);

    // data tu pichly index pr tha count ++ sy phlay...islia hum ny iskoo -1 kia
    // The + joins two strings together. us string ki value yhaan print ho jay gi
}

// Display all trains
void viewTrains()
{
    string numbers[100], names[100], sources[100], destinations[100];
    int seats[100], count;
    float fares[100];

    loadTrains(numbers, names, sources, destinations, seats, fares, count);

    system("cls");

    cout << "\n\t\t===== AVAILABLE TRAINS =====\n\n";

    cout << "Here are all the currently registered trains.\n";

    if (count == 0)
    {
        cout << "\nNo trains available!";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "\nTrain Number: " << numbers[i];
        cout << "\nTrain Name: " << names[i];
        cout << "\nFrom: " << sources[i];
        cout << "\nTo: " << destinations[i];
        cout << "\nSeats: " << seats[i];
        cout << "\nFare: " << fares[i];
        cout << "\n-----------------------------";
    }
}

// Search trains
void searchTrain()
{
    string numbers[100], names[100], sources[100], destinations[100];
    int seats[100], count;
    float fares[100];

    loadTrains(numbers, names, sources, destinations, seats, fares, count);

    string source, destination;
    bool found = false;

    system("cls");

    cout << "\n\t\t===== SEARCH TRAIN =====\n";

    cout << "\nEnter your departure city: ";
    cin >> source;

    cout << "Enter your destination city: ";
    cin >> destination;

    cout << "\nSearching for available trains...\n";

    for (int i = 0; i < count; i++)
    {
        if (sources[i] == source && destinations[i] == destination)
        {
            cout << "\nTrain Number: " << numbers[i];
            cout << "\nTrain Name: " << names[i];
            cout << "\nAvailable Seats: " << seats[i];
            cout << "\nFare: " << fares[i] << "\n";

            found = true;
        }
    }

    if (found == false)
        cout << "\nNo matching train found!";
}

// Book a seat
void bookSeat(string username)
{
    string numbers[100], names[100], sources[100], destinations[100];
    int seats[100], count;
    float fares[100];

    loadTrains(numbers, names, sources, destinations, seats, fares, count);

    string trainNumber;
    int quantity;

    system("cls");

    cout << "\n\t\t===== BOOK TICKET =====\n";

    cout << "\nPlease enter the train number you want to book: ";
    cin >> trainNumber;

    int index = -1;

    for (int i = 0; i < count; i++)
    {
        if (numbers[i] == trainNumber)
            index = i;
    }

    if (index == -1)
    {
        cout << "\nTrain not found!";
        return;
    }

    if (seats[index] == 0)
    {
        cout << "\nSorry, no seats available on this train!";
        return;
    }

    cout << "\nAvailable Seats: " << seats[index];
    cout << "\nTicket Fare: " << fares[index];

    cout << "\n\nHow many seats would you like to reserve? ";
    cin >> quantity;

    if (cin.fail()) // fail() checks whether the input operation failed, such as when the user enters text instead of a number
    {
        cin.clear(); // clear() resets the input error state so the program can continue taking input
        cin.ignore(1000, '\n');
        cout << "\nPlease enter a valid whole number!";
        return;
    }

    cin.ignore(1000, '\n');

    if (quantity <= 0 || quantity > seats[index])
    {
        cout << "\nInvalid seat quantity!";
        cout << "\nPlease enter a quantity between 1 and " << seats[index] << ".";
        return;
    }

    seats[index] -= quantity;

    saveTrains(numbers, names, sources, destinations, seats, fares, count);

    fstream f;
    f.open("bookings.txt", ios::app);

    f << username << " " << trainNumber << " "
      << quantity << " Active\n";

    f.close();

    cout << "\nBooking Successful!";
    cout << "\nYour seats have been reserved successfully.";
    cout << "\nTotal Fare: " << quantity * fares[index];
    cout << "\nThank you for choosing Railway Services!";

    writeLog("Booking made by: " + username);
}

// Cancel Booking
void cancelBoking(string username)
{
    string user, trainNumber, status;
    string cancelNumber;
    int quantity;
    bool found = false;

    system("cls");

    cout << "\n\t\t===== CANCEL BOOKING =====\n";

    cout << "\nEnter the train number associated with your active booking: ";
    cin >> cancelNumber;

    fstream f, temp;
    f.open("bookings.txt", ios::in);
    temp.open("temp.txt", ios::out);

    string numbers[100], names[100], sources[100], destinations[100];
    int seats[100], count;
    float fares[100];

    loadTrains(numbers, names, sources, destinations, seats, fares, count);

    while (f >> user >> trainNumber >> quantity >> status)
    {
        if (user == username && trainNumber == cancelNumber && status == "Active" && !found)
        {
            for (int i = 0; i < count; i++)
            {
                if (numbers[i] == trainNumber)
                {
                    seats[i] += quantity;
                    found = true;
                    break;
                }
            }

            if (found)
                status = "Cancelled";
        }

        temp << user << " " << trainNumber << " "
             << quantity << " " << status << "\n";
    }

    f.close();
    temp.close();

    if (found)
    {
        remove("bookings.txt"); // remove() deletes the old booking file before replacing it with the updated temporary file
        rename("temp.txt", "bookings.txt"); // rename() changes the temporary file name to bookings.txt

        saveTrains(numbers, names, sources, destinations, seats, fares, count);

        cout << "\nBooking cancelled successfully!";
        cout << "\nYour seats have been added back to the available seats.";

        writeLog("Booking cancelled by: " + username);
    }
    else
    {
        remove("temp.txt");
        cout << "\nNo active booking found for this train!";
    }
}

// Show bookings of the logged-in passenger
void viewMyBookings(string username)
{
    string user, trainNumber, status;
    int quantity;
    bool found = false;

    system("cls");

    cout << "\n\t\t===== MY BOOKINGS =====\n\n";

    cout << "Displaying your booking records...\n\n";

    fstream f;
    f.open("bookings.txt", ios::in);

    while (f >> user >> trainNumber >> quantity >> status)
    {
        if (user == username)
        {
            cout << "Train Number: " << trainNumber;
            cout << "\nSeats: " << quantity;
            cout << "\nStatus: " << status;
            cout << "\n-----------------------------\n";

            found = true;
        }
    }

    f.close();

    if (!found)
        cout << "No bookings found!";
}

// Send message to Admin
void sendMessage(string username)
{
    string message;

    system("cls");

    cout << "\n\t\t===== SEND MESSAGE =====\n";

    cout << "\nPlease write your feedback or message for the railway administration.";

    cin.ignore(1000, '\n');

    cout << "\nEnter Your Message: ";
    getline(cin, message);

    if (message == "")
    {
        cout << "\nMessage cannot be empty!";
        return;
    }

    fstream f;
    f.open("messages.txt", ios::app);

    f << username << ": " << message << "\n";

    f.close();

    cout << "\nMessage sent successfully!";
    cout << "\nThank you for your feedback.";
}

// Save processing history
void writeLog(string message)
{
    fstream f;

    /*For example:
    - Passenger booked a ticket.
    - Passenger cancelled a booking.
    - Admin performed an operation.
    It saves these activities in a file named processing_log.txt*/

    f.open("processing_log.txt", ios::app);

    f << message << "\n";

    f.close();
}

// Reset Passenger Password
int resetPassengerPassword(string UserName[], string Password[], string UserRole[], int Count)
{
    string username, newPassword, confirmPassword;

    cout << "\n\t\t===== FORGOT PASSWORD =====\n";

    cout << "\nEnter your registered username: ";
    cin >> username;

    for (int i = 0; i < Count; i++)
    {
        if (UserName[i] == username && UserRole[i] == "Passenger")
        {
            cout << "\nAccount found successfully!";

            cout << "\nEnter your new password: ";
            cin >> newPassword;

            cout << "Confirm your new password: ";
            cin >> confirmPassword;

            if (newPassword != confirmPassword)
            {
                cout << "\nPasswords do not match!";
                cout << "\nPassword reset unsuccessful.";

                pauseForKey();

                return -1;
            }

            Password[i] = newPassword;

            fstream f;
            f.open("users.txt", ios::out);

            for (int j = 0; j < Count; j++)
            {
                f << UserName[j] << " "
                  << Password[j] << " "
                  << UserRole[j] << "\n";
            }

            f.close();

            cout << "\nPassword changed successfully!";
            cout << "\nYour new password has been saved.";

            writeLog("Passenger password changed: " + username);

            cout << "\nPlease sign in again using your new password.";
            pauseForKey();

            return 1;
        }
    }

    cout << "\nAccount does not exist!";
    cout << "\nPlease create an account first.";
    cout << "\nRedirecting to Passenger Sign Up...";

    pauseForKey();

    return 0;
}

// Load Admin Password
void loadAdminPassword(string &adminPass)
{
    fstream f;
    f.open("admin.txt", ios::in);

    if (f)
    {
        if (!(f >> adminPass))
        {
            adminPass = "admin123";

            f.close();

            f.open("admin.txt", ios::out);
            f << adminPass;
        }

        f.close();
    }
    else
    {
        // Create default admin password on first run
        adminPass = "admin123";

        f.open("admin.txt", ios::out);
        f << adminPass;
        f.close();
    }
}

// Reset Admin Password
void resetAdminPassword(string &adminPass)
{
    string newPassword, confirmPassword;

    cout << "\n\t\t===== ADMIN FORGOT PASSWORD =====\n";

    cout << "\nEnter your new password: ";
    cin >> newPassword;

    cout << "Confirm your new password: ";
    cin >> confirmPassword;

    if (newPassword != confirmPassword)
    {
        cout << "\nPasswords do not match!";
        cout << "\nPassword reset unsuccessful.";
        pauseForKey();
        return;
    }

    adminPass = newPassword;

    fstream f;
    f.open("admin.txt", ios::out);

    f << adminPass;

    f.close();

    cout << "\nAdmin password changed successfully!";
    cout << "\nYour new password has been saved.";

    writeLog("Admin password changed");

    pauseForKey();
}

// Admin menu
void adminMenu()
{
    int choice;

    do
    {
        system("cls");

        cout << "\n\t\t************************";
        cout << "\n\t\t       ADMIN PANEL";
        cout << "\n\t\t************************";

        cout << "\n\n1. Add Train";
        cout << "\n2. View Trains";
        cout << "\n3. View Passenger Messages";
        cout << "\n4. Logout";

        cout << "\n\nSelect an option to continue.";
        cout << "\nEnter Choice: ";

        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1)
        {
            addTrain();
            pauseForKey();
        }
        else if (choice == 2)
        {
            viewTrains();
            pauseForKey();
        }
        else if (choice == 3)
        {
            system("cls");

            fstream f;
            f.open("messages.txt", ios::in);

            string line;

            cout << "\n===== PASSENGER MESSAGES =====\n\n";

            while (getline(f, line))
                cout << line << "\n";

            f.close();

            pauseForKey();
        }
        else if (choice != 4)
        {
            cout << "\nInvalid Choice!";
            cout << "\nPlease select a number between 1 and 4.";
            pauseForKey();
        }

    } while (choice != 4);
}

// Passenger menu
void passengerMenu(string username)
{
    int choice;

    do
    {
        system("cls");

        cout << "\n\t\t************************";
        cout << "\n\t\t     PASSENGER PANEL";
        cout << "\n\t\t************************";

        cout << "\n\nWelcome, " << username;

        cout << "\n\n1. View Trains";
        cout << "\n2. Search Train";
        cout << "\n3. Book Ticket";
        cout << "\n4. Cancel Booking";
        cout << "\n5. View My Bookings";
        cout << "\n6. Send Message";
        cout << "\n7. Logout";

        cout << "\n\nSelect an option to continue.";
        cout << "\nEnter Choice: ";

        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1)
            viewTrains();
        else if (choice == 2)
            searchTrain();
        else if (choice == 3)
            bookSeat(username);
        else if (choice == 4)
            cancelBoking(username);
        else if (choice == 5)
            viewMyBookings(username);
        else if (choice == 6)
            sendMessage(username);
        else if (choice != 7)
        {
            cout << "\nInvalid Choice!";
            cout << "\nPlease select a number between 1 and 7.";
        }

        if (choice != 7)
            pauseForKey();

    } while (choice != 7);
}

// my main contain local arrays whose count increase by "pass by reference"
int main()
{
    // Local arrays: no global arrays
    string usernames[100], passwords[100], roles[100];
    int count = 0;

    string adminPass, adminPassInput;

    loadUsers(usernames, passwords, roles, count);

    loadAdminPassword(adminPass);

    addDefaultTrains();

    int choice;

    do
    {
        system("cls");
        system("color 73");

        gotoxy(55, 0);
        cout << "..............................................." << endl;
        gotoxy(55, 1);
        cout << "-----------------------------------------------" << endl;
        gotoxy(55, 2);
        cout << "\"                                             \"" << endl;
        gotoxy(55, 3);
        cout << "\"                                             \"" << endl;
        gotoxy(55, 4);
        cout << "          ==============================        " << endl;
        gotoxy(55, 5);
        cout << "\"         TRAIN SEAT RESERVATION SYSTEM       \"" << endl;
        gotoxy(55, 6);
        cout << "          ==============================        " << endl;
        gotoxy(55, 7);
        cout << "\"                                             \"" << endl;
        gotoxy(55, 8);
        cout << "\"                                             \"" << endl;
        gotoxy(55, 9);
        cout << "-----------------------------------------------" << endl;
        gotoxy(55, 10);
        cout << "..............................................." << endl;

        gotoxy(15, 14);
        cout << "Welcome to Railway Services!";

        gotoxy(60, 16);
        cout << "1. Admin Login" << endl;
        gotoxy(60, 17);
        cout << "2. Passenger Login" << endl;
        gotoxy(60, 18);
        cout << "3. Passenger Signup" << endl;
        gotoxy(60, 19);
        cout << "4. Exit" << endl;

        gotoxy(60, 21);
        cout << "Please select an option to continue: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1)
        {
            string adminUser;
            char forgotChoice;

            system("cls");

            cout << "\n\t\t===== ADMIN LOGIN =====\n";

            cout << "\nPlease enter your admin username: ";
            cin >> adminUser;

            cout << "Please enter your admin password: ";
            cin >> adminPassInput;

            if (adminUser == "admin" && adminPassInput == adminPass)
            {
                cout << "\nAdmin Login Successful!";
                cout << "\nWelcome to Admin Panel!";

                pauseForKey();

                adminMenu();
            }
            else
            {
                cout << "\nInvalid Admin Username or Password!";

                cout << "\n\nForgot your password?";
                cout << "\nEnter Y to create a new password.";
                cout << "\nEnter N to return to main menu.";

                cout << "\n\nYour choice: ";
                cin >> forgotChoice;

                if (forgotChoice == 'Y' || forgotChoice == 'y')
                {
                    resetAdminPassword(adminPass);
                }
                else if (forgotChoice == 'N' || forgotChoice == 'n')
                {
                    cout << "\nReturning to main menu...";
                    pauseForKey();
                }
                else
                {
                    cout << "\nInvalid choice!";
                    pauseForKey();
                }
            }
        }
        else if (choice == 2)
        {
            int index = SignIn(usernames, passwords, roles, count);

            if (index >= 0)
            {
                pauseForKey();
                passengerMenu(usernames[index]);
            }
            else if (index == -2)
            {
                // Password changed, transfer control to Sign In page
                index = SignIn(usernames, passwords, roles, count);

                if (index >= 0)
                {
                    pauseForKey();
                    passengerMenu(usernames[index]);
                }
            }
            else if (index == -3)
            {
                // Account does not exist, transfer control to Sign Up page
                SignUp(usernames, passwords, roles, count);
                pauseForKey();
            }
        }
        else if (choice == 3)
        {
            SignUp(usernames, passwords, roles, count);
            pauseForKey();
        }
        else if (choice == 4)
        {
            system("cls");
            cout << "\n\n\tThank you for using Railway Reservation System!";
        }
        else
        {
            cout << "\n\tInvalid Choice!";
            cout << "\n\tPlease select an option between 1 and 4.";
            pauseForKey();
        }

    } while (choice != 4);

    system("cls");

    cout << "\n\n\tThank you for using Railway Reservation System!";

    return 0;
}