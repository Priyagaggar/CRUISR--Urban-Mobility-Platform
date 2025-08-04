#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <climits>
#include <ctime>
#include <bits/stdc++.h>
#include <vector> // Add vector include if not already present
#include <tuple>  // Add tuple include

using namespace std;

vector<string> areas(10);
int Adj[10][10];
class Graph
{
    int V;
    int adj[10][10];

public:
    Graph(int n);
    void addEdge(int u, int v, int w);
    int shortestPath(int s, int d);
    void floyd_warshall(int adj[10][10]);
    int minDistance(int dist[], bool sptSet[])
    {

        // Initialize min value
        int min = INT_MAX;
        int min_index;

        for (int v = 0; v < V; v++)
            if (sptSet[v] == false && dist[v] <= min)
                min = dist[v], min_index = v;

        return min_index;
    }
};

Graph::Graph(int n)
{
    V = n;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            adj[i][j] = 0;
        }
    }
}

void Graph::addEdge(int u, int v, int w)
{
    adj[u][v] = w;
    adj[v][u] = w;
}

int Graph::shortestPath(int src, int dest)
{
    int dist[V];

    bool sptSet[V];
    for (int i = 0; i < V; i++)
    {
        dist[i] = INT_MAX;
        sptSet[i] = false;
    }

    // Distance of source vertex from itself is always 0
    dist[src] = 0;

    // Find shortest path for all vertices
    for (int count = 0; count < V - 1; count++)
    {

        int u = minDistance(dist, sptSet);

        sptSet[u] = true;

        // Update dist value of the adjacent vertices of the
        // picked vertex.
        for (int v = 0; v < V; v++)

            // Update dist[v] only if is not in sptSet,
            // there is an edge from u to v, and total
            // weight of path from src to  v through u is
            // smaller than current value of dist[v]
            if (!sptSet[v] && adj[u][v] && dist[u] != INT_MAX && dist[u] + adj[u][v] < dist[v])
                dist[v] = dist[u] + adj[u][v];
    }

    return dist[dest];
}

void Graph::floyd_warshall(int adj[10][10])
{
    int n = V; // Assuming V holds the number of vertices

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {

            if (adj[i][j] == -1)
            {
                adj[i][j] = INT_MAX; // Assuming INT_MAX is used to represent infinity
            }

            // dist from 0 to 0 is 0, 2 to 2 is 0...
            if (i == j)
            {
                adj[i][j] = 0;
            }
        }
    }

    // Shortest dist from one node-> via then via-> other node
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (adj[i][k] != INT_MAX && adj[k][j] != INT_MAX && adj[i][k] + adj[k][j] < adj[i][j])
                {
                    adj[i][j] = adj[i][k] + adj[k][j];
                }
            }
        }
    }

    // Revert INT_MAX back to -1 for representing unreachable nodes
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (adj[i][j] == INT_MAX)
            {
                adj[i][j] = -1;
            }
        }
    }
}

Graph g(10);

class cabbooking
{
public:
    void home_page();
    void cabbooking_holidays();
};

