// Для завдання з лабораторної роботи № 5 виконати обробку
// виняткових ситуацій з використанням класу Exception.
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

class Exception {
public:
    explicit Exception(int error_code);
};

Exception::Exception(int error_code) {
    switch (error_code) {
        case 1:
            cout << "Error in division by 0" << endl;
            break;
        case 2:
            cout << "Error allocation of dynamic memory" << endl;
            break;
        case 3:
            cout << "Error couldn't open file" << endl;
            break;
        default:
            cout << "Unknown error" << endl;
            break;
    }
}

class DynamicArray {
    double* data;
    int size;

public:
    explicit DynamicArray(int a);
    DynamicArray(const DynamicArray& other);
    ~DynamicArray();

    void input();
    void output() const;
    DynamicArray& operator=(const DynamicArray& other);
    friend ostream& operator<<(ostream& s, const DynamicArray& a);
    friend istream& operator>>(istream& s, DynamicArray& a);
};

DynamicArray::DynamicArray(int a) {
    size = a;
    try {
        data = new double[size];
    } catch (const bad_alloc&) {
        throw Exception(2);
    }
}

DynamicArray::DynamicArray(const DynamicArray& other) {
    data = nullptr;
    size = other.size;
    try {
        data = new double[size];
    } catch (const bad_alloc&) {
        throw Exception(2);
    }

    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }

    double* new_data = nullptr;
    try {
        new_data = new double[other.size];
    } catch (const bad_alloc&) {
        throw Exception(2);
    }

    for (int i = 0; i < other.size; i++) {
        new_data[i] = other.data[i];
    }

    delete[] data;
    data = new_data;
    size = other.size;
    return *this;
}

ostream& operator<<(ostream& stream, const DynamicArray& a) {
    stream << a.size << '\n';
    for (int i = 0; i < a.size; i++) {
        stream << a.data[i] << ' ';
    }
    stream << '\n';
    return stream;
}

istream& operator>>(istream& s, DynamicArray& a) {
    int n;
    s >> n;

    double* new_data = nullptr;
    try {
        new_data = new double[n];
    } catch (const bad_alloc&) {
        throw Exception(2);
    }

    for (int i = 0; i < n; i++) {
        s >> new_data[i];
    }

    delete[] a.data;
    a.data = new_data;
    a.size = n;
    return s;
}

void DynamicArray::input() {
    cout << "Enter " << size << " numbers:" << endl;
    for (int i = 0; i < size; i++) {
        cin >> data[i];
    }
    cout << "Array filled successfully!" << endl;
}

void DynamicArray::output() const {
    cout << "Array data:" << endl;
    cout << *this;
}

int main() {
    int action = 0;
    int choose = 0;
    const string file_path = "array.txt";
    DynamicArray* arr1 = nullptr;
    DynamicArray* arr2 = nullptr;
    do {
        cout << "\n=== DynamicArray Menu ===" << endl;
        cout << "1. Create array" << endl;
        cout << "2. Input array (>>)" << endl;
        cout << "3. Output array (<<)" << endl;
        cout << "4. Assignment (=)" << endl;
        cout << "5. Save to file (<<)" << endl;
        cout << "6. Load from file (>>)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose action: ";
        cin >> action;
        try {
            switch (action) {
                case 1: {
                    int size_of_array = 0;
                    cout << "Enter size of array: ";
                    cin >> size_of_array;
                    delete arr1;
                    arr1 = new DynamicArray(size_of_array);
                    cout << "Array created!" << endl;
                    break;
                }
                case 2: {
                    if (arr1 == nullptr) {
                        cout << "Array 1 is not created yet." << endl;
                        break;
                    }
                    arr1->input();
                    break;
                }
                case 3: {
                    if (arr1 == nullptr) {
                        cout << "Array 1 is not created yet." << endl;
                        break;
                    }
                    arr1->output();
                    break;
                }
                case 4: {
                    if (arr1 == nullptr) {
                        cout << "Array 1 is not created yet." << endl;
                        break;
                    }

                    if (arr2 == nullptr) {
                        arr2 = new DynamicArray(*arr1);
                    } else {
                        *arr2 = *arr1;
                    }
                    cout << "Array copied successfully!" << endl;
                    break;
                }
                case 5: {
                    cout << "Save to file:" << endl;
                    cout << "1. Save existing array (Array 1)" << endl;
                    cout << "2. Create new array to save" << endl;
                    cout << "Choose: ";
                    cin >> choose;

                    if (choose == 1) {
                        if (arr1 == nullptr) {
                            cout << "Array 1 is not created yet." << endl;
                            break;
                        }
                        ofstream fout(file_path);
                        if (!fout.is_open()) {
                            throw Exception(3);
                        }
                        fout << *arr1;
                        cout << "Array 1 saved to file!" << endl;
                    } else if (choose == 2) {
                        cout << "Enter size and numbers:" << endl;
                        DynamicArray temp_arr(1);
                        cin >> temp_arr;
                        ofstream fout(file_path);
                        if (!fout.is_open()) {
                            throw Exception(3);
                        }
                        fout << temp_arr;
                        cout << "New array saved to file!" << endl;
                    }
                    break;
                }
                case 6: {
                    ifstream fin(file_path);
                    if (!fin.is_open()) {
                        throw Exception(3);
                    }
                    if (arr1 == nullptr) {
                        arr1 = new DynamicArray(1);
                    }
                    fin >> *arr1;
                    cout << "Loaded from file:" << endl;
                    arr1->output();
                    break;
                }
                case 0:
                    cout << "Goodbye!" << endl;
                    delete arr1;
                    delete arr2;
                    arr1 = nullptr;
                    arr2 = nullptr;
                    break;
                default:
                    cout << "Unknown action." << endl;
                    break;
            }
        } catch (...) {
            cout << "Error" << endl;
        }
    } while (action != 0);
}