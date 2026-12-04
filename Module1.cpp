#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct Flight
{
    int FlightID = 0;
    string Source;
    string Destination;
    string Airline;
    int DepartureTime = 0;
    int ArrivalTime = 0;
    double DurationHours = 0;
    int TicketPrice = 0;
    string Status = "Scheduled";
    int DelayMinutes = 0;

    int Comfort = 1;
    int Safety = 1;
    int Punctuality = 1;
    int Medical = 1;

};

struct Node
{
    int FlightID;
    string Source;
    string Destination;
    string Airline;
    int DepartureTime;
    int ArrivalTime;
    double DurationHours;
    int TicketPrice;
    string Status;
    int DelayMinutes;

    int Comfort;
    int Safety;
    int Punctuality;
    int Medical;

    Node* left;
    Node* right;
    Node* p;

    Node(Flight f)
    {
        FlightID = f.FlightID;
        Source = f.Source;
        Destination = f.Destination;
        Airline = f.Airline;
        DepartureTime = f.DepartureTime;
        ArrivalTime = f.ArrivalTime;
        DurationHours = f.DurationHours;
        TicketPrice = f.TicketPrice;
        Status = f.Status;
        DelayMinutes = f.DelayMinutes;

        Comfort = f.Comfort;
        Safety = f.Safety;
        Punctuality = f.Punctuality;
        Medical = f.Medical;

        left = nullptr;
        right = nullptr;
        p = nullptr;
    }
};

class FlightManagementSystem
{
private:

    Node* root;

    string toLower(string text)
    {
        for (int i = 0; i < text.length(); i++)
        {
            if (text[i] >= 'A' && text[i] <= 'Z')
            {
                text[i] = text[i] + 32;
            }
        }
        return text;
    }

    bool sameText(string a, string b)
    {
        return toLower(a) == toLower(b);
    }

    bool validRating(int rating)
    {
        return rating >= 1 && rating <= 5;
    }

    bool validTime(int time)
    {
        int hours = time / 100;
        int minutes = time % 100;

        return (hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59);
    }


    bool withinOne(int flightRating, int userRating)
    {
        return flightRating >= userRating - 1 && flightRating <= userRating + 1;
    }

    bool flightMatch(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical)
    {
        if (x == nullptr)
            return false;
        return sameText(x->Source, source) && sameText(x->Destination, destination) &&
            withinOne(x->Comfort, comfort) && withinOne(x->Safety, safety) &&
            withinOne(x->Punctuality, punctuality) && withinOne(x->Medical, medical);
    }

    int countMatchingFlights(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical)
    {
        if (x == nullptr)
            return 0;

        int count = 0;

        count += countMatchingFlights(x->left, source, destination, comfort, safety, punctuality, medical);

        if (flightMatch(x, source, destination, comfort, safety, punctuality, medical))
        {
            count++;
        }

        count += countMatchingFlights(x->right, source, destination, comfort, safety, punctuality, medical);

        return count;
    }

    void displayMatchingFlights(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical)
    {
        if (x == nullptr)
            return;

        displayMatchingFlights(x->left, source, destination, comfort, safety, punctuality, medical);

        if (flightMatch(x, source, destination, comfort, safety, punctuality, medical))
        {
            displayFlight(x);
        }

        displayMatchingFlights(x->right, source, destination, comfort, safety, punctuality, medical);
    }

    int addMinutesToTime(int time, int minutes)
    {
        int hour = time / 100;
        int minute = time % 100;

        int totalMinutes = hour * 60 + minute + minutes;

        totalMinutes = (totalMinutes % (24 * 60) + (24 * 60)) % (24 * 60);

        int newHour = totalMinutes / 60;
        int newMinute = totalMinutes % 60;

        return newHour * 100 + newMinute;
    }

    void displayFlight(Node* x)
    {
        cout << "\nFlight ID: " << x->FlightID;
        cout << "\nSource: " << x->Source;
        cout << "\nDestination: " << x->Destination;
        cout << "\nAirline: " << x->Airline;
        cout << "\nDeparture Time: " << x->DepartureTime;
        cout << "\nArrival Time: " << x->ArrivalTime;
        cout << "\nDuration: " << x->DurationHours << " hours";
        cout << "\nTicket Price: PKR " << x->TicketPrice;
        cout << "\nStatus: " << x->Status;
        cout << "\nDelayed By: " << x->DelayMinutes << " minutes";
        cout << "\nComfort Rating: " << x->Comfort;
        cout << "\nSafety Rating: " << x->Safety;
        cout << "\nPunctuality Rating: " << x->Punctuality;
        cout << "\nMedical Assistance Rating: " << x->Medical;
    }

    void savePreorder(Node* x, ofstream& file)
    {
        if (x == nullptr)
            return;

        file << x->FlightID << " "
            << x->Source << " "
            << x->Destination << " "
            << x->Airline << " "
            << x->DepartureTime << " "
            << x->ArrivalTime << " "
            << x->DurationHours << " "
            << x->TicketPrice << " "
            << x->Status << " "
            << x->DelayMinutes << " "
            << x->Comfort << " "
            << x->Safety << " "
            << x->Punctuality << " "
            << x->Medical << endl;

        savePreorder(x->left, file);
        savePreorder(x->right, file);
    }

