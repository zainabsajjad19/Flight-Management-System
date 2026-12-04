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


// ======================= PHASE 3: AIRPORT GRAPH =======================
// This class stores the airport network separately from the BST and Max-Heap.
// Each airport is represented by an integer index, and each linked-list edge
// stores the Flight ID and the index of the destination airport.
// The graph is rebuilt from the current Max-Heap, so only available flights
// are represented as edges.
// ======================================================================
class AirportGraph
{
private:
    // One edge represents one available flight from an airport to another.
    struct Edge
    {
        int FlightID;
        int destination;
        Edge* next;
    };

    // airports[index] stores an airport name.
    // adjacency[index] points to the linked list of its outgoing flights.
    // A fixed array is used instead of STL containers.
    string airports[100];
    Edge* adjacency[100];
    int airportCount;

    // Finds a flight in the BST using its unique Flight ID.
    // The graph stores IDs only; full flight details remain in the BST.
    Node* searchTree(Node* root, int id) const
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

    // Returns the integer index of an airport, or -1 if it is not in the graph.
    int airportIndex(string name) const
    {
        if (airportCount < 0 || airportCount > 100)
            return -1;

        for (int i = 0; i < 100 && i < airportCount; i++)
            if (airports[i] == name)
                return i;
        return -1;
    }

    // Reuses an existing airport index. If the airport is new, it creates
    // a vertex and initializes its outgoing adjacency list.
    int addAirport(string name)
    {
        int index = airportIndex(name);
        if (index != -1)
            return index;
        if (airportCount < 0 || airportCount >= 100)
            return -1;
        airports[airportCount] = name;
        adjacency[airportCount] = nullptr;
        airportCount++;
        return airportCount - 1;
    }

    // Adds every airport recorded in the BST as a graph vertex. This keeps an
    // airport known even when all of its flights have been cleared from the heap.
    // The graph's edges are still created only from flights currently in the heap.
    void addAirportsFromTree(Node* x)
    {
        if (x == nullptr)
            return;

        addAirportsFromTree(x->left);
        addAirport(x->Source);
        addAirport(x->Destination);
        addAirportsFromTree(x->right);
    }

    // Inserts an edge into the source airport list in ascending Flight ID order.
    // Separate flights between the same airports remain separate edges.
    void addEdge(int source, int destination, int id)
    {
        if (source < 0 || source >= airportCount || source >= 100 ||
            destination < 0 || destination >= airportCount || destination >= 100)
            return;

        Edge* fresh = new Edge;
        fresh->FlightID = id;
        fresh->destination = destination;
        fresh->next = nullptr;

        Edge* previous = nullptr;
        Edge* current = adjacency[source];
        while (current != nullptr && current->FlightID < id)
        {
            previous = current;
            current = current->next;
        }

        if (previous == nullptr)
        {
            fresh->next = adjacency[source];
            adjacency[source] = fresh;
        }
        else
        {
            fresh->next = current;
            previous->next = fresh;
        }
    }

    // Prints a route using the airport and flight arrays prepared by DFS.
    // There are legs + 1 airports and exactly legs Flight IDs in a route.
    void printRoute(int pathAirports[], int pathFlights[], int legs, int fare) const
    {
        cout << "Airports: ";
        for (int i = 0; i <= legs; i++)
        {
            if (pathAirports[i] >= 0 && pathAirports[i] < airportCount && pathAirports[i] < 100)
                cout << airports[pathAirports[i]];
            else
                cout << "Unknown";
            if (i < legs)
                cout << " -> ";
        }
        cout << "\nFlight IDs: ";
        for (int i = 0; i < legs; i++)
        {
            cout << pathFlights[i];
            if (i < legs - 1)
                cout << " -> ";
        }
        cout << "\nLegs: " << legs;
        cout << "\nTotal Fare: PKR " << fare << "\n";
    }