// The model has both user and cabdriver management facility
class user : public cabbooking
{
private:
    string account_no, address, email_id, contact_no;
    string name;
    float balance;
    int age;
    // for cab drivers
    string cabname, user_id, cab_no, cabemail_id, cabcontact_no;
    int earnings, cabaddress; // cabaddress is the area index
    int rides;
    int maxprice; // This seems unused in booking logic, maybe remove later?
    int max_distance; // <--- ADDED: Driver's max operating distance

public:
    void menu1();
    void menu();
    void add_new();
    void display();
    void modify();
    void search();
    void book_cab();
    void feed_back();
    void userHelpdesk();
    void cabmenu1();
    void cabmenu();
    void cabadd_details();
    void cabdisplay();
    void cabmodify();
    void cabsearch();
};
void user::menu()
{
    system("cls");
    int choice;
    char x;
    cout << "\n o------------------------------------------- 1. LOGIN: ---------------------------------------------------o";
    cout << "\n o------------------------------------------- 2. SIGNUP: ---------------------------------------------------o";
    cout << "\n ENTER YOUR CHOICE :";
    cin >> choice;
    switch (choice)
    {
    case 1:
        search();
        break;
    case 2:
        add_new();
        break;
    }
}
void user::add_new()
{
    system("cls");
    // making a file
    fstream file;
    cout << "\n-----------------------------------------------------------------------------------------------------";
    cout << "\n------------------------------------- ADD DETAILS OF NEW user MEMBER ---------------------------------------------" << endl;

    cout << "\t\t\tEnter Name: ";
    cin >> name;
    cout << "\t\t\t Enter your age:";
    cin >> age;
    cout << "\t\t\tEnter Email Id: ";
    cin >> email_id;
    cout << "\t\t\tEnter Contact No: ";
    cin >> contact_no;
    cout << "\t\t\tEnter Address PINCODE: ";
    cin >> address;
    // opening a file in the appending and outputing mode
    //  we could have also used the ofstream and ifstream method though
    file.open("userRecord.txt", ios::app | ios::out);
    file << " " << name << " "
         << " " << age << " "
         << " " << email_id << " " << contact_no << " " << address << "\n";
    file.close();
    cout << "\n Record Added successfully !!";
    menu1();
}

