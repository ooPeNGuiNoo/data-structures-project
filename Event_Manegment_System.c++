#include <iostream>
#include <string>
#include <cctype>  // For isdigit()
#include <ctime>   // For real time
#include <sstream> // For stringstream

using namespace std;

// =============== Structures ===============
struct Participant
{
    string name;
    string contact;
    string registration_date;
    string registration_time;
};

struct ParticipantNode
{
    Participant data;
    ParticipantNode *next;
};

struct Event
{
    int event_ID;
    string event_name;
    string start_date;
    string end_date;
    string start_time;
    string end_time;
    string event_location;
    string event_detail;
    ParticipantNode *participant_head;
    int participant_count;
};

struct HashNode
{
    int key;          // event_ID
    Event *event_ptr; // pointer to event in queue
    HashNode *next;   // chaining
};

// =============== Function Prototypes ===============
string to_lowercase(string s);
int date_to_int(const string &date);
int time_to_int(const string &time);
bool is_valid_date(const string &date);
bool is_valid_time(string time);
void main_menu();
void admin_menu();
void add_event();
void update_event_with_undo();
void delete_event();
void undo_update();
void redo_update();
void participate_menu();
void register_participant();
void sort_participants_by_name(Event *event);
void search_event();
void display_participants(Event *event);
void display_single_event(Event e);
bool is_valid_date_time_range(string start_date, string end_date, string start_time, string end_time);
void initialize_sample_events();
void add_participant_to_event(Event *e, Participant p);

// =============== Linked Queue ===============
// is linked because got front and rear, follow fifo by using enqueue and dequeue
struct QueueNode
{
    Event event;
    QueueNode *next;
};

class LinkedQueue
{
private:
    QueueNode *front;
    QueueNode *rear;
    int size;

public:
    LinkedQueue() // Constructor
    {
        front = nullptr; // here not use null because null is more to int, if for pointer is better use nullptr
        rear = nullptr;
        size = 0;
    }