    // First DFS pass: explores every valid route (up to four legs) and
    // records the smallest total fare. The visited array prevents cycles.
    void findLowestDFS(int current, int destination, int legs, int fare,
        bool visited[], int pathFlights[], int& lowestFare, int& found, Node* root) const
    {
        if (current == destination)
        {
            if (found == 0 || fare < lowestFare)
                lowestFare = fare;
            found++;
            return;
        }
        if (legs == 4)
            return;

        Edge* edge = adjacency[current];
        while (edge != nullptr)
        {
            int next = edge->destination;
            if (next >= 0 && next < airportCount && next < 100 && !visited[next])
            {
                Node* flight = searchTree(root, edge->FlightID);
                if (flight != nullptr)
                {
                    visited[next] = true;
                    pathFlights[legs] = edge->FlightID;
                    findLowestDFS(next, destination, legs + 1,
                        fare + flight->TicketPrice, visited, pathFlights,
                        lowestFare, found, root);
                    visited[next] = false;
                }
            }
            edge = edge->next;
        }
    }

    // Second DFS pass: prints every valid route. A route is marked when its
    // fare equals the minimum found during the first DFS pass.
    void displayAllDFS(int current, int destination, int legs, int fare,
        bool visited[], int pathAirports[], int pathFlights[], int lowestFare,
        int& found, Node* root) const
    {
        if (current == destination)
        {
            cout << "\nRoute " << found << ":\n";
            printRoute(pathAirports, pathFlights, legs, fare);
            if (fare == lowestFare)
                cout << "*** LOWEST-FARE ROUTE ***\n";
            found++;
            return;
        }
        if (legs == 4)
            return;

        Edge* edge = adjacency[current];
        while (edge != nullptr)
        {
            int next = edge->destination;
            if (next >= 0 && next < airportCount && next < 100 && !visited[next])
            {
                Node* flight = searchTree(root, edge->FlightID);
                if (flight != nullptr)
                {
                    visited[next] = true;
                    pathAirports[legs + 1] = next;
                    pathFlights[legs] = edge->FlightID;
                    displayAllDFS(next, destination, legs + 1,
                        fare + flight->TicketPrice, visited, pathAirports,
                        pathFlights, lowestFare, found, root);
                    visited[next] = false;
                }
            }
            edge = edge->next;
        }
    }

public:
    // Starts with an empty graph and initializes every adjacency-list head.
    AirportGraph()
    {
        airportCount = 0;
        for (int i = 0; i < 100; i++)
            adjacency[i] = nullptr;
    }

    // Releases all dynamically allocated edge nodes when the graph is destroyed.
    ~AirportGraph()
    {
        clear();
    }

    // Deletes every edge and resets the graph. Airport names are also
    // discarded because the graph will be reconstructed from the heap.
    void clear()
    {
        for (int i = 0; i < airportCount; i++)
        {
            Edge* current = adjacency[i];
            while (current != nullptr)
            {
                Edge* temp = current;
                current = current->next;
                delete temp;
            }
            adjacency[i] = nullptr;
        }
        airportCount = 0;
    }

    // Builds the graph using all airports in the BST and only available flights
    // in the current Max-Heap. This means a cleared flight has no graph edge,
    // but its airports remain known. Invalid heap IDs are reported and skipped.
    void build(Node* heap[], int heapSize, Node* root)
    {
        clear();
        addAirportsFromTree(root);

        int skipped = 0;
        int edgeCount = 0;
        for (int i = 1; i <= heapSize; i++)
        {
            if (heap[i] == nullptr)
            {
                skipped++;
                continue;
            }

            Node* flight = searchTree(root, heap[i]->FlightID);
            if (flight == nullptr)
            {
                cout << "Skipped heap Flight ID " << heap[i]->FlightID
                    << " because it is not in the BST.\n";
                skipped++;
                continue;
            }

            int source = addAirport(flight->Source);
            int destination = addAirport(flight->Destination);
            if (source != -1 && destination != -1)
            {
                addEdge(source, destination, flight->FlightID);
                edgeCount++;
            }
        }
        cout << "Airport graph rebuilt. Edges: " << edgeCount
            << ", skipped heap entries: " << skipped << "\n";
    }

