#include <iostream> // Provides console input and output.
#include <string> // Provides the string type and text conversions.
#include <fstream> // Provides file input and output streams.
#include <vector> // Provides vectors for the student records.
#include <filesystem> // Checks and renames files.
#include <system_error> // Provides error_code for file errors.

using namespace std; // Lets standard library names be used without std::.

const int SIZE = 30; // Sets the maximum number of students.
const string DATA_FILE = "student_grades.txt"; // Names the file the program reads and saves.

char letterGrade(double grade) { // Converts a numeric grade to a letter.
    if (grade >= 90) return 'A'; // Returns A for grades of 90 or higher.
    if (grade >= 80) return 'B'; // Returns B for grades from 80 to below 90.
    if (grade >= 70) return 'C'; // Returns C for grades from 70 to below 80.
    if (grade >= 60) return 'D'; // Returns D for grades from 60 to below 70.
    return 'F'; // Returns F for grades below 60.
} // Ends this block.

void clearInput() { // Clears failed input and discards the rest of the line.
    cin.clear(); // Resets the input stream's error flags.
    string leftover; // Stores unwanted characters.
    getline(cin, leftover); // Reads and discards the rest of the line.
} // Ends this block.

// Generates the next unused student ID.
int generateID(const vector<int>& ids, int count, int& nextID) { // Finds an unused ID and advances the next ID.
    bool found; // Tracks whether the candidate ID is already used.

    do { // Starts checking a candidate ID.
        found = false; // Assumes the candidate is unused until a match is found.

        for (int i = 0; i < count; i++) { // Scans the active records.
            if (ids[i] == nextID) { // Checks whether this student already has the candidate ID.
                found = true; // Marks the candidate as taken.
                nextID++; // Tries the next ID.
                break; // Stops scanning this candidate.
            } // Ends this block.
        } // Ends this block.
    } while (found); // Repeats if the candidate was taken.

    return nextID++; // Returns the unused ID, then advances the counter.
} // Ends this block.

double getGrade() { // Reads and validates a numeric grade.
    double grade; // Stores the entered grade.
    cin >> grade; // Reads a number from the keyboard.

    while (cin.fail() || grade < 0 || grade > 100) { // Repeats if reading failed or the number is outside 0–100.
        if (cin.eof() || cin.bad()) return -1; // Returns a failure signal if input ended or the stream broke.

        cout << "Invalid grade. Enter 0-100: "; // Prompts the user for another grade.
        clearInput(); // Clears the bad input.
        cin >> grade; // Reads a replacement grade.
    } // Ends this block.

    clearInput(); // Discards leftover input before returning.
    return grade; // Returns the accepted grade.
} // Ends this block.

int findStudent(const vector<string>& names, int count, string target) { // Searches the active records for an exact name.
    for (int i = 0; i < count; i++) { // Visits each stored student.
        if (names[i] == target) return i; // Returns the position of the first matching name.
    } // Ends this block.

    return -1; // Signals that no name matched.
} // Ends this block.

// Finds a student using their unique ID.
int findStudentByID(const vector<int>& ids, int count, int targetID) { // Searches the active records for a student ID.
    for (int i = 0; i < count; i++) { // Visits each stored ID.
        if (ids[i] == targetID) return i; // Returns the position of the matching ID.
    } // Ends this block.

    return -1; // Signals that no ID matched.
} // Ends this block.

void addStudent( // Begins the function that adds a student.
    vector<int>& ids, // Receives the editable ID list.
    vector<string>& names, // Receives the editable name list.
    vector<double>& grades, // Receives the editable grade list.
    int& count, // Receives the active count by reference so it can change.
    int& nextID // Receives the next ID by reference so it can advance.
) { // Starts the add operation.
    if (count == SIZE) { // Checks whether all student slots are used.
        cout << "Gradebook is full.\n"; // Reports that no slot is available.
        return; // Leaves without adding a student.
    } // Ends this block.

    cout << "Enter student name: "; // Asks for the student's full name.

    if (!getline(cin, names[count])) return; // Reads the complete name into the next slot, or stops if input ends.

    if (names[count].find_first_not_of(" \t\r") == string::npos) { // Checks for an empty or whitespace-only name.
        cout << "Name cannot be blank.\n"; // Explains why the name was rejected.
        return; // Leaves the record unadded.
    } // Ends this block.

    cout << "Enter grade (0-100): "; // Prompts for a numeric grade.
    double grade = getGrade(); // Reads a grade using the validation function.

    if (grade < 0) return; // Stops if no valid grade could be read.

    ids[count] = generateID(ids, count, nextID); // Assigns an unused ID to this record.
    grades[count] = grade; // Stores the grade in the same slot.

    cout << "Student added successfully!\n"; // Confirms the add.
    cout << "Assigned Student ID: " << ids[count] << "\n"; // Shows the newly assigned ID.

    count++; // Marks the new record as active.
} // Ends this block.

