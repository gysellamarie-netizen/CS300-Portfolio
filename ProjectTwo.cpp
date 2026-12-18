// Name        : ProjectTwo.cpp
// Author      : Gysella Martin
// Version     : 1.0
// Description : CS300 Project Two - ABCU Advising Assistance Program

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Structure to hold course information
struct Course {
    string courseId;
    string courseName;
    vector<string> prerequisites;
};

// Structure for each tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Initialize node with a course
    Node(Course aCourse) : Node() {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Removes extra spaces or line breaks from the start and end of a string
string trim(string str) {
    while (!str.empty() && (str[0] == ' ' || str[0] == '\t' || str[0] == '\r' || str[0] == '\n')) {
        str.erase(0, 1);
    }
    while (!str.empty() && (str.back() == ' ' || str.back() == '\t' || str.back() == '\r' || str.back() == '\n')) {
        str.pop_back();
    }
    return str;
}

// Converts a string to all uppercase letters so searches are not case-sensitive
string toUpper(string str) {
    for (unsigned int i = 0; i < str.length(); i++) {
        str[i] = toupper(str[i]);
    }
    return str;
}

// Binary Search Tree Class Definition
class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void destroyTree(Node* node);
    bool validateNode(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void Clear();
    void InOrder();
    void Insert(Course course);
    Course Search(string courseId);
    bool ValidatePrerequisites();
};

// Default constructor
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// Destructor
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// Deletes every node from memory
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Clears the tree before loading a new file
void BinarySearchTree::Clear() {
    destroyTree(root);
    root = nullptr;
}

// Public method to print all courses in alphanumeric order
void BinarySearchTree::InOrder() {
    inOrder(root);
}

// Public method to insert a course into the tree
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

// Recursively finds the right spot and adds a new node
void BinarySearchTree::addNode(Node* node, Course course) {
    if (course.courseId < node->course.courseId) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
}

// Recursively visits left subtree, prints current course, then visits right subtree
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseId << ", " << node->course.courseName << endl;
        inOrder(node->right);
    }
}

// Searches the tree for a matching course ID
Course BinarySearchTree::Search(string courseId) {
    Node* current = root;

    while (current != nullptr) {
        if (current->course.courseId == courseId) {
            return current->course;
        }
        if (courseId < current->course.courseId) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    // Return an empty Course if no match is found
    Course emptyCourse;
    return emptyCourse;
}

// Public method to check all prerequisites in the tree
bool BinarySearchTree::ValidatePrerequisites() {
    return validateNode(root);
}

// Recursively checks that every prerequisite exists and is not the course itself
bool BinarySearchTree::validateNode(Node* node) {
    if (node == nullptr) {
        return true;
    }

    if (!validateNode(node->left)) {
        return false;
    }

    for (unsigned int i = 0; i < node->course.prerequisites.size(); i++) {
        string prereqId = node->course.prerequisites[i];

        // A course cannot list itself as a prerequisite
        if (prereqId == node->course.courseId) {
            cout << "Error: " << node->course.courseId << " cannot list itself as a prerequisite." << endl;
            return false;
        }

        // Check if the prerequisite exists in the tree
        Course found = Search(prereqId);
        if (found.courseId.empty()) {
            cout << "Error: " << node->course.courseId << " has a missing prerequisite: " << prereqId << endl;
            return false;
        }
    }

    return validateNode(node->right);
}

// File Loading and Course Display Functions

// Opens the CSV file, reads each line, and loads courses into the tree
bool loadCourses(string fileName, BinarySearchTree* bst) {
    bst->Clear();

    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: Could not open file " << fileName << endl;
        return false;
    }

    string line;
    int row = 0;

    while (getline(file, line)) {
        // Skip empty lines
        if (trim(line).empty()) {
            continue;
        }

        row++;
        vector<string> tokens;
        stringstream ss(line);
        string token;

        // Split the line at each comma
        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // Check that course ID and course name are present
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Format error on row " << row << ": Course ID and title are required." << endl;
            file.close();
            return false;
        }

        Course course;
        course.courseId = toUpper(tokens[0]);
        course.courseName = tokens[1];

        // Add any extra columns as prerequisite IDs
        for (unsigned int i = 2; i < tokens.size(); i++) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpper(tokens[i]));
            }
        }

        bst->Insert(course);
    }

    file.close();

    // Verify all prerequisite course IDs are valid
    return bst->ValidatePrerequisites();
}

// Searches for a single course and displays its title and prerequisites
void printCourseInfo(BinarySearchTree* bst, string courseId) {
    courseId = toUpper(trim(courseId));
    Course course = bst->Search(courseId);

    if (course.courseId.empty()) {
        cout << "Course " << courseId << " not found." << endl;
        return;
    }

    cout << course.courseId << ", " << course.courseName << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites: ";
        for (unsigned int i = 0; i < course.prerequisites.size(); i++) {
            Course prereq = bst->Search(course.prerequisites[i]);
            cout << prereq.courseId << " (" << prereq.courseName << ")";

            if (i + 1 < course.prerequisites.size()) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// Main Program Loop

int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << endl;
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";
        cin >> choice;

        // Handles invalid input so the menu does not loop infinitely
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter 1, 2, 3, or 9." << endl;
            continue;
        }

        // Clear the newline left in the input buffer before using getline
        cin.ignore();

        switch (choice) {
        case 1: {
            string fileName;
            cout << "Enter the file name to load: ";
            getline(cin, fileName);
            fileName = trim(fileName);

            dataLoaded = loadCourses(fileName, bst);
            if (dataLoaded) {
                cout << "Courses loaded successfully." << endl;
            }
            break;
        }

        case 2:
            if (!dataLoaded) {
                cout << "Please load the data structure first." << endl;
            }
            else {
                cout << "Course List:" << endl << endl;
                bst->InOrder();
            }
            break;

        case 3: {
            if (!dataLoaded) {
                cout << "Please load the data structure first." << endl;
            }
            else {
                string courseId;
                cout << "What course do you want to know about? ";
                getline(cin, courseId);
                printCourseInfo(bst, courseId);
            }
            break;
        }

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    // Free all tree memory before exiting
    delete bst;

    return 0;
}