    // Displays every known airport and all of its outgoing edges.
    // Each adjacency list is already sorted by Flight ID.
    void displayNetwork() const
    {
        if (airportCount == 0)
        {
            cout << "\nThe airport network is empty.\n";
            return;
        }
        cout << "\n========== AIRPORT NETWORK ==========\n";
        for (int i = 0; i < airportCount; i++)
        {
            cout << "\n" << airports[i] << ": ";
            Edge* edge = adjacency[i];
            if (edge == nullptr)
                cout << "No outgoing flights";
            while (edge != nullptr)
            {
                cout << "Flight " << edge->FlightID << " -> ";
                if (edge->destination >= 0 && edge->destination < airportCount && edge->destination < 100)
                    cout << airports[edge->destination];
                else
                    cout << "Unknown airport";
                if (edge->next != nullptr)
                    cout << ", ";
                edge = edge->next;
            }
            cout << "\n";
        }
        cout << "=====================================\n";
    }

    // BFS traversal that lists all airports reachable from the selected source.
    // The array queue follows FIFO order, and visited prevents revisiting vertices.
    void reachableAirports(string sourceName) const
    {
        int source = airportIndex(sourceName);
        if (source == -1)
        {
            cout << "\nAirport not found.\n";
            return;
        }

        bool visited[100] = { false };
        int queue[100] = { 0 };
        int front = 0, rear = 0;
        visited[source] = true;
        queue[rear++] = source;

        cout << "\nAirports reachable from " << sourceName << ":\n";
        bool any = false;
        while (front < rear)
        {
            int u = queue[front++];
            Edge* edge = adjacency[u];
            while (edge != nullptr)
            {
                int v = edge->destination;
                if (v >= 0 && v < airportCount && v < 100 && !visited[v])
                {
                    visited[v] = true;
                    queue[rear++] = v;
                    if (v != source)
                    {
                        cout << airports[v] << "\n";
                        any = true;
                    }
                }
                edge = edge->next;
            }
        }
        if (!any)
            cout << "No other airports are reachable.\n";
    }

    // BFS finds a route with the minimum number of legs because it visits
    // vertices in increasing distance from the source. parent[] stores the
    // previous airport, d[] stores the number of legs, and parentFlight[]
    // stores the Flight ID used to reach each airport. The route is printed
    // iteratively by following parent links backwards, then reversing the order.
    void fewestLegRoute(string sourceName, string destinationName, Node* root) const
    {
        int source = airportIndex(sourceName);
        int destination = airportIndex(destinationName);
        if (source == -1 || destination == -1)
        {
            cout << "\nAirport not found.\n";
            return;
        }

        int parent[100] = { -1 };
        int d[100] = { -1 };
        int parentFlight[100] = { -1 };
        int queue[100] = { 0 };
        for (int i = 0; i < 100; i++)
        {
            parent[i] = -1;
            d[i] = -1;
            parentFlight[i] = -1;
        }

        int front = 0, rear = 0;
        queue[rear++] = source;
        d[source] = 0;

        while (front < rear)
        {
            int u = queue[front++];
            Edge* edge = adjacency[u];
            while (edge != nullptr)
            {
                int v = edge->destination;
                if (v >= 0 && v < airportCount && v < 100 && d[v] == -1)
                {
                    d[v] = d[u] + 1;
                    parent[v] = u;
                    parentFlight[v] = edge->FlightID;
                    queue[rear++] = v;
                }
                edge = edge->next;
            }
        }

        if (d[destination] == -1)
        {
            cout << "\nNo route exists from " << sourceName << " to "
                << destinationName << ".\n";
            return;
        }

        int reverseAirports[100] = { 0 };
        int reverseFlights[100] = { 0 };
        int count = 0;
        int current = destination;
        bool validPath = true;

        while (current != source)
        {
            if (current < 0 || current >= airportCount || current >= 100 ||
                count >= 99 || parent[current] < 0 || parent[current] >= airportCount ||
                parentFlight[current] < 0)
            {
                validPath = false;
                break;
            }

            reverseAirports[count] = current;
            reverseFlights[count] = parentFlight[current];
            current = parent[current];
            count++;
        }

        if (!validPath || count >= 100)
        {
            cout << "\nUnable to reconstruct the route safely.\n";
            return;
        }
        reverseAirports[count] = source;

        cout << "\nFewest-leg route:\nAirports: ";
        for (int i = count; i >= 0; i--)
        {
            if (reverseAirports[i] >= 0 && reverseAirports[i] < airportCount && reverseAirports[i] < 100)
                cout << airports[reverseAirports[i]];
            else
            {
                cout << "\nUnable to display the route safely.\n";
                return;
            }
            if (i > 0)
                cout << " -> ";
        }
        cout << "\nFlight IDs: ";
        int totalFare = 0;
        for (int i = count - 1; i >= 0; i--)
        {
            cout << reverseFlights[i];
            Node* flight = searchTree(root, reverseFlights[i]);
            if (flight != nullptr)
                totalFare += flight->TicketPrice;
            if (i > 0)
                cout << " -> ";
        }
        cout << "\nNumber of legs: " << d[destination];
        cout << "\nTotal Fare: PKR " << totalFare << "\n";
    }