void displayStudents( // Begins the function that displays all students.
    const vector<int>& ids, // Receives the ID list without changing it.
    const vector<string>& names, // Receives the name list without changing it.
    const vector<double>& grades, // Receives the grade list without changing it.
    int count // Receives the number of active records.
) { // Starts the display operation.
    if (count == 0) { // Checks whether there are any records.
        cout << "Gradebook is empty.\n"; // Reports that the gradebook is empty.
        return; // Stops before listing records.
    } // Ends this block.

    cout << "\nSTUDENT RECORDS\n"; // Prints the records heading.

    for (int i = 0; i < count; i++) { // Visits each active record.
        cout << "ID: " << ids[i] // Prints the current student's ID.
             << " | Name: " << names[i] // Adds the matching name.
             << " | Grade: " << grades[i] // Adds the numeric grade.
             << " (" << letterGrade(grades[i]) << ")\n"; // Adds the letter grade and ends the line.
    } // Ends this block.
} // Ends this block.

void searchStudent( // Begins the function that searches by name.
    const vector<int>& ids, // Receives the ID list for display.
    const vector<string>& names, // Receives the name list for searching.
    const vector<double>& grades, // Receives the grade list for display.
    int count // Receives the number of active records.
) { // Starts the search operation.
    string target; // Stores the name to look for.

    cout << "Enter student name: "; // Asks for the name.
    getline(cin, target); // Reads the full search name.

    int index = findStudent(names, count, target); // Finds the position of the first exact match.

    if (index == -1) { // Checks whether the search failed.
        cout << "Student not found.\n"; // Prints the not-found message.
    } // Ends this block.
    else { // Runs when a student was found.
        cout << "ID: " << ids[index] // Prints the matched ID.
             << " | Name: " << names[index] // Adds the matched name.
             << " | Grade: " << grades[index] // Adds the numeric grade.
             << " (" << letterGrade(grades[index]) << ")\n"; // Adds the letter grade and ends the line.
    } // Ends this block.
} // Ends this block.

void updateGrade( // Begins the function that updates a grade.
    const vector<string>& names, // Receives the name list without changing it.
    vector<double>& grades, // Receives the editable grade list.
    int count // Receives the number of active records.
) { // Starts the update operation.
    string target; // Stores the requested name.

    cout << "Enter student name: "; // Asks which student to update.
    getline(cin, target); // Reads the full name.

    int index = findStudent(names, count, target); // Finds the student's position.

    if (index == -1) { // Checks whether the name was missing.
        cout << "Student not found.\n"; // Reports the failed search.
        return; // Stops without changing a grade.
    } // Ends this block.

    cout << "Enter new grade (0-100): "; // Asks for the replacement grade.
    double grade = getGrade(); // Reads and validates the new grade.

    if (grade < 0) return; // Stops if input ended before a valid grade was read.

    grades[index] = grade; // Replaces the grade at the matching position.

    cout << "Grade updated.\n"; // Confirms the update.
} // Ends this block.

