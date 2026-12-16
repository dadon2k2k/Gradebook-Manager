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