    // Finds and displays all simple routes from source to destination.
    // DFS is limited to four legs and visited[] prevents an airport from
    // appearing twice in the same route. A first pass finds the lowest fare;
    // a second pass displays the routes and marks the cheapest one.
    void allRoutes(string sourceName, string destinationName, Node* root) const
    {
        int source = airportIndex(sourceName);
        int destination = airportIndex(destinationName);
        if (source == -1 || destination == -1)
        {
            cout << "\nAirport not found.\n";
            return;
        }

        bool visited[100] = { false };
        int pathAirports[5];
        int pathFlights[4];
        int lowestFare = 0;
        int totalRoutes = 0;
        visited[source] = true;
        findLowestDFS(source, destination, 0, 0, visited, pathFlights,
            lowestFare, totalRoutes, root);

        if (totalRoutes == 0)
        {
            cout << "\nNo route exists from " << sourceName << " to "
                << destinationName << " (maximum four legs).\n";
            return;
        }

        for (int i = 0; i < 100; i++)
            visited[i] = false;
        visited[source] = true;
        pathAirports[0] = source;
        int displayed = 1;
        cout << "\nAll routes from " << sourceName << " to "
            << destinationName << ":\n";
        displayAllDFS(source, destination, 0, 0, visited, pathAirports,
            pathFlights, lowestFare, displayed, root);
        cout << "\nTotal routes: " << totalRoutes;
        cout << "\nLowest total fare: PKR " << lowestFare << "\n";
    }
};


class FlightManagementSystem
{
private:

    Node* root;
    Node* heap[101];
    int heapSize;
    AirportGraph graph;

    // Recreates the Phase 3 graph from the current heap and BST.
    // Call this after any operation that changes which flights are available.
    void rebuildGraph()
    {
        graph.build(heap, heapSize, root);
    }

    //M3
    int calculatePriority(Node* f) const
    {
        if (f->Status == "Emergency")
            return 300 + f->DelayMinutes;
        else if (f->Status == "Delayed")
            return 200 + f->DelayMinutes;
        else
            return 100;
    }

    //M3
    bool higherPriority(Node* a, Node* b) const
    {
        int scoreA = calculatePriority(a);
        int scoreB = calculatePriority(b);

        if (scoreA != scoreB)
            return scoreA > scoreB;
        if (a->DepartureTime != b->DepartureTime)
            return a->DepartureTime < b->DepartureTime;
        return a->FlightID < b->FlightID;
    }