    void saveFlights()
    {
        ofstream file("flights.txt");

        if (!file)
        {
            cout << "Error opening flights.txt :(\n";
            return;
        }

        savePreorder(root, file);

        file.close();
    }

    void loadFlights()
    {
        ifstream file("flights.txt");

        if (!file)
            return;

        Flight f;
        string line;

        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);

            ss >> f.FlightID
                >> f.Source
                >> f.Destination
                >> f.Airline
                >> f.DepartureTime
                >> f.ArrivalTime
                >> f.DurationHours
                >> f.TicketPrice
                >> f.Status
                >> f.DelayMinutes
                >> f.Comfort
                >> f.Safety
                >> f.Punctuality
                >> f.Medical;

            if (searchNode(f.FlightID) == nullptr)
                insertNode(f);
        }
        file.close();

    }

    void insertNode(Flight f)
    {
        Node* z = new Node(f);      //z: newly created node
        Node* y = nullptr;               //y: tracks the parent
        Node* x = root;                   //x: traverse the tree

        while (x != nullptr)
        {
            y = x;

            if (z->FlightID < x->FlightID)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->FlightID < y->FlightID)
            y->left = z;
        else
            y->right = z;
    }

    Node* searchNode(int id)
    {
        Node* x = root;

        while (x != nullptr && x->FlightID != id)
        {
            if (id < x->FlightID)
                x = x->left;
            else
                x = x->right;
        }
        return x;
    }

    Node* minimum(Node* x)
    {
        while (x->left != nullptr)
            x = x->left;

        return x;
    }

    void transplant(Node* u, Node* v)
    {
        if (u->p == nullptr)
            root = v;
        else if (u == u->p->left)
            u->p->left = v;
        else
            u->p->right = v;

        if (v != nullptr)
            v->p = u->p;
    }

    void deleteNode(int id)
    {
        Node* z = searchNode(id);

        if (z == nullptr)
        {
            cout << "Flight not found.\n";
            return;
        }

        if (z->left == nullptr)
            transplant(z, z->right);

        else if (z->right == nullptr)
            transplant(z, z->left);

        else
        {
            Node* y = minimum(z->right);

            if (y->p != z)
            {
                transplant(y, y->right);
                y->right = z->right;
                y->right->p = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->p = y;
        }

        delete z;
        saveFlights();

        cout << "Flight deleted successfully.\n";
    }

    void displayIDs(Node* x)
    {
        if (x == nullptr)
            return;

        displayIDs(x->left);
        cout << x->FlightID << " ";
        displayIDs(x->right);
    }

    void inorderDisplay(Node* x)
    {
        if (x == nullptr)
            return;

        inorderDisplay(x->left);
        displayFlight(x);
        inorderDisplay(x->right);
    }

public:

    FlightManagementSystem()
    {
        root = nullptr;
        loadFlights();
    }

    void AddFlight()
    {
        Flight f;

        cout << "\nEnter Flight ID: ";
        cin >> f.FlightID;

        if (searchNode(f.FlightID) != nullptr)
        {
            cout << "Flight ID already exists.\n";
            return;
        }

        cout << "Enter Source: ";
        cin >> f.Source;

        cout << "Enter Destination: ";
        cin >> f.Destination;

        cout << "Enter Airline: ";
        cin >> f.Airline;

        cout << "Enter Departure Time (HHMM): ";
        cin >> f.DepartureTime;

        if (!validTime(f.DepartureTime))
        {
            cout << "ERROR! Invalid time. Enter time between 0000 and 2359.\n";
            return;
        }

        cout << "Enter Duration in Hours: ";
        cin >> f.DurationHours;

        f.ArrivalTime = addMinutesToTime(f.DepartureTime, f.DurationHours * 60);

        cout << "Enter Ticket Price: ";
        cin >> f.TicketPrice;

        cout << "\nEnter Comfort Rating (1-5): ";
        cin >> f.Comfort;

        cout << "Enter Safety Rating (1-5): ";
        cin >> f.Safety;

        cout << "Enter Punctuality Rating (1-5): ";
        cin >> f.Punctuality;

        cout << "Enter Medical Assistance Rating (1-5): ";
        cin >> f.Medical;

        if (!validRating(f.Comfort) || !validRating(f.Safety) || !validRating(f.Punctuality) || !validRating(f.Medical))
        {
            cout << "Ratings must be between 1 and 5.\n";
            return;
        }

        insertNode(f);
        saveFlights();

        cout << "\nFlight added successfully :)\n";
    }

    void SearchFlight()
    {
        int id;

        cout << "\nEnter Flight ID to search: ";
        cin >> id;

        Node* x = searchNode(id);

        if (x == nullptr)
            cout << "Flight not found.\n";
        else
            displayFlight(x);
    }

    void UpdateFlightStatus()
    {
        int id;
        int choice;

        cout << "\nEnter Flight ID: ";
        cin >> id;

        Node* x = searchNode(id);

        if (x == nullptr)
        {
            cout << "Flight not found.\n";
            return;
        }

        cout << "\n1. Cancel Flight";
        cout << "\n2. Report Delay";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Flight has been cancelled and deleted from file.";
            deleteNode(id);
        }
        else if (choice == 2)
        {
            int delay;

            cout << "Enter Delay Minutes: ";
            cin >> delay;

            if (delay < 0)
            {
                cout << "Invalid delay minutes.\n";
                return;
            }

            int additionalDelay = delay - x->DelayMinutes;

            x->DepartureTime = addMinutesToTime(x->DepartureTime, additionalDelay);
            x->ArrivalTime = addMinutesToTime(x->ArrivalTime, additionalDelay);

            x->Status = "Delayed";
            x->DelayMinutes = delay;

            saveFlights();

            cout << "\nFlight delay updated successfully.\n";

            displayFlight(x);
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    void DisplayAllFlights()
    {
        if (root == nullptr)
        {
            cout << "\nNo flights available.\n";
            return;
        }

        cout << "\nFlight IDs in ascending order:\n";
        displayIDs(root);
        cout << endl;
    }

    void DisplayFlightDetails()
    {
        if (root == nullptr)
        {
            cout << "\nNo flights available.\n";
            return;
        }

        inorderDisplay(root);
    }

    void CalculateDuration()
    {
        int id;

        cout << "\nEnter Flight ID: ";
        cin >> id;

        Node* x = searchNode(id);

        if (x == nullptr)
        {
            cout << "Flight not found.\n";
            return;
        }

        int departure = x->DepartureTime;
        int arrival = x->ArrivalTime;

        int departureHour = departure / 100;
        int departureMinute = departure % 100;

        int arrivalHour = arrival / 100;
        int arrivalMinute = arrival % 100;

        int departureTotal = departureHour * 60 + departureMinute;
        int arrivalTotal = arrivalHour * 60 + arrivalMinute;

        if (arrivalTotal < departureTotal)
            arrivalTotal += 24 * 60;

        int difference = arrivalTotal - departureTotal;

        x->DurationHours = difference / 60.0;

        cout << "\nFlight Duration: " << x->DurationHours << " hours\n";

        saveFlights();
    }

    void FindYourPerfectFlight()
    {
        string source, destination;
        int comfort, safety, punctuality, medical;

        cout << "\n             FIND YOUR PERFECT FLIGHT \n";

        cout << "\nEnter your Source: ";
        cin >> source;

        cout << "Enter your Destination: ";
        cin >> destination;

        cout << "\nRate your preferences from 1 to 5.\n";
        cout << "1 = Least Important / Poor\n";
        cout << "5 = Most Important / Excellent\n";

        cout << "\nYour Comfort Preference (1-5): ";
        cin >> comfort;

        cout << "Your Safety Preference (1-5): ";
        cin >> safety;

        cout << "Your Punctuality Preference (1-5): ";
        cin >> punctuality;

        cout << "Your Medical Assistance Preference (1-5): ";
        cin >> medical;

        if (!validRating(comfort) || !validRating(safety) || !validRating(punctuality) || !validRating(medical))
        {
            cout << "\nInvalid rating. Enter values between 1 and 5.\n";
            return;
        }

        int total = countMatchingFlights(root, source, destination, comfort, safety, punctuality, medical);

        if (total == 0)
        {
            cout << "\nSorry! No flights match your preferences :(\n";
            return;
        }

        cout << "\n                     MATCHING FLIGHTS \n";

        displayMatchingFlights(root, source, destination, comfort, safety, punctuality, medical);

        cout << "\nTotal Matching Flights: " << total << endl;

        int id;

        cout << "\nEnter the Flight ID you want to select (0 to exit): ";
        cin >> id;

        if (id == 0)
        {
            cout << "Returning to main menu.\n";
            return;
        }

        Node* selected = searchNode(id);

        if (selected == nullptr || !flightMatch(selected, source, destination, comfort, safety, punctuality, medical))
        {
            cout << "\nInvalid selection. This flight is not in your matching results.\n";
            return;
        }

        cout << "\nYou selected your perfect flight:\n";
        cout << "\n Have a pleasant journey :)";
        displayFlight(selected);
    }
};

int main()
{
    FlightManagementSystem system;

    int choice;

    do
    {
        cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
        cout << "\n       FLIGHT MANAGEMENT SYSTEM";
        cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";

        cout << "\n1. Add a New Flight";
        cout << "\n2. Search Flight by its ID";
        cout << "\n3. Update Flight";
        cout << "\n4. Display All Flights";
        cout << "\n5. Calculate Flight Duration";
        cout << "\n6. Find Your Perfect Flight";
        cout << "\n0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            system.AddFlight();
            break;

        case 2:
            system.SearchFlight();
            break;

        case 3:
            system.UpdateFlightStatus();
            break;

        case 4:
            system.DisplayAllFlights();
            break;

        case 5:
            system.CalculateDuration();
            break;

        case 6:
            system.FindYourPerfectFlight();
            break;

        case 0:
            cout << "\nExiting Flight Management System.\n";
            break;

        default:
            cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}