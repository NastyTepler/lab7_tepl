#include "lab7.h"

//2
void Task2(const vector<int>& numbers) {
    set<int> seen_numbers;
    for (int current_number : numbers) {
        if (seen_numbers.count(current_number) > 0) {
            cout << "YES" << endl;
        }
        else {
            cout << "NO" << endl;
            seen_numbers.insert(current_number);
        }
    }
}

//3
string Task3(const vector<string>& words) {
    if (words.size() < 2) {
        return "";
    }

    set<char> common_chars;
    bool is_first_word = true;

    for (const auto& word : words) {
        set<char> current_chars;
        for (char c : word) {
            current_chars.insert(tolower(c));
        }

        if (is_first_word) {
            common_chars = current_chars;
            is_first_word = false;
        }
        else {
            set<char> temp_common;
            for (char c : current_chars) {
                if (common_chars.count(c)) {
                    temp_common.insert(c);
                }
            }
            common_chars = temp_common;
        }
    }

    string result;
    for (char c : common_chars) {
        result += c;
    }
    return result;
}

//4
void Task4(const vector<string>& words) {
    map<string, int> word_counter;
    for (const string& input_word : words) {
        word_counter[input_word]++;
        cout << word_counter[input_word] << endl;
    }
}

//8
Task8Result Task8(const vector<int>& numbers, int n) {
    Task8Result result;
    result.original_data = numbers;
    result.sorted_data = numbers;
    result.swapped_data = numbers;

    //a.
    result.count_n = count(numbers.begin(), numbers.end(), n);

    auto search_it = numbers.begin();
    while ((search_it = find(search_it, numbers.end(), n)) != numbers.end()) {
        result.positions_n.push_back(distance(numbers.begin(), search_it));
        ++search_it;
    }

    //b.
    result.even_count = count_if(numbers.begin(), numbers.end(), [](int x) {
        return x % 2 == 0;
        });
    result.odd_count = numbers.size() - result.even_count;

    for (size_t i = 0; i < numbers.size(); ++i) {
        if (numbers[i] % 2 == 0) {
            result.even_positions.push_back(i);
        }
    }

    result.sum_all = 0;
    result.sum_even = 0;
    for (int x : numbers) {
        result.sum_all += x;
        if (x % 2 == 0) {
            result.sum_even += x;
        }
    }

    if (result.even_count > result.odd_count) {
        result.result_sum = result.sum_even;
    }
    else {
        result.result_sum = result.sum_all;
    }

    //c.
    sort(result.sorted_data.begin(), result.sorted_data.end());

    //d.
    if (result.swapped_data.size() > 1) {
        swap(result.swapped_data.front(), result.swapped_data.back());
    }

    return result;
}

vector<int> ReadNumbersFromFile(const string& filename) {
    vector<int> numbers;
    ifstream data_file(filename);
    if (!data_file.is_open()) {
        return numbers;
    }
    int file_value;
    while (data_file >> file_value) {
        numbers.push_back(file_value);
    }
    data_file.close();
    return numbers;
}

vector<int> InputNumbers() {
    vector<int> numbers;
    cout << "Enter integers (press Enter, then Ctrl+D to finish):" << endl;
    int current_number;
    while (cin >> current_number) {
        numbers.push_back(current_number);
    }
    cin.clear();
    cin.ignore(1000, '\n');
    return numbers;
}

vector<string> InputWords() {
    vector<string> words;
    cout << "Enter words (one per line). Empty line finishes input:" << endl;
    string temp_word;
    while (getline(cin, temp_word) && !temp_word.empty()) {
        words.push_back(temp_word);
    }
    return words;
}