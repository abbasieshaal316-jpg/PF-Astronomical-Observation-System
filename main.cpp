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

// ========================================
// FUNCTION 4: binarySearchObservation()
// Assigned to: ESHAAL
// Eshaal will write her code here.
// ========================================

// ========================================
// FUNCTION 5: updateObservation()
// Assigned to: WAREESHA
// Wareesha will write her code here.
// ========================================

// ========================================
// FUNCTION 6: deleteObservation()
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