// Display the details of the user members
void user::book_cab()
{
    // --- Setup Graph and Areas (Keep this for distance calculation, but don't display) ---
    areas[0] = "Sector 62";
    areas[1] = "Sector 128";
    areas[2] = "Botanical Garden";
    areas[3] = "Sector 18";
    areas[4] = "Vaishali";
    areas[5] = "Anand Vihar";
    areas[6] = "Rajiv Chowk";
    areas[7] = "Kashmere Gate";
    areas[8] = "Nehru Place";
    areas[9] = "Pari Chowk";
    g.addEdge(0, 1, 16);
    g.addEdge(0, 7, 18);
    g.addEdge(1, 2, 9);
    g.addEdge(1, 7, 25);
    g.addEdge(2, 3, 3);
    g.addEdge(2, 8, 14);
    g.addEdge(2, 5, 14);
    g.addEdge(3, 4, 17);
    g.addEdge(3, 5, 17);
    g.addEdge(4, 5, 2);
    g.addEdge(5, 6, 11);
    g.addEdge(6, 7, 13);
    g.addEdge(6, 8, 13);
    g.addEdge(7, 8, 21);
    g.addEdge(9, 5, 38);
    g.addEdge(9, 3, 27);

    // --- Get User Input ---
    string pickup_name, drop_name;
    int user_dist;
    int cab_type;
    char confirmation;

    cout << "\nEnter your pickup location name: ";
    // Using getline to allow spaces in location names
    cin.ignore(); // Consume the newline character left by previous cin
    getline(cin, pickup_name); 

    cout << "Enter your drop location name: ";
    getline(cin, drop_name);

    cout << "Enter the approximate distance in kms: ";
    cin >> user_dist;

    if (user_dist <= 0) {
        cout << "\nInvalid distance entered. Please enter a positive distance." << endl;
        menu1();
        return;
    }

    cout << "\nYou can book a cab of following types:- ";
    cout << "\n 1. Micro \n 2. Mini \n 3. Sedan \n 4. Luxury";
    cout << "\nEnter your choice of cab type : [1/2/3/4]";
    cin >> cab_type;

    if (cab_type < 1 || cab_type > 4) {
         cout << "\nInvalid cab type selected." << endl;
         menu1();
         return;
    }

    // --- Calculate Fare ---
    int final_dist = user_dist; // Use the user's input distance directly
    int base_fare = (7 + cab_type * 2) * final_dist;
    int total_fare = base_fare;

    cout << "\nCalculated fare for your trip from " << pickup_name << " to " << drop_name << " would be Rs." << total_fare << ".00! Are you sure you want to book a cab?[Y/N]";
    cin >> confirmation;

    // --- BOOKING LOGIC ---
    if (confirmation == 'Y' || confirmation == 'y')
    {
        fstream driver_file;
        driver_file.open("cabdriverRecord.txt", ios::in);

        if (!driver_file) {
            cout << "\nError: Could not access driver records. Booking failed." << endl;
        } else {
            string d_name, d_uid, d_cno, d_email, d_contact;
            int d_addr, d_earn, d_rides, d_max_dist;
            vector<tuple<string, string, string>> suitable_drivers; // name, cab_no, contact

            // Read all drivers and find suitable ones
            while (driver_file >> d_name >> d_uid >> d_cno >> d_email >> d_contact >> d_addr >> d_earn >> d_rides >> d_max_dist)
            {
                if (d_max_dist >= final_dist) { // Check if driver covers the required distance
                    suitable_drivers.emplace_back(d_name, d_cno, d_contact);
                }
            }
            driver_file.close();

            if (suitable_drivers.empty()) {
                cout << "\nBooking Failed: Sorry, no drivers available for this distance at the moment." << endl;
            } else {
                // Assign a random suitable driver from the available ones
                srand(time(NULL)); // Seed random number generator
                int random_index = rand() % suitable_drivers.size();
                string assigned_driver_name = get<0>(suitable_drivers[random_index]);
                string assigned_cab_no = get<1>(suitable_drivers[random_index]);
                string assigned_contact = get<2>(suitable_drivers[random_index]);
                int arrival_time = 3 + rand() % 8; // Random arrival time between 3-10 minutes

                cout << endl;
                cout << "******Cab Booked Successfully!******" << endl << endl;
                cout << "Route: " << pickup_name << " to " << drop_name << endl;
                cout << "Distance: " << final_dist << " kms" << endl;
                cout << "Final Fare: Rs. " << total_fare << ".00" << endl << endl;
                cout << "--- Assigned Driver Details ---" << endl;
                cout << "Driver Name: " << assigned_driver_name << endl;
                cout << "Cab Number: " << assigned_cab_no << endl;
                cout << "Contact: " << assigned_contact << endl;
                cout << "-----------------------------" << endl << endl;
                cout << "Your cab is on the way and will be reaching in approximately " << arrival_time << " minutes!" << endl;
                
                // Optional: Update driver earnings and rides statistics
                // This would require opening and updating the driver record
            }
        }
    }
    else if (confirmation == 'N' || confirmation == 'n')
    {
        cout << "\nBooking CANCELED!" << endl;
    }
    else
    {
         cout << "\nInvalid confirmation input. Booking cancelled." << endl;
    }

    menu1(); // Go back to menu after booking attempt/cancellation
}

// sptSet[i] will be true if vertex i is
// included in shortest
// path tree or shortest distance from src to i is
// finalized

// Initialize all distances as INFINITE and stpSet[] as
// false

void user::display()
{
    system("cls");
    fstream file;

    int total = 0;
    cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
    cout << "------------------------------------- user Record Table ----------------------------------------------" << endl;
    cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
    cout << "\n Name\t\tAccount Number\t\tbalance\t\tEmail Id\t\tcontact_no\t\taddress";
    file.open("userRecord.txt", ios::in);

    if (!file)
    {
        /* code */
        cout << "\n\t\t\tNo Data Is Present!";
        file.close();
    }
    else
    {
        file >> name >> age >> email_id >> contact_no >> address;
        while (!file.eof())
        {
            cout << "\n"
                 << ((total + 1) + 1) << ")" << name << "\t\t" << account_no << "\t\t" << balance << "\t\t" << email_id << "\t\t" << contact_no << "\t\t\t" << address;
            file >> name >> account_no >> age >> balance >> email_id >> contact_no >> address;
        }
    }
    if (total == 0)
    {
        cout << "\n No Data is present";
    }
    file.close();
    cout << "\n";
    menu1();
}

