/*

ASTRONOMY OBSERVATION ANALYZER


*/
#include <iostream>
#include <string>
#include <iomanip>

// ========================================
// FUNCTION 1: addObservation()
bool addObservation(Observation *records, int &recordCount, int maxRecords){
    if (records == nullptr|| recordCount < 0 || maxRecords <= 0){
     cout << "Invalid storage or record count.\n";
     return false;   
    }
    if (recordCount >= maxRecords){
        cout << "Cannot add more observations. Storage is full.\n";
        return  false;
    }
    Observation newRecord;
     while (true){
        newRecord.id = readIntInRange("Entre Observation ID:", MIN_OBSERVATION_ID, MAX_OBSERVATION_ID);
        int comparisonCount = 0;
        if(searchObservation(records, recordCount, newRecord.id, comparisonCount) == -1){
            break;
        }
        cout << "Duplicate ID. Entre a unique ID.\n";
     }
      while (true){
        cout << "Entre Object Name:";
        getline(cin, newRecord.objectName);

        if (newRecord.objectName.find_first_not_of("\t")!= string::npos){
            break;
        }
        cout << "Object Name cannot be empty.\n";
      }

      while (true){
        cout<< "Entre Object Type (Star, Planet, Galaxy, Nebula, Other):";
        getline(cin, newRecord.objectType);
        if (newRecord.objectType == "Star" || newRecord.objectType == "Planet" || newRecord.objectType == "Galaxy" || newRecord.objectType == "Nebula" || newRecord.objectType == "Other"){
            break;
        }
        cout << "Invalid object type. Please enter a valid type.\n";
      }
        while (true) {
        cout << "Enter Observation Date (YYYY-MM-DD): ";
        getline(cin, newRecord.observationDate);

        if (newRecord.observationDate.length() == 10 &&
            newRecord.observationDate[4] == '-' &&
            newRecord.observationDate[7] == '-') {

            string yearText = newRecord.observationDate.substr(0, 4);
            string monthText = newRecord.observationDate.substr(5, 2);
            string dayText = newRecord.observationDate.substr(8, 2);

            bool digitsOnly = true;

            for (int i = 0; i < 10; i++) {
                if (i != 4 && i != 7 &&
                    (newRecord.observationDate[i] < '0' ||
                     newRecord.observationDate[i] > '9')) {
                    digitsOnly = false;
                    break;
                }
            }

            if (digitsOnly) {
                int year = 0;
                int month = 0;
                int day = 0;

                stringstream(yearText) >> year;
                stringstream(monthText) >> month;
                stringstream(dayText) >> day;

                bool leapYear =
                    (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

                int daysInMonth = 31;

                if (month == 4 || month == 6 ||
                    month == 9 || month == 11) {
                    daysInMonth = 30;
                }
                else if (month == 2) {
                    daysInMonth = leapYear ? 29 : 28;
                }

                if (year >= MIN_YEAR && year <= MAX_YEAR &&
                    month >= 1 && month <= 12 &&
                    day >= 1 && day <= daysInMonth) {
                    break;
                }
            }
        }

        cout << "Invalid date. Enter a valid YYYY-MM-DD date.\n";
    }

    newRecord.duration = readPositiveInt(
        "Enter Observation Duration (minutes): "
    );

    while (true) {
        cout << "Enter Visibility (Excellent/Good/Average/Poor): ";
        getline(cin, newRecord.visibility);

        if (newRecord.visibility == "Excellent" ||
            newRecord.visibility == "Good" ||
            newRecord.visibility == "Average" ||
            newRecord.visibility == "Poor") {
            break;
        }

        cout << "Invalid visibility level. Try again.\n";
    }

    while (true) {
        cout << "Enter Observer Name: ";
        getline(cin, newRecord.observerName);

        if (newRecord.observerName.find_first_not_of(" \t") != string::npos) {
            break;
        }

        cout << "Observer Name cannot be empty.\n";
    }

    newRecord.apparentMagnitude = readFloatValue(
        "Enter Apparent Magnitude: "
    );

    *(records + recordCount) = newRecord;

    recordCount++;

    cout << "\nObservation added successfully.\n";

    return true;
}

// ========================================

// ========================================
// FUNCTION 2: displayObservations()
// Assigned to: FAIQ
// Faiq will write his code here.
// ========================================
void displayObservations(Observation*records, int recordCount){
    if (recordCount == 0){
    cout << "No Observations to Display." ;
    return ;
}
cout << "\n\t\t\tASTRONOMICAL OBSERVATIONS\n";
cout << "---------------------------------------------------------------------------------------------\n";
cout << left << setw(5) << "ID"<< setw(16) << "Object Name" << setw(14) << "Object Type" << setw(14) << "Date"  << setw(11) << "Duration"<< setw(13) << "Visibility"<< setw(16) << "Observer"<< setw(10) << "Magnitude" << endl ;
cout << "---------------------------------------------------------------------------------------------\n";
for (int i =0; i <recordCount; i++)
    {
        cout << left << setw(5)  << records[i].id<< setw(16) << records[i].objectName<< setw(14) << records[i].objectType<< setw(14) << records[i].observationDate<< setw(11) << records[i].duration<< setw(13) << records[i].visibility<< setw(16) << records[i].observerName<< setw(10) << records[i].apparentMagnitude<< endl;
    }

cout << "---------------------------------------------------------------------------------------------\n";
}


// ========================================
// FUNCTION 3: searchObservation()
// Assigned to: ESHAAL
// Eshaal will write her code here.
// ========================================
int searchObservation(Observation*records, int recordCount, int targetID, int &comparisonCount)
{
    comparisonCount = 0;
    for (int i = 0; i < recordCount; i++)
    {
        comparisonCount++;
        if (records[i].id == targetID)
        {
            cout << "Observation found!" << endl;
            return i;
        }
    }
    cout << "Observation not found!" << endl;
    return -1;
}

// ========================================
// FUNCTION 4: binarySearchObservation()
// Assigned to: ESHAAL
// Eshaal will write her code here.
// ========================================
int binarySearchObservation(Observation *records, int recordCount, int targetID, int &comparisonCount)
{
    comparisonCount = 0;
    int low = 0;
    int high = recordCount - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        comparisonCount++;
        if (records[mid].id == targetID)
        {
            cout << "Observation found!" << endl;
            return mid;
        }
        comparisonCount++;
        if (records[mid].id < targetID)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    cout << "Observation not found!" << endl;
    return -1;
}
// ========================================

// Part 5 :Wareesha 
//=========================



//=========================
//Part 6:Areeb
bool deleteObservation(Observation *records, int &recordCount, int targetID)
{
    if (recordCount == 0)
    {
        cout << "No observations to delete" << endl;
        return false;
    }
    int comparisonCount = 0;
    int index = searchObservation(records, recordCount, targetID, comparisonCount);
    if (index == -1)
    {
        cout << "Observation not found!" << endl;
        return false;
    }
    for (int i = index; i < recordCount - 1; i++)
    {
        records[i] = records[i + 1];
    }
    recordCount--;
    cout << "Observation deleted successfully!" << endl;
    return true;
}

// ========================================
// FUNCTION 7: sortObservations()
// Assigned to: ABU BAKAR
// Abu Bakar will write his code here.
// ========================================

// ========================================
// FUNCTION 8: objectWiseAnalysis()
// Assigned to: WAREESHA
// Wareesha will write her code here.
// ========================================

// ========================================
// FUNCTION 9: visibilityAnalysis()
// Assigned to: FAIQ
// Faiq will write his code here.
// ========================================
void visibilityAnalysis(Observation*records, int recordCount){
    if (recordCount == 0){
        cout << "No Observation to Analyze" ;
        return ;
    }
    int excellentcount=0;
    int goodcount=0;
    int averagecount=0;
    int poorcount=0;
    for (int i=0; i<recordCount; i++){
        if(records[i].visibility == "Excellent"){
            excellentcount++;
        }
        else if (records[i].visibility == "Good"){
            goodcount++;
        }
        else if (records[i].visibility == "Average"){
            averagecount++;
        }
        else if (records[i].visibility == "Poor"){
            poorcount++;
        }
        else{
            cout << "Invalid visibility" << endl;
        }

    }

    cout << "========================================\n";
    cout << "\n         Visibility Analysis:         \n";
    cout << "========================================\n";
    cout << "Visibility Level      Total Observations\n";
    cout << "----------------------------------------\n";
    cout << "Excellent:" <<         excellentcount<<endl;
    cout << "Good:" <<              goodcount <<    endl;
    cout << "Average:" <<           averagecount << endl;
    cout << "Poor:" <<              poorcount <<    endl;
    cout << "----------------------------------------\n";
    cout << "Total Observations:" << recordCount << endl;
    cout << "========================================\n";

}
// ========================================
// FUNCTION 10: generateStatistics()
// Assigned to: ESHAAL
// Eshaal will write her code here.
// ========================================

// ========================================
// FUNCTION 11: generateBarChart()
void generateBarChart(string *labels, int *counts, int categoryCount)
{
    if (categoryCount == 0)
    {
        return;
    }
    for (int i = 0; i < categoryCount; i++)
    {
        cout << labels[i] << ": ";
        for (int j = 0; j < counts[i]; j++)
        {
            cout << "*";
        }
        cout << " (" << counts[i] << ")" << endl;
    }
}
// ========================================

// ========================================
// FUNCTION 12: compareSearchAlgorithms()
// Assigned to: FAIQ
void compareSearchAlgorithms(){
    const int MAX_TEST_RECORDS = 100;
    Observation *testRecords = new Observation[MAX_TEST_RECORDS];
    for (int i = 0; i < MAX_TEST_RECORDS; i++){
        testRecords[i].id = i + 1;
    }
    int testSizes[3] = {10, 50, 100};
     cout << "\n============================================\n";
    cout << "       SEARCH ALGORITHM COMPARISON\n";
    cout << "============================================\n";
    for (int i = 0; i < 3; i++){
        int recordCount = testSizes[i];
        int targetID = recordCount;
        int linearComparisons = 0;
        int binaryComparisons = 0;
        searchObservation(
            testRecords,
            recordCount,
            targetID,
            linearComparisons
        );
        binarySearchObservation(
            testRecords,
            recordCount,
            targetID,
            binaryComparisons
        );
        cout << "\nRecords Tested: " << recordCount << endl;
        cout << "Target ID: " << targetID << endl;
        cout << "Linear Search Comparisons: " << linearComparisons << endl;
        cout << "Binary Search Comparisons: " << binaryComparisons << endl;
        cout << "--------------------------------------------\n";
    }
    cout << "\n============================================\n";
    delete[] testRecords;
}

// ========================================

// ========================================
// FUNCTION 13: saveToFile()
// Assigned to: ABU BAKAR
// Abu Bakar will write his code here.
// ========================================

// ========================================
// FUNCTION 14: loadFromFile()
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <cmath>
bool loadFromFile(Observation *records, int &recordCount,
                  int maxRecords, const string &fileName)
{
    ifstream inFile(fileName);

    if (!inFile.is_open())
    {
        error_code ec;

        if (!filesystem::exists(fileName, ec) && !ec)
        {
            recordCount = 0;
            return true;
        }

        cout << "Unable to open file!" << endl;
        return false;
    }

    string line;
    string extra;
    Observation temp;

    int validCount = 0;
    int loadedCount = 0;

    // First pass: validation and second pass: loading

    for (int pass = 1; pass <= 2; pass++)
    {
        int lineNumber = 0;

        while (getline(inFile, line))
        {
            lineNumber++;

            istringstream row(line);

            // Extract all eight fields

            if (!(row >> temp.id
                      >> quoted(temp.objectName)
                      >> quoted(temp.objectType)
                      >> temp.observationDate
                      >> temp.duration
                      >> temp.visibility
                      >> quoted(temp.observerName)
                      >> temp.apparentMagnitude))
            {
                cout << "Invalid record at line "
                     << lineNumber << endl;
                return false;
            }

            // Check for extra fields

            if (row >> extra)
            {
                cout << "Extra fields found!" << endl;
                return false;
            }

            // Validate ID, duration, names and magnitude

            if (temp.id <= 0 || temp.duration <= 0 ||
                temp.objectName.find_first_not_of(" \t") == string::npos ||
                temp.objectType.find_first_not_of(" \t") == string::npos ||
                temp.observerName.find_first_not_of(" \t") == string::npos ||
                !isfinite(temp.apparentMagnitude))
            {
                cout << "Invalid observation data!" << endl;
                return false;
            }

            // Validate visibility

            if (temp.visibility != "Excellent" &&
                temp.visibility != "Good" &&
                temp.visibility != "Average" &&
                temp.visibility != "Poor")
            {
                cout << "Invalid visibility!" << endl;
                return false;
            }

            // Validate date format

            string date = temp.observationDate;

            if (date.length() != 10 ||
                date[4] != '-' || date[7] != '-')
            {
                cout << "Invalid date format!" << endl;
                return false;
            }

            for (int i = 0; i < 10; i++)
            {
                if (i == 4 || i == 7)
                {
                    continue;
                }

                if (date[i] < '0' || date[i] > '9')
                {
                    cout << "Invalid date!" << endl;
                    return false;
                }
            }

            int year = stoi(date.substr(0, 4));
            int month = stoi(date.substr(5, 2));
            int day = stoi(date.substr(8, 2));

            if (year <= 0 || month < 1 || month > 12)
            {
                cout << "Invalid year or month!" << endl;
                return false;
            }

            int daysInMonth[12] =
            {
                31, 28, 31, 30, 31, 30,
                31, 31, 30, 31, 30, 31
            };

            // Check for leap year

            if (year % 400 == 0 ||
                (year % 4 == 0 && year % 100 != 0))
            {
                daysInMonth[1] = 29;
            }

            if (day < 1 || day > daysInMonth[month - 1])
            {
                cout << "Invalid day!" << endl;
                return false;
            }

            // First pass: count valid observations

            if (pass == 1)
            {
                validCount++;
            }

            // Second pass: load observations

            else
            {
                if (loadedCount >= maxRecords)
                {
                    cout << "Array capacity exceeded!" << endl;
                    return false;
                }

                // Check for duplicate IDs

                for (int i = 0; i < loadedCount; i++)
                {
                    if (records[i].id == temp.id)
                    {
                        cout << "Duplicate ID found!" << endl;
                        return false;
                    }
                }

                records[loadedCount] = temp;
                loadedCount++;
            }
        }

        // Check for file reading errors

        if (inFile.bad() || !inFile.eof())
        {
            cout << "File reading error!" << endl;
            return false;
        }

        // After first pass, check capacity and reset file

        if (pass == 1)
        {
            if (validCount > maxRecords)
            {
                cout << "Insufficient array capacity!" << endl;
                cout << "Required capacity: "
                     << validCount << endl;
                return false;
            }

            inFile.clear();
            inFile.seekg(0);

            if (inFile.fail())
            {
                cout << "Unable to reset file!" << endl;
                return false;
            }
        }
    }

    // Verify complete loading

    if (loadedCount != validCount)
    {
        cout << "Incomplete file loading!" << endl;
        return false;
    }

    // Close the file

    inFile.clear();
    inFile.close();

    if (inFile.fail())
    {
        cout << "Error closing file!" << endl;
        return false;
    }

    // Update the original record count

    recordCount = loadedCount;

    cout << recordCount
         << " observations loaded successfully!" << endl;

    return true;
}
// ========================================

// ========================================
// FUNCTION 15: mainMenu()
// Assigned to: WAREESHA
// Wareesha will write her code here.
// ========================================

// ========================================
// MAIN FUNCTION
// ========================================

int main()
{
return 0;
}
