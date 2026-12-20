// ProjectTwo.cpp
// Cole Hudak
// CS 300
// ABCU Course Advising Program

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Structure to store course information
struct Course {
    string number;
    string title;
    vector<string> prerequisites;
};

// Remove unnecessary spaces from input
string trim(const string& text) {
    const string spaces = " \t\r\n";
    size_t first = text.find_first_not_of(spaces);

    if (first == string::npos) {
        return "";
    }

    return text.substr(first, text.find_last_not_of(spaces) - first + 1);
}

// Convert course numbers to uppercase
string uppercase(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }

    return text;
}

// Separate CSV fields while keeping commas inside quoted titles
vector<string> parseRow(const string& line) {
    vector<string> fields;
    string field;
    bool quoted = false;
    bool closed = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];

        if (quoted && ch == '"' && i + 1 < line.size()
            && line[i + 1] == '"') {

            field += '"';
            ++i;

        } else if (ch == '"') {
            if (!quoted && (closed || !trim(field).empty())) {
                return {};
            }

            quoted = !quoted;
            closed = !quoted;

        } else if (ch == ',' && !quoted) {
            fields.push_back(trim(field));
            field.clear();
            closed = false;

        } else if (closed && ch != ' ' && ch != '\t'
                   && ch != '\r') {
            return {};

        } else {
            field += ch;
        }
    }

    if (quoted) {
        return {};
    }

    fields.push_back(trim(field));

    return fields;
}

// Use binary search to locate a course or its insertion position
auto coursePosition(const vector<Course>& courses,
                    const string& number) {

    return lower_bound(courses.begin(), courses.end(), number,
        [](const Course& course, const string& key) {
            return course.number < key;
        });
}

// Search the sorted vector for a specific course
const Course* findCourse(const vector<Course>& courses,
                         const string& number) {

    auto pos = coursePosition(courses, number);

    if (pos == courses.end() || pos->number != number) {
        return nullptr;
    }

    return &(*pos);
}

// Load course information from the CSV file
void loadCourses(const string& fileName, vector<Course>& courses) {
    ifstream file(fileName);

    // Check whether the file opened successfully
    if (!file) {
        cout << "Unable to open file: " << fileName << '\n';
        return;
    }

    // Temporarily store courses until validation is complete
    vector<Course> pending;
    string line;
    int lineNumber = 0;

    // Read each line of the CSV file
    while (getline(file, line)) {
        ++lineNumber;

        // Remove an optional UTF-8 byte order mark
        if (lineNumber == 1 &&
            line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }

        // Skip empty lines
        if (trim(line).empty()) {
            continue;
        }

        vector<string> fields = parseRow(line);

        // Verify that the course number and title exist
        if (fields.size() < 2 || fields[0].empty()
            || fields[1].empty()) {

            cout << "Invalid course data on line "
                 << lineNumber << ".\n";
            return;
        }

        // Create a course object
        Course course{uppercase(fields[0]), fields[1], {}};

        // Store any prerequisites provided
        for (size_t i = 2; i < fields.size(); ++i) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(
                    uppercase(fields[i]));
            }
        }

        // Find the correct position in the sorted vector
        auto pos = coursePosition(pending, course.number);

        // Prevent duplicate course numbers
        if (pos != pending.end() && pos->number == course.number) {
            cout << "Duplicate course number: "
                 << course.number << '\n';
            return;
        }

        pending.insert(pos, course);
    }

    // Check for an empty file or reading error
    if (file.bad() || pending.empty()) {
        cout << "The file is empty or could not be read.\n";
        return;
    }

    // Validate prerequisites after all courses have been loaded
    for (const Course& course : pending) {
        for (const string& id : course.prerequisites) {

            if (id == course.number || !findCourse(pending, id)) {
                cout << "Invalid prerequisite " << id
                     << " for " << course.number << ".\n";
                return;
            }
        }
    }

    // Replace the current catalog after successful validation
    courses.swap(pending);

    cout << courses.size() << " courses loaded.\n";
}

// Display a course number and title
void printCourse(const Course& course) {
    cout << course.number << ", " << course.title << '\n';
}

// Display a specific course and its prerequisites
void printDetails(const vector<Course>& courses,
                  const string& number) {

    const Course* course = findCourse(courses, number);

    // Check whether the requested course exists
    if (!course) {
        cout << "Course " << number << " not found.\n";
        return;
    }

    printCourse(*course);

    // Check for courses without prerequisites
    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None\n";
        return;
    }

    cout << "Prerequisites:\n";

    // Display each prerequisite's number and title
    for (const string& id : course->prerequisites) {
        const Course* prerequisite = findCourse(courses, id);

        if (prerequisite) {
            cout << "  ";
            printCourse(*prerequisite);
        }
    }
}

// Read user input and prevent empty responses
bool readInput(const string& prompt, string& value) {
    while (true) {
        cout << prompt;

        if (!getline(cin, value)) {
            return false;
        }

        value = trim(value);

        if (!value.empty()) {
            return true;
        }

        cout << "Please enter a value.\n";
    }
}

// Main program
int main() {
    vector<Course> courses;
    string choice;

    cout << "Welcome to the course planner.\n";

    // Continue displaying the menu until the user exits
    while (true) {
        cout << "\n1. Load Data Structure.\n"
             << "2. Print Course List.\n"
             << "3. Print Course.\n"
             << "9. Exit\n\n";

        if (!readInput("What would you like to do? ", choice)
            || choice == "9") {
            break;
        }

        // Option 1: Load course data
        if (choice == "1") {
            string fileName;

            if (!readInput("Enter the file name: ", fileName)) {
                break;
            }

            loadCourses(fileName, courses);

        // Handle invalid menu selections
        } else if (choice != "2" && choice != "3") {
            cout << choice << " is not a valid option.\n";

        // Prevent searching before loading course data
        } else if (courses.empty()) {
            cout << "Please load a course file using option 1 first.\n";

        // Option 2: Display all courses in alphanumeric order
        } else if (choice == "2") {
            cout << "Here is a sample schedule:\n\n";

            for (const Course& course : courses) {
                printCourse(course);
            }

        // Option 3: Search for an individual course
        } else {
            string number;

            if (!readInput("What course do you want to know about? ",
                           number)) {
                break;
            }

            printDetails(courses, uppercase(number));
        }
    }

    cout << "Thank you for using the course planner!\n";

    return 0;
}