void user::modify()
{
    system("cls");
    fstream file, file1;
    string mobno;
    int found = 0;
    cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
    cout << "------------------------------------- user Modify Details ------------------------------------------" << endl;
    file.open("userRecord.txt", ios::in);
    if (!file)
    {
        cout << "\n\t\t\tNo Data is Present..";
    }
    else
    {
        cout << "\nEnter mob no Number of user which you want to Modify: ";
        cin >> mobno;
        file1.open("record.txt", ios::app | ios::out);
        file >> name >> age >> email_id >> contact_no >> address;
        while (!file.eof())
        {
            if (mobno != contact_no)

                file1 << " " << name << " "
                      << " " << age << " "
                      << " " << email_id << " " << contact_no << " " << address << "\n";
            else
            {
                cout << "\n\t\t\tEnter Name: ";
                cin >> name;
                cout << "\t\t\tEnter Email Id: ";
                cin >> email_id;
                cout << "\t\t\tEnter Contact No.: ";
                cin >> contact_no;
                cout << "\t\t\tEnter Address PINCODE: ";
                cin >> address;
                file1 << " " << name << " "
                      << " " << age << " "
                      << " " << email_id << " " << contact_no << " " << address << "\n";
                // found++;
            }
            file >> name >> age >> email_id >> contact_no >> address;
            // if (found == 0)
            // {
            //     cout << "\n\n\t\t\t user Account Number Not Found....";
            // }
        }
        file1.close();
        file.close();
        remove("userRecord.txt");
        rename("record.txt", "userRecord.txt");
        menu1();
    }
}

void user::search()
// search data of user
{
    system("cls");
    fstream file;
    int found = 0;
    file.open("userRecord.txt", ios::in);
    if (!file)
    {
        cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
        cout << "------------------------------------- user Search Data ------------------------------------------" << endl;
        cout << "\n\t\t\t No Data Is Present...";
    }
    else
    {
        string mobno;
        cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
        cout << "------------------------------------- user Search Data ------------------------------------------" << endl;
        cout << "\n Enter Mobile Number of user Which You Want to Search: ";
        cin >> mobno;
        file >> name >> age >> email_id >> contact_no >> address;
        while (!file.eof())
        {
            if (mobno == contact_no)
            {
                cout << "\n\t\t\t user Name: " << name << endl;
                cout << "\t\t\t user Age:" << age << endl;
                cout << "\t\t\t user Email Id.: " << email_id << endl;
                cout << "\t\t\t user Address: " << address << endl;
                found++;
            }
            file >> name >> age >> email_id >> contact_no >> address;
        }

        if (found == 0)
        {
            cout << "\n\t\t\tuser Account Number Not Found...";
        }
        else
        {
            int c;
            cout << "\n 1. DO YOU WANT TO BOOK A RIDE:[YES->PRESS 1 | NO-> Press 2]";
            cout << "\n 3. MODIFY THE Details:";
            cout << "\n ENTER YOUR CHOICE:";
            cin >> c;
            switch (c)
            {
            case 1:
                book_cab();
                break;
            case 2:
                home_page();
            case 3:
                modify();
                break;
            }
        }
        file.close();
        menu1();
    }
}
void user::feed_back()
{
    system("cls");
    string feedback;
    string name;
    string suggestions;
    fstream file;
    int rating;

    cout << "\n Please Rate our cabbooking from 1 to 5";
    cout << "\n 5. Excellent";
    cout << "\n 4. Very Good";
    cout << "\n 3. Good enough";
    cout << "\n 2. Satisfied";
    cout << "\n 1. UnSatisfied";
    cout << "\n";
    cout << "\n Enter the ratings [1-5]:";
    cin >> rating;

    if (rating < 4)
    {
        cout << "\n Please give us Some suggestions to improve our system";
        cout << "\n Enter your Name:";
        cin >> name;
        cout << "\n Enter suggestions (max limit 200 words)::";
        cin >> suggestions;
        file.open("cabbookingFeedback.txt", ios::app | ios::in);
        file << " " << suggestions << "\n";
        file.close();
        cout << "\n Thanks for giving your valuable suggestions!";
        cout << "\n Your feedback will help us improve our services!" << endl;
    }
    else
    {
        cout << "\n Thank You !";
        cout << "\n We Appreciate that You are Loving our Services!!" << endl;
        cout << "\n Kindly rate us on Play Store : www.ridercab.com" << endl;
    }
}

