#include "lab7.h"

void ClearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int GetValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cout << "Error: please enter an integer!" << endl;
            ClearInput();
        }
        else {
            ClearInput();
            return value;
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    //1
    cout << "\n= 1 =" << endl;
    vector<int> demo_data = { 10, 20, 30 };
    cout << "Print test: ";
    Print(demo_data, " | ");

    //2
    cout << "\n= 2 =" << endl;
    vector<int> numbers2 = InputNumbers();
    cout << "Control output: ";
    Print(numbers2, " ");
    cout << "Check result:" << endl;
    Task2(numbers2);

    //3
    cout << "\n= 3 =" << endl;
    vector<string> words3 = InputWords();
    if (words3.size() < 2) {
        cout << "At least 2 words are needed to find common letters." << endl;
    }
    else {
        cout << "Control output: ";
        Print(words3, " ");
        string common = Task3(words3);
        if (common.empty()) {
            cout << "No common letters found." << endl;
        }
        else {
            cout << "Common letters: " << common << endl;
        }
    }

    //4
    cout << "\n= 4 =" << endl;
    cout << "Enter words (space or Enter separated, enter any symbol to finish):" << endl;
    vector<string> words4 = InputWords();
    cout << "Control output: ";
    Print(words4, " ");
    cout << "Occurrence numbers:" << endl;
    Task4(words4);

    //5
    cout << "\n= 5 =" << endl;
    vector<int> test_v5 = { 1, 2, 3 };
    cout << "Original vector: ";
    Print(test_v5, " ");
    Duplicate(test_v5);
    cout << "Result after Duplicate: ";
    Print(test_v5, " ");

    //6
    cout << "\n= 6 =" << endl;
    vector<int> test_v6 = { -5, 3, 0, 7, -2, 8, -1, 4 };
    cout << "Original vector: ";
    Print(test_v6, " ");
    cout << "Positive numbers (Process):" << endl;
    Process(test_v6);

    //7
    cout << "\n= 7 =" << endl;
    vector<int> test_v7 = { 1, 1, 2, 2, 2, 3, 3, 4, 5, 5, 5, 6 };
    cout << "Original vector: ";
    Print(test_v7, " ");
    auto unique_end = Unique(test_v7.begin(), test_v7.end());
    test_v7.erase(unique_end, test_v7.end());
    cout << "Result after Unique: ";
    Print(test_v7, " ");

    //8
    cout << "\n= 8 =" << endl;
    vector<int> numbers8 = ReadNumbersFromFile("data.txt");

    if (numbers8.empty()) {
        cout << "File data.txt not found or empty." << endl;
        cout << "Creating test file data.txt..." << endl;
        ofstream testFile("data.txt");
        if (testFile.is_open()) {
            testFile << "10 25 8 42 15 8 30 7 8 19 12 8 5 33";
            testFile.close();
            cout << "File data.txt created with test data." << endl;
            numbers8 = ReadNumbersFromFile("data.txt");
        }
        else {
            cout << "Error: could not create file." << endl;
            cout << "Enter numbers manually:" << endl;
            numbers8 = InputNumbers();
        }
    }

    if (numbers8.empty()) {
        cout << "No data to process." << endl;
        return 1;
    }

    cout << "Control output: ";
    Print(numbers8, " ");

    int n = GetValidInt("Enter number n to search for: ");

    Task8Result result = Task8(numbers8, n);

    cout << "\n- 8 result -" << endl;

    //a.
    cout << "a) Number " << n << " occurs " << result.count_n << " time(s)." << endl;
    cout << "   Positions of number " << n << ": ";
    if (result.positions_n.empty()) {
        cout << "not found";
    }
    else {
        Print(result.positions_n, " ");
    }
    cout << endl;

    //b.
    cout << "\nb) Number of even elements: " << result.even_count << endl;
    cout << "   Number of odd elements: " << result.odd_count << endl;
    cout << " Positions of even elements: ";
    if (result.even_positions.empty()) {
        cout << "none";
    }
    else {
        Print(result.even_positions, " ");
    }
    cout << endl;
    cout << "   Sum of even elements: " << result.sum_even << endl;
    cout << "   Sum of all elements: " << result.sum_all << endl;
    if (result.even_count > result.odd_count) {
        cout << "   (Even count > Odd count) Result = sum of evens = " << result.result_sum << endl;
    }
    else {
        cout << "   (Odd count >= Even count) Result = sum of all = " << result.result_sum << endl;
    }

    //c.
    cout << "\nc) Original data: ";
    Print(result.original_data, " ");
    cout << "   Sorted data: ";
    Print(result.sorted_data, " ");

    //d.
    cout << "\nd) ";
    if (result.swapped_data.size() > 1) {
        cout << "After swapping first and last element: ";
        Print(result.swapped_data, " ");
    }
    else {
        cout << "Swap impossible (less than 2 elements)." << endl;
    }

    cin.get();
    return 0;
}