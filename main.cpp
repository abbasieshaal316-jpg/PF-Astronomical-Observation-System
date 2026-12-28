/*
ASTRONOMY OBSERVATION ANALYZER
*/
#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cmath>
#include <filesystem>
#include <limits>
using namespace std;
// Function Prototypes
struct Observation
{
    int id;
    string objectName;
    string objectType;
    string observationDate;
    int duration;
    string visibility;
    string observerName;
    float apparentMagnitude;
};

const int MIN_OBSERVATION_ID = 1;
const int MAX_OBSERVATION_ID = 999999;

const int MIN_YEAR = 1900;
const int MAX_YEAR = 2100;

// Helper Function 1: Integer Input Validation
int readIntInRange(string message, int minValue, int maxValue)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (value >= minValue && value <= maxValue)
            {
                return value;
            }
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Invalid input. Please try again.\n";
    }
}


// Helper Function 2: Positive Integer Input
int readPositiveInt(string message)
{
    return readIntInRange(
        message,
        1,
        numeric_limits<int>::max()
    );
}


// Helper Function 3: Float Input Validation
float readFloatValue(string message)
{
    float value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (isfinite(value))
            {
                return value;
            }
        }
        else
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Invalid input. Please enter a valid number.\n";
    }
}

bool addObservation(Observation *records, int &recordCount, int maxRecords);

void displayObservations(Observation *records, int recordCount);

int searchObservation(Observation *records, int recordCount,
                      int targetID, int &comparisonCount);

int binarySearchObservation(Observation *records, int recordCount,
                            int targetID, int &comparisonCount);

bool updateObservation(Observation *records, int recordCount, int targetID);

bool deleteObservation(Observation *records, int &recordCount, int targetID);

void sortObservations(Observation *records, int recordCount);

void objectWiseAnalysis(Observation *records, int recordCount);

void visibilityAnalysis(Observation *records, int recordCount);

void generateStatistics(Observation *records, int recordCount);

void generateBarChart(string *labels, int *counts, int categoryCount);

void compareSearchAlgorithms();

void saveToFile(Observation *records, int recordCount, const string &fileName);

bool loadFromFile(Observation *records, int &recordCount,
                  int maxRecords, const string &fileName);