void user::menu1()
{
    int ch;
    //    cout << "\n 1) Go to Main menu:";
    cout << endl;
    cout << "\n 1) Go to Home Page:";
    cout << "\n 2) Press 2 To EXIT!";
    cout << "\n Enter your choice:";
    cin >> ch;
    if (ch == 1)
    {
        home_page();
    }
    else if (ch == 2)
    {
        cout << "\n Thankyou for choosing our app";
    }
}

void user::cabmenu()
{
    system("cls");
    int choice;
    char x;
    cout << "\n ------------------------------------------------ (i) LOGIN------------------------------------------------";
    cout << "\n ------------------------------------------------ (ii) SIGNUP------------------------------------------------";
    cout << endl;
    cout << "\n ENTER YOUR CHOICE:";
    int choice2;
    cin >> choice2;
    switch (choice2)
    {
    case 1:
        cabsearch();
        break;
    case 2:
        cabadd_details();
        break;
    }
}

void user::cabadd_details()
{
    // system("cls");
    fstream file;
    cout << "\n-----------------------------------------------------------------------------------------------------";
    cout << "\n------------------------------------- ADD DETAILS OF NEW cabdriver MEMBER ---------------------------------------------" << endl;
    cout << "\n-----------------------------------------------------------------------------------------------------";
    cout << endl;
    cout << "\t\t\tEnter Name: ";
    cin >> cabname;
    cout << "\t\t\tEnter User Id: ";
    cin >> user_id;
    cout << "\t\t\tEnter cab_no: ";
    cin >> cab_no;
    cout << "\t\t\tEnter Email Id: ";
    cin >> cabemail_id;
    cout << "\t\t\tEnter Contact No: ";
    cin >> cabcontact_no;

    // Area index is no longer asked for - now just a placeholder value
    cabaddress = 0; // Set to a default value since we're not using it for location matching

    cout << "\t\t\t Enter TOTAL earnings from our App:";
    cin >> earnings;
    cout << "\t\t\t Enter the Total Number of rides with us:";
    cin >> rides;

    cout << "\t\t\t Enter Maximum distance you are willing to cover (in kms): ";
    cin >> max_distance;
    cout << "\t\t\t Driver registered for maximum distance: " << max_distance << " kms" << endl;

    file.open("cabdriverRecord.txt", ios::app | ios::out);
    file << " " << cabname << " " << user_id << " " << cab_no << " " << cabemail_id << " " << cabcontact_no << " " << cabaddress << " " << earnings << " " << rides << " " << max_distance << "\n";
    file.close();

    fstream file1;
    cout << "\n Maximum price will you charge from the customer:";
    cin >> maxprice;
    file1.open("price.txt", ios::app | ios::in);
    file1 << " " << maxprice << "\n";
    file1.close();
    menu1();
}