void deleteStudent( // Begins the function that deletes a record.
    vector<int>& ids, // Receives the editable ID list.
    vector<string>& names, // Receives the editable name list.
    vector<double>& grades, // Receives the editable grade list.
    int& count // Receives the count by reference so deletion can reduce it.
) { // Starts the delete operation.
    if (count == 0) { // Checks for an empty gradebook.
        cout << "Gradebook is empty.\n"; // Reports that there are no records.
        return; // Leaves without asking for an ID.
    } // Ends this block.

    int targetID; // Stores the ID to delete.

    cout << "Enter the Student ID to delete: "; // Prompts for the student's ID.
    cin >> targetID; // Reads the ID from the keyboard.

    if (cin.fail()) { // Checks whether reading the ID failed.
        cout << "Invalid ID.\n"; // Reports invalid input.
        clearInput(); // Resets the input stream.
        return; // Leaves all records unchanged.
    } // Ends this block.

    clearInput(); // Discards any remaining characters on the input line.

    int index = findStudentByID(ids, count, targetID); // Looks up the record by ID.

    if (index == -1) { // Checks whether the ID was missing.
        cout << "Student ID not found.\n"; // Reports that no record matched.
        return; // Stops without deleting anything.
    } // Ends this block.

    cout << "Student found: " << names[index] << "\n"; // Displays the matched name.

    cout << "Are you sure you want to delete this record? (y/n): "; // Asks the user to confirm deletion.

    char confirm; // Stores the confirmation character.
    cin >> confirm; // Reads the response.
    clearInput(); // Discards the rest of the response line.

    if (confirm != 'y' && confirm != 'Y') { // Cancels unless the response is y or Y.
        cout << "Deletion cancelled.\n"; // Reports the cancellation.
        return; // Leaves the records unchanged.
    } // Ends this block.

    // Shifts all records after the deleted student.
    for (int i = index; i < count - 1; i++) { // Visits the slots from the deleted position through the second-last record.
        ids[i] = ids[i + 1]; // Copies the next ID one position left.
        names[i] = names[i + 1]; // Moves the matching name left.
        grades[i] = grades[i + 1]; // Moves the matching grade left.
    } // Ends this block.

    count--; // Reduces the number of active records.

    cout << "Student record deleted successfully.\n"; // Confirms the deletion.
} // Ends this block.

void showStatistics( // Begins the function that calculates class statistics.
    const vector<string>& names, // Receives names for the highest and lowest records.
    const vector<double>& grades, // Receives grades for calculation.
    int count // Receives the number of active records.
) { // Starts the statistics operation.
    if (count == 0) { // Checks whether there are any grades to summarize.
        cout << "Gradebook is empty.\n"; // Reports that there are no records.
        return; // Stops to avoid dividing by zero.
    } // Ends this block.

    double total = 0; // Starts the grade sum at zero.
    int high = 0; // Starts with the first record as the highest.
    int low = 0; // Starts with the first record as the lowest.
    int passing = 0; // Starts the passing count at zero.

    for (int i = 0; i < count; i++) { // Visits every active grade.
        total += grades[i]; // Adds this grade to the sum.

        if (grades[i] > grades[high]) high = i; // Updates the highest-grade position when needed.
        if (grades[i] < grades[low]) low = i; // Updates the lowest-grade position when needed.
        if (grades[i] >= 60) passing++; // Counts grades of 60 or higher.
    } // Ends this block.

    cout << "Average: " << total / count << "\n"; // Prints the sum divided by the number of students.
    cout << "Highest: " << names[high] << " - " << grades[high] << "\n"; // Prints the student and grade at the highest position.
    cout << "Lowest: " << names[low] << " - " << grades[low] << "\n"; // Prints the student and grade at the lowest position.
    cout << "Passing: " << passing << "\n"; // Prints the number of students who passed.
    cout << "Failing: " << count - passing << "\n"; // Prints the number who did not pass.
} // Ends this block.

void sortStudents( // Begins the bubble-sort function.
    vector<int>& ids, // Allows IDs to move with their records.
    vector<string>& names, // Allows names to move with their records.
    vector<double>& grades, // Allows grades to be reordered.
    int count // Receives the number of active records.
) { // Starts sorting.
    for (int i = 0; i < count - 1; i++) { // Controls how many passes bubble sort makes.
        for (int j = 0; j < count - 1 - i; j++) { // Compares adjacent records in the unsorted part.

            if (grades[j] < grades[j + 1]) { // Swaps when the grade on the right is higher.

                double tempGrade = grades[j]; // Saves the left grade temporarily.
                grades[j] = grades[j + 1]; // Moves the right grade left.
                grades[j + 1] = tempGrade; // Moves the saved left grade right.

                string tempName = names[j]; // Saves the left name temporarily.
                names[j] = names[j + 1]; // Moves the right name left.
                names[j + 1] = tempName; // Moves the saved left name right.

                int tempID = ids[j]; // Saves the left ID temporarily.
                ids[j] = ids[j + 1]; // Moves the right ID left.
                ids[j + 1] = tempID; // Moves the saved left ID right.
            } // Ends this block.
        } // Ends this block.
    } // Ends this block.

    cout << "Students sorted.\n"; // Confirms that sorting finished.
} // Ends this block.