    //M3
    int parent(int i) const
    {
        return i / 2;
    }
    //M3
    int left(int i) const
    {
        return 2 * i;
    }
    //M3
    int right(int i) const
    {
        return 2 * i + 1;
    }

    //M3
    void exchange(Node*& a, Node*& b)
    {
        Node* temp = a;
        a = b;
        b = temp;
    }

    //M3
    int searchHeap(int id) const
    {
        for (int i = 1; i <= heapSize; i++)
            if (heap[i]->FlightID == id)
                return i;
        return -1;
    }

    //M3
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

    //M3
    void buildMaxHeap()
    {
        for (int i = heapSize / 2; i >= 1; i--)
            maxHeapify(i);
    }

    //M3
    Node* heapMaximum() const
    {
        if (heapSize == 0)
            return nullptr;

        return heap[1];
    }

    //M3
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

    //M3
    void maxHeapInsert(Node* key)
    {
        if (heapSize >= 100)
            return;

        heapSize++;
        heap[heapSize] = key;
        heapIncreaseKey(heapSize, key);
    }

    //M3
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

    //M3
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

    //M3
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

    //M3
    void loadPriorityFlights()
    {
        ifstream file("priority_flights.txt");
        string line;

        while (getline(file, line))
        {
            string fields[11];
            stringstream ss(line);

            for (int i = 0; i < 11; i++)
                getline(ss, fields[i], ',');

            int id = 0;
            int departure = 0;
            int arrival = 0;
            int price = 0;
            int delay = 0;
            double duration = 0.0;

            stringstream idStream(fields[0]);
            stringstream departureStream(fields[4]);
            stringstream arrivalStream(fields[5]);
            stringstream durationStream(fields[6]);
            stringstream priceStream(fields[7]);
            stringstream delayStream(fields[9]);

            if (!(idStream >> id) || !(departureStream >> departure) ||
                !(arrivalStream >> arrival) || !(durationStream >> duration) ||
                !(priceStream >> price) || !(delayStream >> delay) ||
                fields[1].empty() || fields[2].empty() || fields[3].empty() ||
                fields[8].empty())
            {
                cout << "Skipped an invalid entry in priority_flights.txt.\n";
                continue;
            }

            Node* f = searchNode(id);

            if (f == nullptr)
            {
                cout << "Skipped heap entry with Flight ID " << id
                    << " because it is not in the BST.\n";
            }
            else if (searchHeap(id) == -1 && heapSize < 100)
            {
                f->Source = fields[1];
                f->Destination = fields[2];
                f->Airline = fields[3];
                f->DepartureTime = departure;
                f->ArrivalTime = arrival;
                f->DurationHours = duration;
                f->TicketPrice = price;
                f->Status = fields[8];
                f->DelayMinutes = delay;

                maxHeapInsert(f);
            }
        }

        file.close();
        buildMaxHeap();
    }

    //M3
    void printTime(int time) const
    {
        int hours = time / 100;
        int minutes = time % 100;
        if (hours < 10)
            cout << "0";
        cout << hours << ":";
        if (minutes < 10)
            cout << "0";
        cout << minutes;
    }

    //M3
    void displayRunwayFlight(Node* f) const
    {
        cout << "\nFlight ID: " << f->FlightID;
        cout << "\nDestination: " << f->Destination;
        cout << "\nAirline: " << f->Airline;
        cout << "\nDeparture Time: ";
        printTime(f->DepartureTime);
        cout << "\nStatus: " << f->Status;
        cout << "\nDelay Minutes: " << f->DelayMinutes;
        cout << "\nPriority Score: " << calculatePriority(f) << "\n";
    }

    //M1
    string toLower(string text) const
    {
        for (string::size_type i = 0; i < text.length(); i++)
        {
            if (text[i] >= 'A' && text[i] <= 'Z')
            {
                text[i] = text[i] + 32;
            }
        }
        return text;
    }