void user::cabdisplay()
{
    system("cls");
    fstream file;
    int total = 1;
    cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
    cout << "------------------------------------- cabdriver Record Table ----------------------------------------------" << endl;
    cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
    cout << "\n Name\t\tUser Id\t\tCab No\t\tEmail Id\t\tContact\t\tArea\tEarnings\tRides\tMax Dist(km)"; 
    file.open("cabdriverRecord.txt", ios::in);
    if (!file)
    {
        /* code */
        cout << "\n\t\t\tNo Data Is Present...";
        file.close();
    }
    else
    {
        // --- MODIFIED READ ---
        file >> cabname >> user_id >> cab_no >> cabemail_id >> cabcontact_no >> cabaddress >> earnings >> rides >> max_distance;
        while (!file.eof())
        {
            cout << "\n"
                 << total++ << ")" << cabname << "\t\t" << user_id << "\t\t" << cab_no << "\t\t" << cabemail_id << "\t\t" << cabcontact_no << "\t\t" << cabaddress << "\t\t" << earnings << "\t\t" << rides << "\t" << max_distance; // Added max_distance
            // --- MODIFIED READ ---
            file >> cabname >> user_id >> cab_no >> cabemail_id >> cabcontact_no >> cabaddress >> earnings >> rides >> max_distance;
        }
    }
    file.close();
    cout << "\n";
    int ARRAY_SIZE = 10;
    int numbers[ARRAY_SIZE];
    int count = 0;
    fstream file1;

    // Open the file.
    file1.open("price.txt", ios::in);
    // Read the numbers from the file into the array.
    while (count < ARRAY_SIZE && file1 >> numbers[count])
    {
        count++;
    }
    file1.close();
    menu1();
}

// Modify the Details of the cabdriver members

void user::cabmodify()
{
    system("cls");
    fstream file, file1;
    string uid;
    int found = 0;
    cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
    cout << "------------------------------------- cabdriver Modify Details ------------------------------------------" << endl;
    file.open("cabdriverRecord.txt", ios::in);
    if (!file)
    {
        cout << "\n\t\t\tNo Data is Present..";
    }
    else
    {
        int maxprice[50];
        cout << "\nEnter User Id of cabdriver which you want to Modify: ";
        cin >> uid;
        file1.open("record.txt", ios::app | ios::out);
        // --- MODIFIED READ ---
        file >> cabname >> user_id >> cab_no >> cabemail_id >> cabcontact_no >> cabaddress >> earnings >> rides >> max_distance;
        while (!file.eof())
        {
            if (uid != user_id) {
                // --- MODIFIED WRITE (unchanged record) ---
                file1 << " " << cabname << " " << user_id << " " << cab_no << " " << cabemail_id << " " << cabcontact_no << " " << cabaddress << " " << earnings << " " << rides << " " << max_distance << "\n";
            }
            else
            {
                cout << "\n\t\t\tEnter Name: ";
                cin >> cabname;
                cout << "\t\t\tEnter User Id: ";
                cin >> user_id;
                cout << "\t\t\tEnter cab_no: ";
                cin >> cab_no;
                cout << "\t\t\tEnter Email Id: ";
                cin >> cabemail_id;
                cout << "\t\t\tEnter Contact No.: ";
                cin >> cabcontact_no;

                // --- MODIFIED PROMPT ---
                cout << "\t\t\tEnter New Area Index (1-10 based on the list shown during booking): ";
                // Example: 1 for Sector 62, 2 for Sector 128, etc.
                cin >> cabaddress;
                // --- END MODIFICATION ---

                // --- ADDED ---
                cout << "\t\t\tEnter New Maximum distance willing to cover (in kms): ";
                cin >> max_distance;
                // --- END ADDED ---

                // --- MODIFIED WRITE (modified record) ---
                file1 << " " << cabname << " " << user_id << " " << cab_no << " " << cabemail_id << " " << cabcontact_no << " " << cabaddress << " " << earnings << " " << rides << " " << max_distance << "\n";
                found++;
            }
            // --- MODIFIED READ ---
            file >> cabname >> user_id >> cab_no >> cabemail_id >> cabcontact_no >> cabaddress >> earnings >> rides >> max_distance;

            if (found == 0)
            {
                cout << "\n\n\t\t\t cabdriver User Id Not Found....";
            }
        }
        file1.close();
        file.close();
        remove("cabdriverRecord.txt");
        rename("record.txt", "cabdriverRecord.txt");
        menu1();
    }
}