// Loads student IDs, names, and grades.
bool loadStudents( // Begins the function that reads saved records.
    vector<int>& ids, // Receives the ID list to fill.
    vector<string>& names, // Receives the name list to fill.
    vector<double>& grades, // Receives the grade list to fill.
    int& count, // Updates the caller's record count.
    int& nextID // Updates the caller's next ID.
) { // Starts loading.
    error_code error; // Receives filesystem error details.

    if (!filesystem::exists(DATA_FILE, error) && !error) // Checks whether the file is absent without a filesystem error.
        return true; // Treats a missing file as an empty gradebook.

    if (error) return false; // Stops if checking the file failed.

    ifstream file(DATA_FILE); // Opens the data file for reading.

    if (!file) return false; // Stops if the file cannot be opened.

    string line; // Holds one line from the file.

    while (getline(file, line)) { // Reads one record line per iteration.

        if (line.find_first_not_of(" \t\r") == string::npos) // Checks for a blank line.
            continue; // Skips the blank line.

        if (count == SIZE) return false; // Rejects records beyond the gradebook capacity.

        size_t first = line.find('|'); // Finds the first field separator.
        size_t last = line.rfind('|'); // Finds the final field separator.

        if (first == string::npos) return false; // Rejects a line with no separator.

        int studentID; // Holds the student's ID.
        string studentName; // Holds the student's name.
        string gradeText; // Holds the grade before conversion.

        try { // Handles errors from numeric conversions.
            if (first == last) { // Checks for the older two-field format.
                // Supports old files containing name|grade.
                studentName = line.substr(0, first); // Extracts the name before the separator.
                gradeText = line.substr(first + 1); // Extracts the grade after the separator.

                studentID = generateID(ids, count, nextID); // Assigns an ID to the old-format record.
            } // Ends this block.
            else { // Handles the newer three-field format.
                // New format: ID|name|grade.
                string idText = line.substr(0, first); // Extracts the ID text.

                size_t usedID; // Tracks how many ID characters were converted.
                studentID = stoi(idText, &usedID); // Converts the ID text to an integer.

                if (usedID != idText.size() || studentID <= 0) // Checks for extra text or a nonpositive ID.
                    return false; // Rejects the invalid ID.

                studentName = line.substr(first + 1, last - first - 1); // Extracts the name between the separators.
                gradeText = line.substr(last + 1); // Extracts the grade after the last separator.

                for (int i = 0; i < count; i++) { // Scans the IDs already loaded.
                    if (ids[i] == studentID) // Checks for an existing copy of this ID.
                        return false; // Rejects a duplicate ID.
                } // Ends this block.

                if (studentID >= nextID) // Checks whether this ID reaches or exceeds the counter.
                    nextID = studentID + 1; // Moves the counter above the loaded ID.
            } // Ends this block.

            if (studentName.empty()) return false; // Rejects a record with an empty name.

            if (!gradeText.empty() && gradeText.back() == '\r') // Checks for a carriage return at the end of the grade.
                gradeText.pop_back(); // Removes it for Windows-style line endings.

            size_t usedGrade; // Tracks how many grade characters were converted.
            double grade = stod(gradeText, &usedGrade); // Converts the grade text to a decimal number.

            if (usedGrade != gradeText.size() || // Checks for extra characters after the number.
                !(grade >= 0 && grade <= 100)) // Checks whether the grade is outside 0–100.
                return false; // Rejects an invalid grade.

            ids[count] = studentID; // Stores the ID in the next active slot.
            names[count] = studentName; // Stores the matching name.
            grades[count] = grade; // Stores the matching grade.

            count++; // Counts the completed record.

        } // Ends this block.
        catch (...) { // Handles an exception while processing the line.
            return false; // Reports that loading failed.
        } // Ends this block.
    } // Ends this block.

    return file.eof() && !file.bad(); // Reports success only if reading reached EOF without a serious error.
} // Ends this block.

// Saves IDs, names, and grades.
bool saveStudents( // Begins the function that saves the active records.
    const vector<int>& ids, // Receives IDs without changing them.
    const vector<string>& names, // Receives names without changing them.
    const vector<double>& grades, // Receives grades without changing them.
    int count // Receives the number of records to save.
) { // Starts saving.
    const string temporary = DATA_FILE + ".tmp"; // Creates a temporary filename to protect the old save.

    ofstream file(temporary); // Opens the temporary file for writing.

    if (!file) return false; // Reports failure if the file could not be opened.

    file.precision(17); // Sets the output precision to 17 significant digits.

    for (int i = 0; i < count; i++) { // Visits each active record.
        file << ids[i] << '|' // Writes the ID and a separator.
             << names[i] << '|' // Writes the name and another separator.
             << grades[i] << '\n'; // Writes the grade and ends the line.
    } // Ends this block.

    file.close(); // Closes the file and flushes any buffered output.

    if (!file) { // Checks whether writing or closing failed.
        cerr << "Could not write temporary file.\n"; // Prints the write error.
        return false; // Reports failure without replacing the saved file.
    } // Ends this block.

    error_code error; // Holds any error from renaming the file.
    filesystem::rename(temporary, DATA_FILE, error); // Replaces the saved file with the completed temporary file.

    if (error) { // Checks whether the rename failed.
        cerr << "Could not save records: " << error.message() << "\n"; // Shows the filesystem error message.
        return false; // Reports that the save failed.
    } // Ends this block.

    return true; // Reports that the save succeeded.
} // Ends this block.