    //M1
    bool sameText(string a, string b) const
    {
        return toLower(a) == toLower(b);
    }

    //M1
    bool validRating(int rating) const
    {
        return rating >= 1 && rating <= 5;
    }

    //M1
    bool validTime(int time) const
    {
        int hours = time / 100;
        int minutes = time % 100;
        return (hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59);
    }

    //M1
    bool withinOne(int flightRating, int userRating) const
    {
        return flightRating >= userRating - 1 && flightRating <= userRating + 1;
    }

    //M1
    bool flightMatch(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical) const
    {
        if (x == nullptr)
            return false;
        return sameText(x->Source, source) && sameText(x->Destination, destination) &&
            withinOne(x->Comfort, comfort) && withinOne(x->Safety, safety) &&
            withinOne(x->Punctuality, punctuality) && withinOne(x->Medical, medical);
    }

    //M1
    int countMatchingFlights(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical) const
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
    void displayMatchingFlights(Node* x, string source, string destination, int comfort, int safety, int punctuality, int medical) const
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
    void displayFlight(Node* x) const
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

        string line;

        while (getline(file, line))
        {
            if (!line.empty())
            {
                Flight f;
                stringstream ss(line);

                if (!(ss >> f.FlightID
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
                    >> f.Medical))
                {
                    cout << "Skipped an invalid entry in flights.txt.\n";
                    continue;
                }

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
    Node* searchNode(int id) const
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
    Node* minimum(Node* x) const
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

    //M1+M2+M3
    void deleteNode(int id)
    {
        Node* z = searchNode(id);

        if (z == nullptr)
        {
            cout << "Flight not found.\n";
            return;
        }

        // Phase 3 integration: deleting a BST flight also removes it from
        // the heap. Rebuilding below consequently removes its graph edge too.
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
        rebuildGraph();
        saveFlights();
        savePriorityFlights();

        cout << "Flight deleted successfully.\n";
    }

    //M1
    void displayIDs(Node* x) const
    {
        if (x == nullptr)
            return;

        displayIDs(x->left);
        cout << x->FlightID << " ";
        displayIDs(x->right);
    }

    //M1
    void inorderDisplay(Node* x) const
    {
        if (x == nullptr)
            return;

        inorderDisplay(x->left);
        displayFlight(x);
        inorderDisplay(x->right);
    }

public:

    //M2+M3
    void RegisterForRunway()
    {
        if (heapSize >= 100)
        {
            cout << "\nDeparture queue is full.\n";
            return;
        }

        int id = 0;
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

        // Phase 3 integration: a successfully registered heap flight becomes
        // an available directed edge in the airport graph.
        maxHeapInsert(f);
        rebuildGraph();
        savePriorityFlights();
        cout << "\nFlight registered successfully:)\nPriority Score: " << calculatePriority(f) << "\n";
    }

    //M2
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

    //M2
    void ClearFlightForTakeoff()
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights are waiting in the queue.\n";
            return;
        }
        // Phase 3 integration: clearing removes the flight from the heap.
        // Its BST record remains, but rebuilding removes its graph edge.
        Node* cleared = heapExtractMax();
        rebuildGraph();

        cout << "\nFlight cleared for takeoff:";
        displayRunwayFlight(cleared);
        savePriorityFlights();
    }

