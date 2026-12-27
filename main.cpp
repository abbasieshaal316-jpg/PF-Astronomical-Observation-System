/*

ASTRONOMY OBSERVATION ANALYZER


*/

// ========================================
// FUNCTION 1: addObservation()
// Assigned to: ABU BAKAR
// Abu Bakar will write his code here.
// ========================================

// ========================================
// FUNCTION 2: displayObservations()
// Assigned to: FAIQ
// Faiq will write his code here.
// ========================================

// ========================================
// FUNCTION 3: searchObservation()
// Assigned to: ESHAAL
// Eshaal will write her code here.
// ========================================
int searchObservation(Observation *records, int recordCount, int targetID, int &comparisonCount)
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
        else if (records[mid].id < targetID)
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
// FUNCTION 5: updateObservation()
// Assigned to: WAREESHA
// Wareesha will write her code here.
// ========================================

// ========================================
// FUNCTION 6: deleteObservation()
// Assigned to: AREEB
// Areeb will write his code here.
// ========================================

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

// ========================================
// FUNCTION 10: generateStatistics()
// Assigned to: ESHAAL
// Eshaal will write her code here.
// ========================================

// ========================================
// FUNCTION 11: generateBarChart()
// Assigned to: AREEB
// Areeb will write his code here.
// ========================================

// ========================================
// FUNCTION 12: compareSearchAlgorithms()
// Assigned to: FAIQ
// Faiq will write his code here.
// ========================================

// ========================================
// FUNCTION 13: saveToFile()
// Assigned to: ABU BAKAR
// Abu Bakar will write his code here.
// ========================================

// ========================================
// FUNCTION 14: loadFromFile()
// Assigned to: AREEB
// Areeb will write his code here.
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