void mainMenu(Observation *records, int &recordCount,
              int maxRecords, const string &fileName);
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
bool updateObservation(Observation *records, int recordCount, int targetID)
{
    int comparisonCount = 0;
    int index = searchObservation(records, recordCount, targetID, comparisonCount);
    if (index == -1)
    {
        return false;
    }
    Observation updatedRecord[1];
    int tempCount = 0;
    cout << "\nEnter updated observation details:\n";
    if (!addObservation(updatedRecord, tempCount, 1))
    {
        return false;
    }
    for (int i = 0; i < recordCount; i++)
    {
        if (i != index && records[i].id == updatedRecord[0].id)
        {
            cout << "Duplicate observation ID!" << endl;
            return false;
        }
    }
    records[index] = updatedRecord[0];
    cout << "Observation updated successfully!" << endl;
    return true;
}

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
void sortObservations(Observation* records, int recordCount) {

    if (records == nullptr || recordCount < 2) {
        return;
    }

    for (int i = 0; i < recordCount - 1; i++) {

        bool swapped = false;

        for (int j = 0; j < recordCount - i - 1; j++) {

            if ((records + j)->id > (records + j + 1)->id) {

                Observation temp = *(records + j);

                *(records + j) = *(records + j + 1);

                *(records + j + 1) = temp;

                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }

    cout << "Observations sorted successfully by ID.\n";
}
// ========================================

// ========================================
// FUNCTION 8: objectWiseAnalysis()
// Assigned to: WAREESHA
// Wareesha will write her code here.
// ========================================
void objectWiseAnalysis(Observation *records, int recordCount)
{
    if (recordCount == 0)
    {
        cout << "No observations to analyze." << endl;
        return;
    }
    const int categoryCount = 5;
    string labels[categoryCount] = {"Star", "Planet", "Galaxy", "Nebula", "Other"};
    int counts[categoryCount] = {0};
    long long totalDuration[categoryCount] = {0};
    for (int i = 0; i < recordCount; i++)
    {
        for (int j = 0; j < categoryCount; j++)
        {
            if (records[i].objectType == labels[j])
            {
                counts[j]++;
                totalDuration[j] += records[i].duration;
                break;
            }
        }
    }
    cout << "\n========== OBJECT WISE ANALYSIS ==========\n";
    cout << left << setw(15) << "Object Type" << setw(10) << "Count"
         << setw(18) << "Avg. Duration" << setw(15) << "Percentage" << endl;
    cout << "----------------------------------------------------------\n";
    for (int i = 0; i < categoryCount; i++)
    {
        double percentage = counts[i] * 100.0 / recordCount;
        double averageDuration = 0;
        if (counts[i] > 0)
        {
            averageDuration = static_cast<double>(totalDuration[i]) / counts[i];
        }
        cout << left << setw(15) << labels[i] << setw(10) << counts[i]
             << fixed << setprecision(2) << setw(18) << averageDuration
             << percentage << "%" << endl;
    }
    cout << "Total Observations: " << recordCount << endl;
    cout << "\nObject Wise Bar Chart:\n";
    generateBarChart(labels, counts, categoryCount);
}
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
void generateStatistics(Observation *records, int recordCount)
{
    if (recordCount == 0)
    {
        cout << "No observations available." << endl;
        return;
    }
    long long totalDuration = 0;
    double totalMagnitude = 0;
    int longestIndex = 0;
    int shortestIndex = 0;
    int brightestIndex = 0;
    int faintestIndex = 0;
    for (int i = 0; i < recordCount; i++)
    {
        totalDuration += records[i].duration;
        totalMagnitude += records[i].apparentMagnitude;
        if (records[i].duration > records[longestIndex].duration)
        {
            longestIndex = i;
        }
        if (records[i].duration < records[shortestIndex].duration)
        {
            shortestIndex = i;
        }
        if (records[i].apparentMagnitude < records[brightestIndex].apparentMagnitude)
        {
            brightestIndex = i;
        }
        if (records[i].apparentMagnitude > records[faintestIndex].apparentMagnitude)
        {
            faintestIndex = i;
        }
    }
    double averageDuration = static_cast<double>(totalDuration) / recordCount;
    double averageMagnitude = totalMagnitude / recordCount;
    cout << "\n========================================\n";
    cout << "       OBSERVATION STATISTICS\n";
    cout << "========================================\n";
    cout << fixed << setprecision(2);
    cout << "Total Observations: " << recordCount << endl;
    cout << "Total Duration: " << totalDuration << " minutes" << endl;
    cout << "Average Duration: " << averageDuration << " minutes" << endl;
    cout << "Longest Observation: " << records[longestIndex].objectName
         << " (" << records[longestIndex].duration << " minutes)" << endl;
    cout << "Shortest Observation: " << records[shortestIndex].objectName
         << " (" << records[shortestIndex].duration << " minutes)" << endl;
    cout << "Average Apparent Magnitude: " << averageMagnitude << endl;
    cout << "Brightest Object: " << records[brightestIndex].objectName
         << " (" << records[brightestIndex].apparentMagnitude << ")" << endl;
    cout << "Faintest Object: " << records[faintestIndex].objectName
         << " (" << records[faintestIndex].apparentMagnitude << ")" << endl;
    cout << "========================================\n";
}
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
bool saveToFile(Observation* records, int recordCount, const string& fileName) {

    if (recordCount < 0 || (recordCount > 0 && records == nullptr)) {
        cout << "Invalid data. File could not be saved.\n";
        return false;
    }

    ofstream outFile(fileName);

    if (!outFile.is_open()) {
        cout << "Unable to open file for saving.\n";
        return false;
    }

    outFile << setprecision(numeric_limits<float>::max_digits10);

    for (int i = 0; i < recordCount; i++) {

        outFile << (records + i)->id << '\n';
        outFile << (records + i)->objectName << '\n';
        outFile << (records + i)->objectType << '\n';
        outFile << (records + i)->observationDate << '\n';
        outFile << (records + i)->duration << '\n';
        outFile << (records + i)->visibility << '\n';
        outFile << (records + i)->observerName << '\n';
        outFile << (records + i)->apparentMagnitude << '\n';

        if (!outFile) {
            outFile.close();
            cout << "Error occurred while writing data.\n";
            return false;
        }
    }

    outFile.flush();

    if (!outFile) {
        outFile.close();
        cout << "Error occurred while saving data.\n";
        return false;
    }

    outFile.close();

    if (outFile.fail()) {
        cout << "File could not be closed properly.\n";
        return false;
    }

    cout << "Observations saved successfully.\n";
    return true;
}
// ========================================

// ========================================
// FUNCTION 14: loadFromFile()
bool loadFromFile(Observation *records, int &recordCount,
                  int maxRecords, const string &fileName)
{
    ifstream inFile(fileName);

    if (!inFile.is_open())
    {
        error_code ec;

        if (!std::filesystem::exists(fileName, ec) && !ec)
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

void mainMenu(Observation *records, int &recordCount, int maxRecords, const string &fileName)
{
    int choice, targetID, comparisonCount = 0, index;

    do
    {
        cout << "\n========================================\n";
        cout << "     ASTRONOMY OBSERVATION ANALYZER\n";
        cout << "========================================\n";
        cout << "1. Add Observation\n";
        cout << "2. Display Observations\n";
        cout << "3. Linear Search\n";
        cout << "4. Binary Search\n";
        cout << "5. Update Observation\n";
        cout << "6. Delete Observation\n";
        cout << "7. Sort Observations\n";
        cout << "8. Object Wise Analysis\n";
        cout << "9. Visibility Analysis\n";
        cout << "10. Generate Statistics\n";
        cout << "11. Generate Bar Chart\n";
        cout << "12. Compare Search Algorithms\n";
        cout << "13. Save to File\n";
        cout << "14. Load from File\n";
        cout << "0. Exit\n";
        cout << "========================================\n";

        choice = readIntInRange("Enter your choice: ", 0, 14);

        switch (choice)
        {
            case 1:
                addObservation(records, recordCount, maxRecords);
                break;

            case 2:
                displayObservations(records, recordCount);
                break;

            case 3:
                if (recordCount == 0)
                {
                    cout << "No observations available.\n";
                    break;
                }

                comparisonCount = 0;

                targetID = readIntInRange("Enter Observation ID: ",
                                          MIN_OBSERVATION_ID, MAX_OBSERVATION_ID);

                index = searchObservation(records, recordCount, targetID, comparisonCount);

                if (index != -1)
                {
                    displayObservations(records + index, 1);
                }
                else
                {
                    cout << "Observation not found.\n";
                }

                cout << "Comparisons: " << comparisonCount << endl;
                break;

            case 4:
                if (recordCount == 0)
                {
                    cout << "No observations available.\n";
                    break;
                }

                // Sort records by ID before binary search
                for (int i = 0; i < recordCount - 1; i++)
                {
                    for (int j = 0; j < recordCount - i - 1; j++)
                    {
                        if (records[j].id > records[j + 1].id)
                        {
                            swap(records[j], records[j + 1]);
                        }
                    }
                }

                comparisonCount = 0;

                targetID = readIntInRange("Enter Observation ID: ",
                                          MIN_OBSERVATION_ID, MAX_OBSERVATION_ID);

                index = binarySearchObservation(records, recordCount, targetID, comparisonCount);

                if (index != -1)
                {
                    displayObservations(records + index, 1);
                }
                else
                {
                    cout << "Observation not found.\n";
                }

                cout << "Comparisons: " << comparisonCount << endl;
                break;

            case 5:
                if (recordCount == 0)
                {
                    cout << "No observations available.\n";
                    break;
                }

                targetID = readIntInRange("Enter ID to update: ",
                                          MIN_OBSERVATION_ID, MAX_OBSERVATION_ID);

                updateObservation(records, recordCount, targetID);
                break;

            case 6:
                if (recordCount == 0)
                {
                    cout << "No observations available.\n";
                    break;
                }

                targetID = readIntInRange("Enter ID to delete: ",
                                          MIN_OBSERVATION_ID, MAX_OBSERVATION_ID);

                deleteObservation(records, recordCount, targetID);
                break;

            case 7:
                sortObservations(records, recordCount);
                break;

            case 8:
                objectWiseAnalysis(records, recordCount);
                break;

            case 9:
                visibilityAnalysis(records, recordCount);
                break;

            case 10:
                generateStatistics(records, recordCount);
                break;

            case 11:
            {
                if (recordCount == 0)
                {
                    cout << "No observations available.\n";
                    break;
                }

                string labels[4] = {"Excellent", "Good", "Average", "Poor"};
                int counts[4] = {0};

                for (int i = 0; i < recordCount; i++)
                {
                    for (int j = 0; j < 4; j++)
                    {
                        if (records[i].visibility == labels[j])
                        {
                            counts[j]++;
                            break;
                        }
                    }
                }

                cout << "\nVisibility Bar Chart:\n";
                generateBarChart(labels, counts, 4);
                break;
            }

            case 12:
                compareSearchAlgorithms();
                break;

            case 13:
                saveToFile(records, recordCount, fileName);
                break;

            case 14:
                loadFromFile(records, recordCount, maxRecords, fileName);
                break;

            case 0:
                cout << "Exiting program. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}


int main()
{
    int maxRecords;
    int recordCount = 0;

    string fileName = "observations.txt";

    cout << "========================================\n";
    cout << "   ASTRONOMY OBSERVATION ANALYZER\n";
    cout << "========================================\n";

    maxRecords = readIntInRange(
        "Enter maximum number of observations: ",
        1,
        1000
    );

    // Allocate dynamic memory
    Observation *records = new Observation[maxRecords];

    // Call the main menu
    mainMenu(records, recordCount, maxRecords, fileName);

    // Release allocated memory
    delete[] records;
    records = nullptr;

    cout << "\nMemory released successfully.\n";
    cout << "Program terminated successfully.\n";

    return 0;
}
