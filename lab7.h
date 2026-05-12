#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <algorithm>
#include <fstream>
#include <iterator>
#include <limits>
#include <cctype>

using namespace std;

//1
template <typename Container>
void Print(const Container& container, const string& separator) {
    bool is_first = true;
    for (const auto& element : container) {
        if (!is_first) cout << separator;
        cout << element;
        is_first = false;
    }
    cout << endl;
}

//5
template <typename T>
void Duplicate(vector<T>& v) {
    size_t original_size = v.size();
    for (size_t i = 0; i < original_size; ++i) {
        v.push_back(v[i]);
    }
}

//6
template <typename Iter>
void PrintResults(Iter first, Iter last) {
    for (Iter it = first; it != last; ++it) {
        cout << *it << endl;
    }
}

template <typename T>
void Process(const vector<T>& data) {
    vector<T> filtered;
    copy_if(data.begin(), data.end(), back_inserter(filtered), [](const T& x) {
        return x > 0;
        });
    PrintResults(filtered.begin(), filtered.end());
}

//7
template <typename Iter>
Iter Unique(Iter first, Iter last) {
    if (first == last) return last;
    Iter write_pos = first;
    for (Iter read_pos = first + 1; read_pos != last; ++read_pos) {
        if (*read_pos != *write_pos) {
            ++write_pos;
            *write_pos = *read_pos;
        }
    }
    return ++write_pos;
}

//2
void Task2(const vector<int>& numbers);

//3
string Task3(const vector<string>& words);

//4
void Task4(const vector<string>& words);

//8
struct Task8Result {
    int count_n;
    vector<int> positions_n;
    int even_count;
    int odd_count;
    vector<int> even_positions;
    long long sum_even;
    long long sum_all;
    long long result_sum;
    vector<int> original_data;
    vector<int> sorted_data;
    vector<int> swapped_data;
};

Task8Result Task8(const vector<int>& numbers, int n);

vector<int> ReadNumbersFromFile(const string& filename);
vector<int> InputNumbers();
vector<string> InputWords();