    //M3
    // Removes a particular flight from the waiting queue by its Flight ID.
    // This supports the Phase 3 test cases that require clearing specified IDs.
    // The normal ClearFlightForTakeoff operation above still uses HEAP-EXTRACT-MAX.
    void ClearFlightByID()
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights are waiting in the queue.\n";
            return;
        }

        int id = 0;
        cout << "\nEnter Flight ID to clear from the departure queue: ";
        cin >> id;

        int index = searchHeap(id);
        if (index == -1)
        {
            cout << "\nFlight is not waiting in the departure queue.\n";
            return;
        }

        Node* cleared = heap[index];
        removeFromHeap(id);
        rebuildGraph();
        savePriorityFlights();

        cout << "\nFlight cleared from the departure queue:";
        displayRunwayFlight(cleared);
        cout << "\nThe flight record remains in the BST.\n";
    }

    //M2
    void DeclareRunwayEmergency()
    {
        int id = 0;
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

    //M2
    void ReportRunwayDelay()
    {
        int id = 0, additionalDelay = 0;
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

    //M2
    void DisplayDepartureBoard()
    {
        if (heapSize == 0)
        {
            cout << "\nNo flights are waiting in the queue.\n";
            return;
        }

        int originalSize = heapSize;

        // Temporarily sort the heap, display it, and rebuild the queue.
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
        int choice = 0;
        do
        {
            cout << "\n~~~~~~~~~~~~~~~~ RUNWAY COMMAND ~~~~~~~~~~~~~~~~\n";
            cout << "1. Register Flight for Departure\n";
            cout << "2. View Next Flight\n";
            cout << "3. Clear Flight for Takeoff\n";
            cout << "4. Declare Emergency\n";
            cout << "5. Report Flight Delay\n";
            cout << "6. Display Departure Board\n";
            cout << "7. Clear a Specific Flight by ID (Phase 3)\n";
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
            case 7: ClearFlightByID();
                break;
            case 0: savePriorityFlights();
                saveFlights();
                break;
            default:
                cout << "\nInvalid choice. Try again.\n";
            }
        } while (choice != 0);
    }


    // Menu for the four Phase 3 graph operations.
    void GraphMenu()
    {
        int choice = 0;
        string source, destination;
        do
        {
            cout << "\n~~~~~~~~~~~~ AIRPORT NETWORK ~~~~~~~~~~~~\n";
            cout << "1. Display Network Graph\n";
            cout << "2. Reachable Airports (BFS)\n";
            cout << "3. Fewest-Leg Route (BFS)\n";
            cout << "4. All Routes (DFS)\n";
            cout << "0. Return to Main Menu\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                graph.displayNetwork();
                break;
            case 2:
                cout << "Enter source airport: ";
                cin >> source;
                graph.reachableAirports(source);
                break;
            case 3:
                cout << "Enter source airport: ";
                cin >> source;
                cout << "Enter destination airport: ";
                cin >> destination;
                graph.fewestLegRoute(source, destination, root);
                break;
            case 4:
                cout << "Enter source airport: ";
                cin >> source;
                cout << "Enter destination airport: ";
                cin >> destination;
                graph.allRoutes(source, destination, root);
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 0);
    }

    FlightManagementSystem()
    {
        root = nullptr;
        heapSize = 0;
        // Startup order is important: load the master BST first, then load
        // only valid heap entries, and finally construct the graph from the heap.
        loadFlights();
        loadPriorityFlights();
        rebuildGraph();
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

        f.ArrivalTime = addMinutesToTime(f.DepartureTime, static_cast<int>(f.DurationHours * 60));

        cout << "\nCalculated Arrival Time: ";
        printTime(f.ArrivalTime);
        cout << endl;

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
        int id = 0;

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
        int id = 0;
        int choice = 0;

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
            int delay = 0;

            cout << "Enter Delay Minutes: ";
            cin >> delay;

            if (delay < 0)
            {
                cout << "Invalid delay minutes.\n";
                return;
            }

            bool isWaiting = (searchHeap(id) != -1);

            if (isWaiting && (delay > 99 || delay <= x->DelayMinutes))
            {
                cout << "A waiting flight's delay must increase and cannot exceed 99 minutes.\n";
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
        int id = 0;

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
        int comfort = 0, safety = 0, punctuality = 0, medical = 0;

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

        int id = 0;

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
    int choice = 0;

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
        cout << "\n8. Airport Network and Route Finder";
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
        case 8: system.GraphMenu();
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