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
    Node* heap[101];
    int heapSize;

    int calculatePriority(Node* f)
    {
        if (f->Status == "Emergency")
            return 300 + f->DelayMinutes;
        else if (f->Status == "Delayed")
            return 200 + f->DelayMinutes;
        else
            return 100;
    }

    bool higherPriority(Node* a, Node* b)
    {
        int scoreA = calculatePriority(a);
        int scoreB = calculatePriority(b);

        if (scoreA != scoreB)
            return scoreA > scoreB;
        if (a->DepartureTime != b->DepartureTime)
            return a->DepartureTime < b->DepartureTime;
        return a->FlightID < b->FlightID;
    }

    int parent(int i)
    {
        return i / 2;
    }
    int left(int i)
    {
        return 2 * i;
    }
    int right(int i)
    {
        return 2 * i + 1;
    }

    void exchange(Node*& a, Node*& b)
    {
        Node* temp = a;
        a = b;
        b = temp;
    }

    int searchHeap(int id)
    {
        for (int i = 1; i <= heapSize; i++)
            if (heap[i]->FlightID == id)
                return i;
        return -1;
    }

    void maxHeapify(int i)
    {
        int largest = i;
        int l = left(i);
        int r = right(i);

        if (l <= heapSize && higherPriority(heap[l], heap[largest]))
            largest = l;
        if (r <= heapSize && higherPriority(heap[r], heap[largest]))
            largest = r;

        if (largest != i)
        {
            exchange(heap[i], heap[largest]);
            maxHeapify(largest);
        }
    }

    void buildMaxHeap()
    {
        for (int i = heapSize / 2; i >= 1; i--)
            maxHeapify(i);
    }

    Node* heapMaximum()
    {
        if (heapSize == 0)
            return nullptr;

        return heap[1];
    }

    void heapIncreaseKey(int i, Node* key)
    {
        if (i < 1 || i > heapSize)
            return;

        if (higherPriority(heap[i], key))
            return;

        heap[i] = key;

        while (i > 1 && higherPriority(heap[i], heap[parent(i)]))
        {
            exchange(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    void maxHeapInsert(Node* key)
    {
        if (heapSize >= 100)
            return;

        heapSize++;
        heap[heapSize] = key;
        heapIncreaseKey(heapSize, key);
    }

    Node* heapExtractMax()
    {
        if (heapSize < 1)
            return nullptr;

        Node* maximum = heap[1];
        heap[1] = heap[heapSize];
        heapSize--;

        if (heapSize > 0)
            maxHeapify(1);

        return maximum;
    }

    void removeFromHeap(int id)
    {
        int i = searchHeap(id);

        if (i == -1)
            return;

        heap[i] = heap[heapSize];
        heapSize--;

        if (i <= heapSize)
            buildMaxHeap();
    }

    void savePriorityFlights()
    {
        ofstream file("priority_flights.txt");

        if (!file)
        {
            cout << "Error opening priority_flights.txt :(\n";
            return;
        }

        int originalSize = heapSize;

        while (heapSize > 1)
        {
            exchange(heap[1], heap[heapSize]);
            heapSize--;
            maxHeapify(1);
        }

        for (int i = originalSize; i >= 1; i--)
        {
            Node* f = heap[i];

            file << f->FlightID << "," << f->Source << "," << f->Destination << ","
                << f->Airline << "," << f->DepartureTime << "," << f->ArrivalTime << ","
                << f->DurationHours << "," << f->TicketPrice << "," << f->Status << ","
                << f->DelayMinutes << "," << calculatePriority(f) << "\n";
        }

        heapSize = originalSize;
        buildMaxHeap();
        file.close();
    }

    void loadPriorityFlights()
    {
        ifstream file("priority_flights.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line))
        {
            if (line.empty())
                continue;

            string fields[11];
            stringstream ss(line);

            for (int i = 0; i < 11; i++)
                getline(ss, fields[i], ',');

            int id, departure, arrival, price, delay, savedPriority;
            double duration;

            stringstream idStream(fields[0]);
            stringstream departureStream(fields[4]);
            stringstream arrivalStream(fields[5]);
            stringstream durationStream(fields[6]);
            stringstream priceStream(fields[7]);
            stringstream delayStream(fields[9]);
            stringstream priorityStream(fields[10]);

            if (!(idStream >> id) || !(departureStream >> departure) ||
                !(arrivalStream >> arrival) || !(durationStream >> duration) ||
                !(priceStream >> price) || !(delayStream >> delay) ||
                !(priorityStream >> savedPriority))
                continue;

            if (id <= 0 || departure < 0 || departure / 100 > 23 || departure % 100 > 59 ||
                arrival < 0 || arrival / 100 > 23 || arrival % 100 > 59 ||
                duration < 0 || price < 0 || delay < 0 || delay > 99)
                continue;

            if (fields[1].empty() || fields[2].empty() || fields[3].empty())
                continue;

            if (fields[8] != "Scheduled" && fields[8] != "Delayed" &&
                fields[8] != "Emergency")
                continue;

            if ((fields[8] == "Scheduled" && delay != 0) ||
                (fields[8] == "Delayed" && delay == 0))
                continue;

            Node* f = searchNode(id);

            if (f != nullptr && searchHeap(id) == -1 && heapSize < 100)
                maxHeapInsert(f);
        }

        file.close();
        buildMaxHeap();
    }

    void displayRunwayFlight(Node* f)
    {
        cout << "\nFlight ID: " << f->FlightID;
        cout << "\nDestination: " << f->Destination;
        cout << "\nAirline: " << f->Airline;
        cout << "\nDeparture Time: " << f->DepartureTime;
        cout << "\nStatus: " << f->Status;
        cout << "\nDelay Minutes: " << f->DelayMinutes;
        cout << "\nPriority Score: " << calculatePriority(f) << "\n";
    }

    //M1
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

    //M1
    bool sameText(string a, string b)
    {
        return toLower(a) == toLower(b);
    }

    //M1
    bool validRating(int rating)
    {
        return rating >= 1 && rating <= 5;
    }

    //M1
    bool validTime(int time)
    {
        int hours = time / 100;
        int minutes = time % 100;
        return (hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59);
    }

    //M1
    bool withinOne(int flightRating, int userRating)
    {
        return flightRating >= userRating - 1 && flightRating <= userRating + 1;
    }

    //M1
    bool flightMatch(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical)
    {
        if (x == nullptr)
            return false;
        return sameText(x->Source, source) && sameText(x->Destination, destination) &&
            withinOne(x->Comfort, comfort) && withinOne(x->Safety, safety) &&
            withinOne(x->Punctuality, punctuality) && withinOne(x->Medical, medical);
    }

    //M1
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

    //M1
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

    //M1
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

    //M1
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

    //M1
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

    //M1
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

    //M1
    void loadFlights()
    {
        ifstream file("flights.txt");

        if (!file)
            return;

        Flight f;
        string line;

        while (getline(file, line))
        {
            if (!line.empty())
            {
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
        }
        file.close();

    }

    //M1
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

    //M1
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

    //M1
    Node* minimum(Node* x)
    {
        while (x->left != nullptr)
            x = x->left;

        return x;
    }

    //M1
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

        removeFromHeap(id);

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
        savePriorityFlights();

        cout << "Flight deleted successfully.\n";
    }

    //M1
    void displayIDs(Node* x)
    {
        if (x == nullptr)
            return;

        displayIDs(x->left);
        cout << x->FlightID << " ";
        displayIDs(x->right);
    }

    //M1
    void inorderDisplay(Node* x)
    {
        if (x == nullptr)
            return;

        inorderDisplay(x->left);
        displayFlight(x);
        inorderDisplay(x->right);
    }

public:

    void RegisterForRunway()
    {
        if (heapSize >= 100)
        {
            cout << "\nDeparture queue is full.\n";
            return;
        }

        int id;
        cout << "\nEnter an existing Flight ID to register for departure: ";
        cin >> id;
        Node* f = searchNode(id);

        if (f == nullptr)
        {
            cout << "\nFlight not found in the Flight Management System. Add it to the database first.\n";
            return;
        }
        if (searchHeap(id) != -1)
        {
            cout << "\nThis Flight ID is already waiting in the departure queue.\n";
            return;
        }
        if (f->Status == "Cancelled")
        {
            cout << "\nCancelled flights cannot be registered.\n";
            return;
        }
        if (f->DelayMinutes < 0 || f->DelayMinutes > 99 ||
            (f->Status == "Scheduled" && f->DelayMinutes != 0) ||
            (f->Status == "Delayed" && f->DelayMinutes == 0) ||
            (f->Status != "Scheduled" && f->Status != "Delayed"))
        {
            cout << "\nOnly Scheduled or Delayed flights with valid delay minutes can be registered.\n";
            return;
        }

        maxHeapInsert(f);
        savePriorityFlights();
        cout << "\nFlight registered successfully:)\nPriority Score: " << calculatePriority(f) << "\n";
    }

    void ViewNextFlight()
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights are waiting in the queue.\n";
            return;
        }
        cout << "\nNext Flight for Takeoff:";
        displayRunwayFlight(heapMaximum());
    }

    void ClearFlightForTakeoff()
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights are waiting in the queue.\n";
            return;
        }
        Node* cleared = heapExtractMax();

        cout << "\nFlight cleared for takeoff:";
        displayRunwayFlight(cleared);
        savePriorityFlights();
    }

    void DeclareRunwayEmergency()
    {
        int id;
        cout << "\nEnter Flight ID: ";
        cin >> id;
        Node* f = searchNode(id);
        int i = searchHeap(id);
        if (f == nullptr || i == -1)
        {
            cout << "\nFlight not found in the departure queue :(\n";
            return;
        }
        if (f->Status == "Emergency")
        {
            cout << "\nThis flight is already an Emergency.\n";
            return;
        }
        f->Status = "Emergency";
        buildMaxHeap();
        saveFlights();
        savePriorityFlights();
        cout << "\nFlight declared as Emergency successfully.\n";
    }

    void ReportRunwayDelay()
    {
        int id, additionalDelay;
        cout << "\nEnter Flight ID: ";
        cin >> id;
        Node* f = searchNode(id);
        int i = searchHeap(id);
        if (f == nullptr || i == -1)
        {
            cout << "\nFlight not found in the departure queue.\n";
            return;
        }
        cout << "Enter additional delay minutes (at least 1): ";
        cin >> additionalDelay;
        if (additionalDelay < 1)
        {
            cout << "\nDelay must be at least 1 minute.\n";
            return;
        }
        if (f->DelayMinutes + additionalDelay > 99)
        {
            cout << "\nTotal delay cannot exceed 99 minutes.\n";
            return;
        }

        f->DepartureTime = addMinutesToTime(f->DepartureTime, additionalDelay);
        f->ArrivalTime = addMinutesToTime(f->ArrivalTime, additionalDelay);
        f->DelayMinutes += additionalDelay;
        if (f->Status != "Emergency")
            f->Status = "Delayed";

        buildMaxHeap();
        saveFlights();
        savePriorityFlights();
        cout << "\nFlight delay updated successfully :)\n New Priority Score: " << calculatePriority(f) << "\n";
    }

    void DisplayDepartureBoard()
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights are waiting in the queue.\n";
            return;
        }

        int originalSize = heapSize;

        while (heapSize > 1)
        {
            exchange(heap[1], heap[heapSize]);
            heapSize--;
            maxHeapify(1);
        }

        cout << "\n~~~~~~~~~~~~ DEPARTURE BOARD ~~~~~~~~~~~~\n";

        for (int i = originalSize; i >= 1; i--)
            displayRunwayFlight(heap[i]);

        heapSize = originalSize;
        buildMaxHeap();

        cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    }

    void RunwayMenu()
    {
        int choice;
        do
        {
            cout << "\n~~~~~~~~~~~~~~~~ RUNWAY COMMAND ~~~~~~~~~~~~~~~~\n";
            cout << "1. Register Flight for Departure\n";
            cout << "2. View Next Flight\n";
            cout << "3. Clear Flight for Takeoff\n";
            cout << "4. Declare Emergency\n";
            cout << "5. Report Flight Delay\n";
            cout << "6. Display Departure Board\n";
            cout << "0. Return to Main Menu\n";
            cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "Enter your choice: ";
            cin >> choice;
            switch (choice)
            {
            case 1: RegisterForRunway();
                break;
            case 2: ViewNextFlight();
                break;
            case 3: ClearFlightForTakeoff();
                break;
            case 4: DeclareRunwayEmergency();
                break;
            case 5: ReportRunwayDelay();
                break;
            case 6: DisplayDepartureBoard();
                break;
            case 0: savePriorityFlights();
                saveFlights();
                break;
            default:
                cout << "\nInvalid choice. Try again.\n";
            }
        } while (choice != 0);
    }

    FlightManagementSystem()
    {
        root = nullptr;
        heapSize = 0;
        loadFlights();
        loadPriorityFlights();
    }

    //M1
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

        cout << "\nCalculated Arrival Time: " << f.ArrivalTime << endl;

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

    //M1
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

            if (delay < 0 || delay > 99)
            {
                cout << "Delay minutes must be between 0 and 99.\n";
                return;
            }

            bool isWaiting = (searchHeap(id) != -1);

            if (isWaiting && delay <= x->DelayMinutes)
            {
                cout << "A waiting flight's delay must increase.\n";
                return;
            }

            int additionalDelay = delay - x->DelayMinutes;

            x->DepartureTime = addMinutesToTime(x->DepartureTime, additionalDelay);
            x->ArrivalTime = addMinutesToTime(x->ArrivalTime, additionalDelay);

            if (!isWaiting || x->Status != "Emergency")
                x->Status = "Delayed";
            x->DelayMinutes = delay;

            if (isWaiting)
            {
                buildMaxHeap();
                savePriorityFlights();
            }

            saveFlights();

            cout << "\nFlight delay updated successfully.\n";

            displayFlight(x);
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    //M1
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

    //M1
    void DisplayFlightDetails()
    {
        if (root == nullptr)
        {
            cout << "\nNo flights available.\n";
            return;
        }

        inorderDisplay(root);
    }

    //M1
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

    //M1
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
        cout << "\n7. Runway Command";
        cout << "\n0. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: system.AddFlight();
            break;
        case 2: system.SearchFlight();
            break;
        case 3: system.UpdateFlightStatus();
            break;
        case 4: system.DisplayAllFlights();
            break;
        case 5: system.CalculateDuration();
            break;
        case 6: system.FindYourPerfectFlight();
            break;
        case 7: system.RunwayMenu();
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