void showMenu() { // Displays the program menu.
    cout << "\nGRADEBOOK MANAGER\n"; // Prints the program title.
    cout << "1. Add student\n"; // Shows the add option.
    cout << "2. Display students\n"; // Shows the display option.
    cout << "3. Search student\n"; // Shows the search option.
    cout << "4. Update grade\n"; // Shows the grade update option.
    cout << "5. Show statistics\n"; // Shows the statistics option.
    cout << "6. Sort by grade\n"; // Shows the sort option.
    cout << "7. Delete student\n"; // Shows the delete option.
    cout << "8. Save and exit\n"; // Shows the save-and-exit option.
    cout << "9. Save and keep working\n"; // Shows the save-without-exiting option.
} // Ends this block.

int main() { // Starts the program.

    vector<int> ids(SIZE); // Allocates the student ID slots.
    vector<string> names(SIZE); // Allocates the matching name slots.
    vector<double> grades(SIZE); // Allocates the matching grade slots.

    int count = 0; // Starts with no active records.
    int nextID = 1; // Starts generated IDs at 1.

    if (!loadStudents(ids, names, grades, count, nextID)) { // Loads saved records and checks for failure.
        cerr << "Could not load student records. " // Starts the load error message.
             << "The file was not changed.\n"; // Explains that the saved file was left unchanged.
        return 1; // Exits with an error status.
    } // Ends this block.

    cout << "Loaded " << count << " student record(s).\n"; // Reports how many student records loaded.

    int choice = 0; // Stores the user's menu selection.

    do { // Starts the repeating menu loop.
        showMenu(); // Prints the available options.

        cout << "Choose an option: "; // Asks for a menu choice.
        cin >> choice; // Reads the selection from the keyboard.

        while (cin.fail() || choice < 1 || choice > 9) { // Retries if input failed or the choice is outside 1–9.

            if (cin.eof() || cin.bad()) // Checks if input ended or the stream broke.
                return 0; // Exits because no choice can be read.

            cout << "Invalid option. Enter 1-9: "; // Prompts for a valid choice.

            clearInput(); // Resets and clears the invalid input.
            cin >> choice; // Reads the next attempt.
        } // Ends this block.

        clearInput(); // Discards leftover input before running the chosen action.

        if (choice == 1) // Checks whether option 1 was selected.
            addStudent(ids, names, grades, count, nextID); // Adds a new student.

        else if (choice == 2) // Checks whether option 2 was selected.
            displayStudents(ids, names, grades, count); // Displays the active records.

        else if (choice == 3) // Checks whether option 3 was selected.
            searchStudent(ids, names, grades, count); // Searches by student name.

        else if (choice == 4) // Checks whether option 4 was selected.
            updateGrade(names, grades, count); // Updates a student's grade.

        else if (choice == 5) // Checks whether option 5 was selected.
            showStatistics(names, grades, count); // Displays class statistics.

        else if (choice == 6) // Checks whether option 6 was selected.
            sortStudents(ids, names, grades, count); // Sorts records by grade.

        else if (choice == 7) // Checks whether option 7 was selected.
            deleteStudent(ids, names, grades, count); // Deletes a record by ID after confirmation.

        else if (choice == 9) { // Checks whether the user wants to save and continue.
            if (saveStudents(ids, names, grades, count)) // Attempts to save the active records.
                cout << "Records saved.\n"; // Confirms a successful save.
        } // Ends this block.

        else if (choice == 8) { // Checks whether the user wants to save and exit.
            if (saveStudents(ids, names, grades, count)) // Attempts to save before leaving.
                cout << "Saved. Goodbye!\n"; // Prints a farewell after a successful save.
            else // Runs when saving failed.
                choice = 0; // Resets the choice so the menu stays open.
        } // Ends this block.

    } while (choice != 8); // Repeats unless the choice is still 8 after saving.

    return 0; // Returns a normal exit status.
} // Ends this block.
