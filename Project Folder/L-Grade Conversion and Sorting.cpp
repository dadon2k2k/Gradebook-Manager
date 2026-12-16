char letterGrade(double grade) { // Converts a numeric grade to a letter.
    if (grade >= 90) return 'A'; // Returns A for grades of 90 or higher.
    if (grade >= 80) return 'B'; // Returns B for grades from 80 to below 90.
    if (grade >= 70) return 'C'; // Returns C for grades from 70 to below 80.
    if (grade >= 60) return 'D'; // Returns D for grades from 60 to below 70.
    return 'F'; // Returns F for grades below 60.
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
