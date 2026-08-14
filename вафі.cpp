// "=" – динамічне присвоєння, Что куда присваевается
//
// " << " , " >> " – консольне введення-виведення значень; масив?
//
// " << " , " >> "  - введення із файлу і виведення у файл з символами таким чином:
//
// f << A або A >> f – виведення (запис) значення A у файл f, это вводится в консоль?
//
// f >> A або A << f – введення (читання) значення A із файлу f.
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class DynamicArray {
    double* data;
    int size;
public:
    DynamicArray(int a);
    ~DynamicArray();
    void input();
    void output();
    DynamicArray& operator=(const DynamicArray& other);
    friend ostream& operator<<(ostream& s, DynamicArray& a);
    friend istream& operator>>(istream& s, DynamicArray& a);
};

DynamicArray::DynamicArray(int a) {
    size = a;
    data = new double[size];
}
DynamicArray::~DynamicArray() {
    delete[] data;
    cout << "Array deleted, memory cleaned!" << endl;
}


DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (data != nullptr) {
        delete[] data;
    }
    size = other.size;
    data = new double[size];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
    cout << "Array copied successfully!" << endl;
    return *this;
}

ostream& operator<<(ostream &stream, DynamicArray &a) {
    stream << a.size << endl;
    for (int i = 0; i < a.size; i++) {
        stream << a.data[i] << " ";
    }
    stream << endl;
    return stream;
}

istream& operator>>(istream& s, DynamicArray &a) {
    int n;
    s >> n;
    if (a.data != nullptr) {
        delete[] a.data;
    }
    a.size = n;
    a.data = new double[n];
    for (int i = 0; i < n; i++) {
        s >> a.data[i];
    }
    return s;
}

void DynamicArray::input() {
    cout << "Enter " << size << " numbers:" << endl;
    for (int i = 0; i < size; i++) {
        cin >> data[i];
    }
    cout << "Array filled successfully!" << endl;
}

void DynamicArray::output() {
    cout << "Array data:" << endl;
    cout << *this;
}

int main() {
    int action, chose;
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

        switch (action) {
            case 1: {
                int size_of_array;
                cout << "Enter size of array: ";
                cin >> size_of_array;
                arr1 = new DynamicArray(size_of_array);
                cout << "Array created!" << endl;
                break;
            }
            case 2: {
                arr1->input();
                break;
            }
            case 3: {
                arr1->output();
                break;
            }
            case 4: {
                arr2 = new DynamicArray(*arr1);
                arr2->operator=(*arr1);
                break;
            }
            case 5: {
                cout << "Save to file: " << endl;
                cout << "1. Save existing array (Array 1)" << endl;
                cout << "2. Create new array to save" << endl;
                cout << "Choose: ";
                cin >> chose;

                if (chose == 1) {
                    ofstream fout("array.txt");
                    fout << *arr1;
                    fout.close();
                    cout << "Array 1 saved to file!" << endl;
                } else if (chose == 2) {
                    cout << "Enter size and numbers:" << endl;
                    DynamicArray* tempArr = new DynamicArray(1);
                    cin >> *tempArr;
                    ofstream fout("array.txt");
                    fout << *tempArr;
                    fout.close();
                    cout << "New array saved to file!" << endl;
                    delete tempArr;
                }
                break;
            }
            case 6: {
                ifstream fin("array.txt");
                if (fin.is_open()) {
                    cout << "Loaded from file: " << endl;
                    string line;
                    while (getline(fin, line)) {
                        cout << line << endl;
                    }
                    fin.close();
                } else {
                    cout << "File not found!" << endl;
                }
                break;
            }
            case 0:
                cout << "Goodbye!" << endl;
                delete arr1;
                delete arr2;
                break;
        }
    } while (action != 0);
    return 0;
}