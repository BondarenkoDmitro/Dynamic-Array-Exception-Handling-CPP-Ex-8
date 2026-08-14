// Для завдання 2.1 створити клас Exception, що дозволяє обробляти виняткові ситуації;
// помилки при відкритті файлу, помилки арифметичних операцій (ділення на 0),
// помилки при виділенні динамічної пам’яті.
//
// Лістинг.

#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

class Exception {
public:
    explicit Exception(int error_code);
};

Exception::Exception(int error_code) {
    switch (error_code) {
        case 1:
            cout << "Error in division 0\n";
            break;
        case 2:
            cout << "Error allocation of dynamic memory\n";
            break;
        case 3:
            cout << "Error couldn't open file\n";
            break;
        default:
            break;
    }
}

class DynArray {
    unsigned int* arr;
    int n;

public:
    explicit DynArray(int count);
    DynArray(const DynArray& obj);
    ~DynArray();

    void show();
    void toFile();
    void fromFile();
    DynArray& append(const DynArray& obj);
};

DynArray::DynArray(int count) {
    n = count;

    try {
        arr = new unsigned int[n];
        if (!arr) {
            throw Exception(2);
        }
    } catch (...) {
    }

    for (int i = 0; i < n; i++) {
        try {
            if (i != 0) {
                arr[i] = 2 * i + 1 / i;
            } else {
                arr[i] = i;
                throw Exception(1);
            }
        } catch (...) {
        }
    }
}

DynArray::DynArray(const DynArray& obj) {
    n = obj.n;

    try {
        arr = new unsigned int[n];
        if (!arr) {
            throw Exception(2);
        }
    } catch (...) {
    }

    for (int i = 0; i < n; i++) {
        arr[i] = obj.arr[i];
    }
}

DynArray::~DynArray() {
}

void DynArray::show() {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

DynArray& DynArray::append(const DynArray& obj) {
    unsigned int* tmp;

    try {
        tmp = new unsigned int[n + obj.n];
        if (!tmp) {
            throw Exception(2); // throw std::bad_alloc();?
        }
    } catch (...) {
    }

    int i;
    for (i = 0; i < n; i++) {
        tmp[i] = arr[i];
    }
    for (i = 0; i < obj.n; i++) {
        tmp[n + i] = obj.arr[i];
    }

    delete[] arr;
    arr = tmp;
    n += obj.n;
    return *this;
}

void DynArray::toFile() {
    ofstream ofs("1.txt");
    if (ofs.is_open()) {
        ofs << n << " ";
        for (int i = 0; i < n; i++) {
            ofs << arr[i] << " ";
        }
    }
    ofs.close();
}

void DynArray::fromFile() {
    ifstream ifs;
    ifs.open("1.txt");
    if (ifs.fail()) {
        throw Exception(3);
    } else {
        ifs >> n;
        arr = new unsigned int[n];
        for (int i = 0; i < n; i++) {
            ifs >> arr[i];
        }
    }

    ifs.close();
}

int main() {
    DynArray obj1(5);
    DynArray obj2(3);
    obj1.show();
    obj2.show();
    obj1.append(obj2);
    obj1.toFile();
    obj1.fromFile();
    obj1.show();
    cin.get();
    return 0;
}