void user::cabsearch() // search data of cabdriver
{
    system("cls");
    fstream file;
    int found = 0;
    file.open("cabdriverRecord.txt", ios::in);
    if (!file)
    {
        cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
        cout << "------------------------------------- cabdriver Search Data ------------------------------------------" << endl;
        cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
        cout << "\n\t\t\t No Data Is Present...";
    }
    else
    {
        string uid;
        cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
        cout << "------------------------------------- cabdriver Search Data ------------------------------------------" << endl;
        cout << "\n-------------------------------------------------------------------------------------------------------" << endl;
        cout << "\n Enter User Id of cabdriver Which You Want to Search: ";
        cin >> uid;
        file >> cabname >> user_id >> cab_no >> cabemail_id >> cabcontact_no >> cabaddress >> earnings >> rides >> max_distance;
        while (!file.eof())
        {
            if (uid == user_id)
            {
                cout << "\n\t\t\t cabdriver Name: " << cabname << endl;
                cout << "\t\t\t cabdriver User Id: " << user_id << endl;
                cout << "\t\t\t cabdriver cab_no: " << cab_no << endl;
                cout << "\t\t\t cabdriver Email Id.: " << cabemail_id << endl;
                cout << "\t\t\t cabdriver Address: " << cabaddress << endl;
                cout << "\t\t\t cabdriver Earnings From APP: " << earnings << endl;
                cout << "\t\t\t cabdriver RIDES: " << rides << endl;
                // --- ADDED ---
                cout << "\t\t\t cabdriver Max Distance: " << max_distance << " kms" << endl;
                // --- END ADDED ---
                found++;
            }
            file >> cabname >> user_id >> cab_no >> cabemail_id >> cabcontact_no >> cabaddress >> earnings >> rides >> max_distance;
        }
        if (found == 0)
        {
            cout << "\n\t\t\tcabdriver User Id Not Found...";
        }
        file.close();
        menu1();
    }
}

void user::userHelpdesk()
{

    system("cls");
    int choice_CH;
    cout << "\t\t\t-----------------------------" << endl;
    cout << "\t\t\t cabbooking user helpdesk " << endl;
    cout << "\t\t\t-----------------------------" << endl;
    cout << " 1. Complain A cab Driver" << endl;
    cout << " 2. TECHNICAL ISSUE" << endl;

    cout << " 3. FOR OTHER ISSUES CONTACT US:" << endl;
    // cout << " 5. Exit" << endl;
    cout << "---------------------------" << endl;
    cout << "Choose Option:" << endl;
    cout << "---------------------------" << endl;
    cout << "Enter Your choice: ";
    cin >> choice_CH;
    cout << "--------------------------------------" << endl;
    cout << "\tWelcome to user helpdesk, How may we help you?" << endl;
    cout << "--------------------------------------" << endl
         << endl;

    switch (choice_CH)

    {

    case 1:
        system("cls");
        cout << "cab driver complain issue solver" << endl;
        cout << "Please reach to your nearest branch with following documents - " << endl
             << endl;
        cout << "1. https://help.cab_booking_system" << endl;
        cout << "2. Attach the screen shot" << endl;
        cout << "3. For Filing a police complaint Dial Helpline No: 991100XXXX" << endl;
        cout << endl;
        cout << "Thank You!!!" << endl;
        break;
    case 2:
        system("cls");
        cout << "Technical Issue" << endl;
        cout << "Please reach to your nearest branch with following documents - " << endl
             << endl;
        cout << "1. https://help.cab_booking_system" << endl;
        cout << "2. Attach the screen shot" << endl;
        cout << "3. Contact the tech team :8168578283|" << endl
             << endl;
        break;
    case 3:
        system("cls");
        cout << "Here are our contact details :" << endl
             << endl;
        cout << "\tCONTACT US AT: ->" << endl;
        cout << "\tLandline : 0124-2342342" << endl;
        cout << "\tMobile : 9899998999" << endl;
        cout
            << "\t** Charges may apply " << endl
            << endl;
        cout << "\tE-MAIL US AT: ->" << endl;
        cout << "\tusercare@rockzzcabbooking.com" << endl;
        cout << "\tusercare@rb99.com" << endl
             << endl;
        cout << "\tFollow us on Instagram at : the_officialRB" << endl;
        cout << "\tThank you!" << endl;
        break;
    /*case 5:
    exit(0);*/
    default:
        cout << "\n\t\t\t Invalid choice... Please Try Again..";
        break;
    }

    int choicer;

    cout << "\n";
    cout << endl;
    cout << " -------------------------------------------------------------------------------------------------------";
    cout << endl;
    cout << "\t\t\t 1. Do You Want more help:";
    cout << endl;
    cout << " \t\t\t 2. Go to Homepage:";
    cout << endl;
    cout << " \t\t\t 3. Press Any Key TO Exit!";
    cout << " ------------------------------------------------------------------------------------------------------";
    cout << endl;
    cout << "\n Enter your Choice:";
    cin >> choicer;
    if (choicer == 1)
    {
        system("cls");
        userHelpdesk();
    }
    else if (choicer == 2)
    {
        home_page();
    }
    else
    {
        cout << "\n Thank You For Using Our cabbooking MANAGEMENT SYSTEM";
    }
}