    ~LinkedQueue() // Destructor
    {
        while (front != nullptr)
        {
            QueueNode *temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
    }

    // Use bool because might misuse return other than 0 and 1
    bool is_empty() { return size == 0; }

    int get_size() { return size; }

    // Add event to queue in correct position based on date and time
    Event *enqueue_by_date(Event new_event)
    {
        QueueNode *new_node = new QueueNode(); // same as node*temp = new node //breacket because if in struct got contsructor it will auto call
        new_node->event = new_event;           // from main()
        new_node->next = nullptr;

        if (is_empty())
        {
            front = rear = new_node;
            size++;
            return &(new_node->event);
        }

        // Find correct position to insert
        QueueNode *current = front;
        QueueNode *previous = nullptr;

        while (current != nullptr)
        {
            if (compare_date_time(new_event.start_date, new_event.start_time,
                                  current->event.start_date, current->event.start_time) < 0)
                break;
            previous = current;
            current = current->next;
        }

        new_node->next = current; // Insert at found position
        if (previous != nullptr)
            previous->next = new_node;
        else
            front = new_node;

        if (current == nullptr) // Update rear if inserting at end
            rear = new_node;

        size++;
        return &(new_node->event);
    }

    // Compare two date-time combinations
    int compare_date_time(string date1, string time1, string date2, string time2)
    {
        // Compare dates first
        if (date1 != date2)
        {
            int day1 = stoi(date1.substr(0, 2));   // substr() take 2 character starting from index 0
            int month1 = stoi(date1.substr(3, 2)); // Example 29/12/2025 -> 29
            int year1 = stoi(date1.substr(6, 4));  // stoi() convert "29" to int 29

            int day2 = stoi(date2.substr(0, 2));
            int month2 = stoi(date2.substr(3, 2));
            int year2 = stoi(date2.substr(6, 4));

            if (year1 != year2)
                return year1 - year2;
            if (month1 != month2)
                return month1 - month2;
            return day1 - day2;
        }

        // Compare times
        int hour1 = stoi(time1.substr(0, 2));
        int min1 = stoi(time1.substr(3, 2));
        int hour2 = stoi(time2.substr(0, 2));
        int min2 = stoi(time2.substr(3, 2));

        if (hour1 != hour2)
            return hour1 - hour2;
        return min1 - min2;
    } // return less than 0 if not same date/time

    // Search event using id
    Event *get_event_by_id(int event_id)
    {
        QueueNode *current = front;
        while (current != nullptr)
        {
            if (current->event.event_ID == event_id)
                return &(current->event); // return the address of current event so can direct motify
            current = current->next;
        }
        return nullptr;
    }

    // Delete event using ID
    bool remove_by_id(int event_id)
    {
        QueueNode *current = front;
        QueueNode *previous = nullptr;

        // Loop to find event
        while (current != nullptr && current->event.event_ID != event_id)
        {
            previous = current;
            current = current->next;
        }

        // If event not found
        if (current == nullptr)
            return false;

        // Remove node
        if (previous == nullptr)
            front = current->next; // deleting first node
        else
            previous->next = current->next;

        // If deleting rear
        if (current == rear)
            rear = previous;

        delete current;
        size--;
        return true;
    }

    // Get event at specific position (0-based index)
    Event *get_event_at_index(int index)
    {
        if (index < 0 || index >= size)
            return nullptr;
        QueueNode *current = front;
        for (int i = 0; i < index; i++)
            current = current->next;
        return &(current->event);
    }

    // Display all events in queue
    void display_all_events()
    {
        if (is_empty())
        {
            cout << "No events available." << endl;
            return;
        }

        cout << endl;
        cout << "==================================================" << endl;
        cout << "                 ALL EVENTS               " << endl;
        cout << "==================================================" << endl;

        QueueNode *current = front;
        int count = 1;
        while (current != nullptr)
        {
            cout << endl;
            cout << "Event [" << count << "]" << endl;
            cout << "ID: " << current->event.event_ID << endl;
            cout << "Name: " << current->event.event_name << endl;
            cout << "Date: " << current->event.start_date;
            if (current->event.start_date != current->event.end_date)
                cout << " to " << current->event.end_date;
            cout << endl;
            cout << "Time: " << current->event.start_time << " to " << current->event.end_time << endl;
            cout << "Location: " << current->event.event_location << endl;
            cout << "Details: " << (current->event.event_detail.empty() ? "(No details)" : current->event.event_detail) << endl;
            cout << "Participants: " << current->event.participant_count << endl;
            current = current->next;
            count++;
        }
    };

    // Display one event list (for selection)
    void display_simple_list()
    {
        if (is_empty())
        {
            cout << "No events available." << endl;
            return;
        }
        QueueNode *current = front;
        while (current != nullptr)
        {
            cout << "ID: " << current->event.event_ID << " - " << current->event.event_name;
            cout << " (Date: " << current->event.start_date;
            if (current->event.start_date != current->event.end_date)
                cout << " to " << current->event.end_date;
            cout << ")" << endl;
            current = current->next;
        }
    };
};

// =================== Linked Stack for Undo/Redo ===================
struct StackNode
{
    Event event_snapshot;
    StackNode *next;
};

class LinkedStack
{
private:
    StackNode *top;

public:
    LinkedStack() { top = nullptr; }

    ~LinkedStack()
    {
        while (!is_empty())
            pop();
    }

    bool is_empty() { return top == nullptr; }

    void push(Event e)
    {
        StackNode *node = new StackNode;
        node->event_snapshot = e;
        node->next = top;
        top = node;
    }

    Event pop()
    {
        if (is_empty())
        {
            cout << "Stack is empty!" << endl;
            return Event(); // return default Event
        }
        StackNode *node = top;
        Event e = node->event_snapshot;
        top = top->next;
        delete node;
        return e;
    }
};

// =============== Input Manager ===============
class InputManager
{
public:
    // Get text from input it can be name or city depends on function
    string get_text(string prompt, bool allow_empty = false) // use prompt because no need a few function for cout can just direct reuse
    {
        string input;
        while (true)
        {
            cout << prompt;
            getline(cin, input);
            if (!input.empty() || allow_empty)
                return input;
            cout << "Input cannot be empty!" << endl;
        }
    }

    // Get integer input
    int get_integer(string prompt)
    {
        string input;
        while (true)
        {
            cout << prompt;
            getline(cin, input);
            stringstream ss(input); // converting user input from string to integer
            int value;
            if (ss >> value)
                return value;
            cout << "Invalid input! Enter a number." << endl;
        }
    }

    // Get date input
    string get_date(string prompt, bool allow_skip = false, string default_date = "")
    {
        string date;
        while (true)
        {
            cout << prompt;
            getline(cin, date);
            if (allow_skip && date.empty())
                return default_date;
            if (is_valid_date(date))
                return date;
        }
    }

    // Get time input
    string get_time(string prompt)
    {
        string time;
        while (true)
        {
            cout << prompt;
            getline(cin, time);
            if (is_valid_time(time))
                return time;
        }
    }
};
// =============== Hashing ===============
class HashTable
{
private:
    static const int TABLE_SIZE = 100; // Total number of space in hash table
    HashNode *table[TABLE_SIZE];

    int hash_function(int key)
    {
        return key % TABLE_SIZE; // Converts a key into an array index
    }

public:
    HashTable()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = nullptr;
    }

    ~HashTable()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            HashNode *current = table[i];
            while (current)
            {
                HashNode *temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insert(int key, Event *event_ptr)
    {
        int index = hash_function(key);
        HashNode *newNode = new HashNode;
        newNode->key = key;
        newNode->event_ptr = event_ptr;
        newNode->next = table[index];
        table[index] = newNode; // insert at front
    }

    Event *get(int key)
    {
        int index = hash_function(key);
        HashNode *current = table[index];
        while (current)
        {
            if (current->key == key)
                return current->event_ptr;
            current = current->next;
        }
        return nullptr;
    }

    bool erase(int key)
    {
        int index = hash_function(key);
        HashNode *current = table[index];
        HashNode *previous = nullptr;

        while (current)
        {
            if (current->key == key)
            {
                if (previous)
                    previous->next = current->next;
                else
                    table[index] = current->next;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }
};

// =============== Global Objects ===============
LinkedQueue event_queue;
HashTable event_hash;
InputManager input_mgr;
LinkedStack undo_stack;
LinkedStack redo_stack;

// starting ID for the first event
int next_event_ID = 1000;

// =============== Main Function ===============
int main()
{
    const string ADMIN_PASSWORD = "ADMIN";

    initialize_sample_events();

    int choice;
    do
    {
        cout << "==================================================" << endl;
        cout << "              EVENT MANAGEMENT SYSTEM             " << endl;
        cout << "==================================================" << endl;
        cout << "1. Admin Menu" << endl;
        cout << "2. Participant Menu" << endl;
        cout << "0. Exit" << endl;

        choice = input_mgr.get_integer("Please enter your choice: ");

        switch (choice)
        {
        case 1:
        { // Ask for password
            string password = input_mgr.get_text("Please enter password: ");

            if (password == ADMIN_PASSWORD)
            {
                cout << "Access granted. Welcome Admin!" << endl;
                admin_menu(); // Call admin menu
            }
            else
                cout << "Incorrect password! Access denied." << endl;
            break;
        }
        case 2:
            participate_menu(); // Participant menu
            break;
        case 0:
            cout << "Exiting program..." << endl;
            cout << "Thank You! :)" << endl;
            break;
        default:
            cout << "Invalid choice! Please enter a choice between 1 and 3 " << endl;
        }
    } while (choice != 0);

    return 0;
}

// ================= Manage Admin Menu =================
void admin_menu()
{
    int choice;
    do
    {
        cout << endl;
        cout << "==================================================" << endl;
        cout << "               MANAGE EVENTS (ADMIN)              " << endl;
        cout << "==================================================" << endl;
        cout << "1. Add New Event" << endl;
        cout << "2. Update Event Details" << endl;
        cout << "3. Delete Event" << endl;
        cout << "4. Display Events" << endl;
        cout << "5. Search Event" << endl;
        cout << "6. View & Sort Participants" << endl;
        cout << "7. Undo Last Update" << endl;
        cout << "8. Redo Last Update" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "==================================================" << endl;
        choice = input_mgr.get_integer("Please enter your choice: ");
        switch (choice)
        {
        case 1:
            add_event();
            break;
        case 2:
            update_event_with_undo();
            break;
        case 3:
            delete_event();
            break;
        case 4:
            event_queue.display_all_events();
            break;
        case 5:
            search_event();
            break;
        case 6:
        {
            if (event_queue.is_empty())
            {
                cout << endl
                     << "No events available." << endl;
                break;
            }

            event_queue.display_simple_list();
            int id = input_mgr.get_integer("Please enter Event ID: ");
            Event *event_VnS = event_hash.get(id); // assign directly from hash table

            if (event_VnS == nullptr)
            {
                cout << "Event not found!" << endl;
                break;
            }

            sort_participants_by_name(event_VnS);
            display_participants(event_VnS);
            break;
        }
        case 7:
            undo_update();
            break;
        case 8:
            redo_update();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
}

// =============== Add Event Functions ===============
void add_event()
{
    if (event_queue.get_size() >= 10) // MAX_EVENTS = 10
    {
        cout << endl;
        cout << "Event list is full! Cannot add more events." << endl;
        return;
    }

    cout << endl;
    cout << "==================================================" << endl;
    cout << "                   ADD NEW EVENT                  " << endl;
    cout << "==================================================" << endl;

    Event new_event;
    new_event.participant_head = nullptr;
    new_event.participant_count = 0;

    // System auto generate event ID
    new_event.event_ID = next_event_ID;
    cout << "Event ID assigned automatically: " << new_event.event_ID << endl;

    // Event Name
    string input = input_mgr.get_text("Please enter Event Name: ");
    if (input == "UNDO")
    {
        cout << "Event addition cancelled." << endl;
        return;
    }
    new_event.event_name = input;

    // Start Date
    new_event.start_date = input_mgr.get_date("Please enter Start Date (DD/MM/YYYY): ");
    // End Date (default to start date if skipped)
    new_event.end_date = input_mgr.get_date(
        "Please enter End Date (DD/MM/YYYY, press Enter for same as start date): ",
        true, new_event.start_date);

    // Start Time
    new_event.start_time = input_mgr.get_time("Please enter Start Time (HH:MM, 24-hour): ");

    // End Time
    new_event.end_time = input_mgr.get_time("Please enter End Time (HH:MM, 24-hour): ");

    // Validate entire date/time range in one place
    if (!is_valid_date_time_range(new_event.start_date, new_event.end_date,
                                  new_event.start_time, new_event.end_time))
    {
        cout << "Event addition cancelled due to invalid date/time range." << endl;
        return;
    }

    // Event Location
    new_event.event_location = input_mgr.get_text("Please enter Event Location: ");

    // Event Details
    new_event.event_detail = input_mgr.get_text("Please enter Event Details (press Enter to skip): ", true);

    // Clear redo stack on new update
    while (!redo_stack.is_empty())
        redo_stack.pop();

    // Add event to queue (automatically sorted by date/time)
    Event *inserted_event = event_queue.enqueue_by_date(new_event);
    event_hash.insert(new_event.event_ID, inserted_event);

    next_event_ID++;
    cout << endl;
    cout << "Event added successfully to queue!" << endl;
    cout << "Event automatically sorted by date/time in the queue." << endl;
}

// =============== Update Event Functions ===============
void update_event_with_undo()
{
    if (event_queue.is_empty())
    {
        cout << endl
             << "No events available." << endl;
        return;
    }

    cout << endl;
    cout << "==================================================" << endl;
    cout << "                   UPDATE EVENT                   " << endl;
    cout << "==================================================" << endl;

    cout << "Available Events:" << endl;
    event_queue.display_simple_list();

    int id = input_mgr.get_integer("\nPlease enter Event ID to update: ");
    Event *event_ptr = event_queue.get_event_by_id(id); // temporary pointer

    if (event_ptr == nullptr)
    {
        cout << "Event not found!" << endl;
        return;
    }

    // Save current state for undo
    undo_stack.push(*event_ptr);

    cout << endl
         << "Current event:" << endl;
    display_single_event(*event_ptr);

    cout << endl
         << "Please select field to update:" << endl
         << "1. Name" << endl
         << "2. Date" << endl
         << "3. Time" << endl
         << "4. Location" << endl
         << "5. Details" << endl
         << "0. Cancel update" << endl;

    int choice = input_mgr.get_integer("Please enter your choice (0-5): ");

    Event temp_event = *event_ptr;

    switch (choice)
    {
    case 0:
        cout << "Update cancelled." << endl;
        undo_stack.pop(); // remove snapshot
        return;
    case 1:
        temp_event.event_name = input_mgr.get_text("Enter new Event Name: ");
        break;
    case 2:
        temp_event.start_date = input_mgr.get_date("Enter new Start Date (DD/MM/YYYY): ");
        temp_event.end_date = input_mgr.get_date("Enter new End Date (DD/MM/YYYY): ", true, temp_event.start_date);
        break;
    case 3:
        temp_event.start_time = input_mgr.get_time("Enter new Start Time (HH:MM): ");
        temp_event.end_time = input_mgr.get_time("Enter new End Time (HH:MM): ");
        break;
    case 4:
        temp_event.event_location = input_mgr.get_text("Enter new Location: ");
        break;
    case 5:
        temp_event.event_detail = input_mgr.get_text("Enter new Details: ");
        break;
    default:
        cout << "Invalid choice! Please enter a choice between 0 and 5." << endl;
        undo_stack.pop();
        return;
    }

    // Validate date/time range
    if (!is_valid_date_time_range(temp_event.start_date, temp_event.end_date,
                                  temp_event.start_time, temp_event.end_time))
    {
        cout << "Update cancelled due to invalid date/time range." << endl;
        undo_stack.pop();
        return;
    }

    while (!redo_stack.is_empty())
        redo_stack.pop();

    // Update event and maintain queue order
    event_queue.remove_by_id(temp_event.event_ID);
    Event *inserted_event = event_queue.enqueue_by_date(temp_event); // insert temp node and get pointer
    event_hash.insert(temp_event.event_ID, inserted_event);          // update hase_table

    cout << endl
         << "Event updated successfully!" << endl;
}

// =================== Undo Function ===================
void undo_update()
{
    if (undo_stack.is_empty())
    {
        cout << "Nothing to undo!" << endl;
        return;
    }

    Event last_event = undo_stack.pop();
    Event *current_event_ptr = event_queue.get_event_by_id(last_event.event_ID);

    // Save current state for redo
    if (current_event_ptr != nullptr)
        redo_stack.push(*current_event_ptr);
    else
        redo_stack.push(last_event); // if deleted, push snapshot

    // Remove old version if exists
    event_queue.remove_by_id(last_event.event_ID);

    // Re-insert old snapshot
    Event *inserted_event = event_queue.enqueue_by_date(last_event);
    event_hash.insert(last_event.event_ID, inserted_event);
    cout << "Undo successful for event ID " << last_event.event_ID << "!" << endl;
}

// =================== Redo Function ===================
void redo_update()
{
    if (redo_stack.is_empty())
    {
        cout << "Nothing to redo!" << endl;
        return;
    }

    Event last_event = redo_stack.pop();
    Event *current_event_ptr = event_queue.get_event_by_id(last_event.event_ID);

    // Save current state for undo
    if (current_event_ptr != nullptr)
        undo_stack.push(*current_event_ptr);
    else
        undo_stack.push(last_event); // if deleted, push snapshot

    // Remove old version if exists
    event_queue.remove_by_id(last_event.event_ID);

    // Re-insert redo snapshot
    Event *inserted_event = event_queue.enqueue_by_date(last_event);
    event_hash.insert(last_event.event_ID, inserted_event);

    cout << "Redo successful for event ID " << last_event.event_ID << "!" << endl;
}

// =============== Delete Event Functions ===============
void delete_event()
{
    if (event_queue.is_empty())
    {
        cout << endl
             << "No events available." << endl;
        return;
    }

    cout << endl;
    cout << "==================================================" << endl;
    cout << "                   DELETE EVENT                   " << endl;
    cout << "==================================================" << endl;

    cout << "Available Events:" << endl;
    event_queue.display_simple_list();

    int id = input_mgr.get_integer("\nEnter Event ID to delete: ");
    Event *event_ptr = event_queue.get_event_by_id(id);

    if (event_ptr == nullptr)
    {
        cout << "Event not found!" << endl;
        return;
    }

    cout << endl
         << "You are about to delete:" << endl;
    display_single_event(*event_ptr);

    string confirm = input_mgr.get_text("Are you sure? (yes/no): ", false);
    if (confirm != "yes" && confirm != "y")
    {
        cout << "Deletion cancelled." << endl;
        return;
    }

    // Save for undo
    undo_stack.push(*event_ptr);

    // Delete from queue and hash
    if (event_queue.remove_by_id(id))
    {
        event_hash.erase(id); // remove from hash table
        cout << endl
             << "Event deleted successfully!" << endl;
        cout << "Remaining events: " << event_queue.get_size() << endl;

        while (!redo_stack.is_empty())
            redo_stack.pop();
    }
    else
        cout << "Error deleting event!" << endl;
}

// =============== Manage Participate Menu ===============
void participate_menu()
{
    int choice;
    do
    {
        cout << endl;
        cout << "==================================================" << endl;
        cout << "           MANAGE EVENTS (PARTICIPANTS)           " << endl;
        cout << "==================================================" << endl;
        cout << "1. Display All Events" << endl;
        cout << "2. Search Event" << endl;
        cout << "3. Register For Event" << endl;
        cout << "0. Back" << endl;
        choice = input_mgr.get_integer("Please enter your choice: ");
        switch (choice)
        {
        case 1:
            event_queue.display_all_events();
            break;
        case 2:
            search_event();
            break;
        case 3:
            register_participant();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice! Please enter a choice between 0 and 3" << endl;
        }
    } while (choice != 0);
}

// =============== Search Event ===============
void search_event()
{
    if (event_queue.is_empty())
    {
        cout << endl
             << "No events available." << endl;
        return;
    }

    cout << endl;
    cout << "==================================================" << endl;
    cout << "                   SEARCH EVENT                   " << endl;
    cout << "==================================================" << endl;
    cout << "Search by:" << endl;
    cout << "1. Event ID" << endl;
    cout << "2. Event Name" << endl;
    cout << "3. Event Date" << endl;

    int choice = input_mgr.get_integer("Please enter choice (1-3): ");
    bool found = false;

    switch (choice)
    {
    case 1:
    {
        int id = input_mgr.get_integer("Please enter Event ID: ");
        Event *event_ptr = event_hash.get(id);

        if (event_ptr != nullptr)
        {
            cout << endl;
            cout << id << " Event Found!" << endl;
            display_single_event(*event_ptr);
            found = true;
        }
        break;
    }
    case 2:
    {
        string target = input_mgr.get_text("Please enter event name (or part): ");
        target = to_lowercase(target);

        cout << endl;
        cout << "Search results for \"" << target << "\":" << endl;

        for (int i = 0; i < event_queue.get_size(); i++) // size of queue
        {
            Event *event_ptr = event_queue.get_event_at_index(i); // send i to get index inside of queue
            if (event_ptr != nullptr)
            {
                string event_name_lower_case = to_lowercase(event_ptr->event_name);

                if (event_name_lower_case.find(target) != string::npos) // npos = no position
                {
                    cout << endl;
                    cout << "ID: " << event_ptr->event_ID;
                    cout << " - " << event_ptr->event_name;
                    cout << " (" << event_ptr->start_date;
                    if (event_ptr->start_date != event_ptr->end_date)
                        cout << " to " << event_ptr->end_date;
                    cout << ")" << endl;

                    found = true;
                }
            }
        }
        break;
    }

    case 3:
    {
        string search_start_date = input_mgr.get_date("Please enter Start Date (DD/MM/YYYY): ");
        string search_end_date = input_mgr.get_date("Please enter End Date (DD/MM/YYYY)  : ");

        int start_date_int = date_to_int(search_start_date);
        int end_date_int = date_to_int(search_end_date);

        if (start_date_int > end_date_int)
        {
            cout << "Invalid date range! Start date is after End Date." << endl;
            break;
        }

        cout << endl
             << "Events between " << search_start_date << " and " << search_end_date << ":" << endl;

        for (int i = 0; i < event_queue.get_size(); i++) // same as search name
        {
            Event *event_ptr = event_queue.get_event_at_index(i);
            if (event_ptr != nullptr)
            {
                int event_start_int = date_to_int(event_ptr->start_date);
                int event_end_int = date_to_int(event_ptr->end_date);

                // Check date overlap
                if (event_end_int >= start_date_int && event_start_int <= end_date_int)
                {
                    cout << endl
                         << "ID: " << event_ptr->event_ID;
                    cout << " - " << event_ptr->event_name;
                    cout << " (" << event_ptr->start_date;
                    if (event_ptr->start_date != event_ptr->end_date)
                        cout << " to " << event_ptr->end_date;

                    cout << ")" << endl;

                    found = true;
                }
            }
        }
        break;
    }

    default:
        cout << "Invalid choice!" << endl;
        return;
    }

    if (!found)
        cout << "No events found!" << endl;
}

// =============== Participant Registration ===============
void register_participant()
{
    if (event_queue.is_empty())
    {
        cout << endl
             << "No events available." << endl;
        return;
    }

    event_queue.display_simple_list();
    int id = input_mgr.get_integer("Please enter Event ID to register: ");
    Event *event_ptr = event_hash.get(id);
    if (event_ptr == nullptr)
    {
        cout << "Event not found!" << endl;
        return;
    }

    Participant p;
    p.name = input_mgr.get_text("Please enter your full name: ");
    p.contact = input_mgr.get_text("Please enter your contact  : ");

    time_t now = time(0);                                         // get the current timestamp from 1/1/1970 time_t is arithmetic types representing time (float/double)
    tm *local_time = localtime(&now);                             // struct tm
    char date_str[11], time_str[6];                               // "DD/MM/YYYY" "HH:MM"
    strftime(date_str, sizeof(date_str), "%d/%m/%Y", local_time); // strftime = string format time
    strftime(time_str, sizeof(time_str), "%H:%M", local_time);
    p.registration_date = date_str;
    p.registration_time = time_str;

    add_participant_to_event(event_ptr, p);
    cout << "Registration successful for " << p.name << "!" << endl;
}

// Add participant to linked list
void add_participant_to_event(Event *e, Participant p)
{
    ParticipantNode *node = new ParticipantNode;
    node->data = p;
    node->next = nullptr;

    if (!e->participant_head)
        e->participant_head = node;
    else
    {
        ParticipantNode *current = e->participant_head;
        while (current->next)
            current = current->next;
        current->next = node;
    }
    e->participant_count++;
}

// Display participants in linked list
void display_participants(Event *e)
{
    cout << endl;
    cout << "===============================================================================" << endl;
    cout << "          PARTICIPANTS FOR " << e->event_name << endl;
    cout << "===============================================================================" << endl;
    cout << "Total participants: " << e->participant_count << endl;

    if (!e->participant_head)
    {
        cout << "No participants yet." << endl;
        return;
    }

    ParticipantNode *current = e->participant_head;
    int i = 1;

    while (current != nullptr)
    {
        cout << endl;
        cout << "[" << i++ << "] " << current->data.name << endl;
        cout << "   Contact       : " << current->data.contact << endl;
        cout << "   Registered on : " << current->data.registration_date
             << " at " << current->data.registration_time << endl;

        current = current->next;
    }
}

// Sort participants by name (bubble sort for linked list)
void sort_participants_by_name(Event *e) // e(event_VnS) from view and sort admin menu
{
    if (e == nullptr || !e->participant_head || !e->participant_head->next) // if less than 2 participant
        return;

    bool swapped;
    do
    {
        swapped = false;
        ParticipantNode *current = e->participant_head;
        while (current->next)
        {
            if (current->data.name > current->next->data.name)
            {
                // Swap using a temporary variable
                Participant temp = current->data;    // save current data
                current->data = current->next->data; // overwrite current data
                current->next->data = temp;          // put saved data into next node
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}

// =============== Convert to Lowercase Function ===============
string to_lowercase(string s)
{
    for (char &c : s)
        c = tolower(c);
    return s;
}

// =============== Event Display Function ===============
void display_single_event(Event e)
{
    cout << endl;
    cout << "ID           : " << e.event_ID << endl;
    cout << "Name         : " << e.event_name << endl;
    cout << "Date         : " << e.start_date;
    if (e.start_date != e.end_date)
        cout << " to " << e.end_date;
    cout << endl;
    cout << "Time         : " << e.start_time << " to " << e.end_time << endl;
    cout << "Location     : " << e.event_location << endl;
    cout << "Details      : " << (e.event_detail.empty() ? "(No details)" : e.event_detail) << endl;
    cout << "Participants : " << e.participant_count << " registered" << endl;
}

// =============== Date and Time Validation Functions ===============
int days_in_month(int month, int year)
{
    switch (month)
    {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2: // February, check leap year
        return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 29 : 28;
    default:
        return 0; // Invalid month
    }
}

bool is_valid_date(const string &date)
{
    // Check format DD/MM/YYYY
    if (date.length() != 10 || date[2] != '/' || date[5] != '/')
    {
        cout << "Invalid format! Use DD/MM/YYYY." << endl;
        return false;
    }

    // Check numeric values
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit(date[i])) // isdigit is check if is a decimal digit character
        {
            cout << "Date must contain only digits and '/'." << endl;
            return false;
        }

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    // Validate month
    if (month < 1 || month > 12)
    {
        cout << "Month must be between 01 and 12." << endl;
        return false;
    }

    // Validate day based on month and leap year
    int max_day = days_in_month(month, year);
    if (day < 1 || day > max_day)
    {
        cout << "Day must be between 01 and " << max_day << " for month " << month << "." << endl;
        return false;
    }

    // Ensure date is not earlier than 01/12/2025
    if (year < 2025 || (year == 2025 && month < 12) || (year == 2025 && month == 12 && day < 1))
    {
        cout << "Date cannot be earlier than 01/12/2025." << endl;
        return false;
    }

    return true; // Passed all checks
}

bool is_valid_time(string time)
{
    // Check format HH:MM (24-hour)
    if (time.length() != 5 || time[2] != ':')
    {
        cout << "Invalid format! Use HH:MM.";
        return false;
    }

    // Check if all characters except ':' are digits
    for (int i = 0; i < 5; i++)
        if (i != 2 && !isdigit(time[i]))
        {
            cout << "Invalid format! Time must contain only digits.";
            return false;
        }

    // Extract hour and minute
    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));

    // Check hour
    if (hour < 0 || hour > 23)
    {
        cout << "Hour must be between 00-23" << endl;
        return false;
    }

    // Check minute
    if (minute < 0 || minute > 59)
    {
        cout << "Minute must be between 00-59" << endl;
        return false;
    }
    return true;
}

int date_to_int(const string &date)
{
    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));
    return year * 10000 + month * 100 + day; // YYYYMMDD
}

int time_to_int(const string &time)
{
    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));
    return hour * 100 + minute; // HHMM
}

bool is_valid_date_time_range(string start_date, string end_date, string start_time, string end_time)
{
    // Convert date and time
    int start_date_int = date_to_int(start_date);
    int end_date_int = date_to_int(end_date);
    int start_time_int = time_to_int(start_time);
    int end_time_int = time_to_int(end_time);

    // Check if start date is later than end date
    if (start_date_int > end_date_int)
    {
        cout << endl
             << "Error: Start date cannot be later than end date!" << endl;
        return false;
    }

    // Check if start time is later than end time on same day
    if (start_date_int == end_date_int && start_time_int >= end_time_int)
    {
        cout << endl
             << "Error: Start time cannot be later than or equal to end time on the same day!" << endl;
        return false;
    }

    return true;
}

// =============== Initialize Sample Events ===============
void initialize_sample_events()
{
    struct Event event1;
    event1.event_ID = next_event_ID++;
    event1.event_name = "Malaysia International TechnologyFair 2025";
    event1.start_date = "01/12/2025";
    event1.end_date = "05/12/2025";
    event1.start_time = "10:00";
    event1.end_time = "18:00";
    event1.event_location = "Kuala Lumpur Convention Center, Hall 2";
    event1.event_detail = "Focusing on new tech trends, companies and investment";
    event1.participant_head = nullptr;
    event1.participant_count = 0;

    struct Event event2;
    event2.event_ID = next_event_ID++;
    event2.event_name = "Symphonic Ghibli";
    event2.start_date = "12/12/2025";
    event2.end_date = "15/12/2025";
    event2.start_time = "15:00";
    event2.end_time = "20:30";
    event2.event_location = "Dewan Filharmonik Petronas";
    event2.event_detail = "Experience enchanting cinematic moments from iconic movies, brought to life through unforgettable tunes performed by the MPO.";
    event2.participant_head = nullptr;
    event2.participant_count = 0;

    // Add events to queue (automatically sorted by date/time)
    Event *inserted_event1 = event_queue.enqueue_by_date(event1);
    event_hash.insert(event1.event_ID, inserted_event1);

    Event *inserted_event2 = event_queue.enqueue_by_date(event2);
    event_hash.insert(event2.event_ID, inserted_event2);

    add_participant_to_event(inserted_event1,
                             {"Chan Hui Ern", "chanhuiern@gmail.com", "01/12/2025", "12:00"});
    add_participant_to_event(inserted_event1,
                             {"Ng Shi Hui", "ngshihui@gmail.com", "01/12/2025", "13:00"});
    add_participant_to_event(inserted_event2,
                             {"Lim Jian Jun", "limjianjun@gmail.com", "04/12/2025", "15:00"});
    add_participant_to_event(inserted_event2,
                             {"Muhammad Iqbaal Zackary Bin Mohd Khalid", "muhammadIqbaal@gmail.com", "03/12/2025", "14:00"});
}