void cabbooking::home_page()

{

    system("cls");
    cout << "\n\t\t\t\t -----------------------------------------------------------------------";
    cout << "\n\t\t\t\t |\t\t\tWELCOME TO THE HOME PAGE                       | ";
    cout << "\n\t\t\t\t -----------------------------------------------------------------------";
    cout << "\n";

    cout << "\n\t\t\t\t 1) FOR user MANAGEMENT:";
    cout << "\n\t\t\t\t 2) FOR cabdriver MANAGEMENT:";
    cout << "\n\t\t\t\t 3) Feed Back Portal";
    cout << "\n\t\t\t\t 4) user HelpDesk:";
    int ch;
    cout << endl;
    cout << endl;
    cout << "\n Please enter your choice:";
    cin >> ch;
    if (ch == 1)
    {
        user c;
        c.menu();
    }
    else if (ch == 2)
    {
        user s;
        s.cabmenu();
    }
    else if (ch == 3)
    {
        user c1;
        c1.feed_back();
    }
    else if (ch == 4)
    {
        user c3;
        c3.userHelpdesk();
    }
}
void user::cabmenu1()
{

    int ch;
    //    cout << "\n 1) Go to Main menu:";
    cout << "\n 1) Go to Home Page:";
    cout << "\n 2) Press 2 To EXIT !";
    cout << "\n Enter your choice:";
    cin >> ch;
    if (ch == 1)
    {
        home_page();
    }
    else if (ch == 2)
    {
        cout << "\n\t\tTHANK YOU FOR USING OUR SYSTEM";
        cout << "\n";
        cout << "\n\t\t#cabbooking MANAGEMENT SYSTEM";
        cout << "\n";
    }
    else
    {
        cout << "\n PLEASE ENTER A VALID CHOICE:";
    }
    system("cls");
}

// Main Function basically call the base class cabbooking

int main()
{
    cout << endl;
    cout << " -----------------------------------------------------------------------";
    cout << endl;
    cout << " |\t\t\tcabbooking  MANAGEMENT  SYSTEM                       |";
    cout << " -----------------------------------------------------------------------";
    cout << endl;
    cout << "\n";

    cabbooking b;
    // Object of the Base class cabbooking is call here
    b.home_page();
}
