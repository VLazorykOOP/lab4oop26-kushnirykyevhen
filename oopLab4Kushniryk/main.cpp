#include <iostream>
#include <string>
using namespace std;

// ================= VECTOR =================
class VectorUInt {
private:
    unsigned int* data;
    int size;
    int codeError;
    static int count;

    // універсальна функція
    void apply(const VectorUInt& v, unsigned int (*op)(unsigned int, unsigned int)) {
        for (int i = 0; i < size; i++)
            data[i] = op(data[i], v.data[i]);
    }

    void applyScalar(unsigned int x, unsigned int (*op)(unsigned int, unsigned int)) {
        for (int i = 0; i < size; i++)
            data[i] = op(data[i], x);
    }

public:
    VectorUInt(int s = 1, unsigned int val = 0) {
        size = s;
        data = new unsigned int[size];
        for (int i = 0; i < size; i++) data[i] = val;
        codeError = 0;
        count++;
    }

    VectorUInt(const VectorUInt& v) {
        size = v.size;
        data = new unsigned int[size];
        for (int i = 0; i < size; i++) data[i] = v.data[i];
        codeError = v.codeError;
        count++;
    }

    ~VectorUInt() {
        delete[] data;
        count--;
    }

    // []
    unsigned int& operator[](int i) {
        if (i < 0 || i >= size) {
            codeError = 1;
            return data[size - 1];
        }
        return data[i];
    }

    // =
    VectorUInt& operator=(const VectorUInt& v) {
        if (this != &v) {
            delete[] data;
            size = v.size;
            data = new unsigned int[size];
            for (int i = 0; i < size; i++) data[i] = v.data[i];
        }
        return *this;
    }

    // унарні
    VectorUInt& operator++() { applyScalar(1, [](auto a, auto b) {return a + b; }); return *this; }
    VectorUInt operator++(int) { VectorUInt t = *this; ++(*this); return t; }
    VectorUInt& operator--() { applyScalar(1, [](auto a, auto b) {return a - b; }); return *this; }

    bool operator!() { return size != 0; }

    VectorUInt operator~() {
        VectorUInt r(*this);
        for (int i = 0; i < size; i++) r.data[i] = ~data[i];
        return r;
    }

    VectorUInt operator-() {
        VectorUInt r(*this);
        for (int i = 0; i < size; i++) r.data[i] = -((int)data[i]);
        return r;
    }

    // += -= *= /= %=
    VectorUInt& operator+=(const VectorUInt& v) { apply(v, [](auto a, auto b) {return a + b; }); return *this; }
    VectorUInt& operator-=(const VectorUInt& v) { apply(v, [](auto a, auto b) {return a - b; }); return *this; }
    VectorUInt& operator|=(const VectorUInt& v) { apply(v, [](auto a, auto b) {return a | b; }); return *this; }
    VectorUInt& operator^=(const VectorUInt& v) { apply(v, [](auto a, auto b) {return a ^ b; }); return *this; }
    VectorUInt& operator&=(const VectorUInt& v) { apply(v, [](auto a, auto b) {return a & b; }); return *this; }

    VectorUInt& operator*=(unsigned int x) { applyScalar(x, [](auto a, auto b) {return a * b; }); return *this; }
    VectorUInt& operator/=(unsigned int x) { applyScalar(x, [](auto a, auto b) {return a / b; }); return *this; }
    VectorUInt& operator%=(unsigned int x) { applyScalar(x, [](auto a, auto b) {return a % b; }); return *this; }

    // бінарні
    VectorUInt operator+(const VectorUInt& v) const { VectorUInt r(*this); return r += v; }
    VectorUInt operator-(const VectorUInt& v) const { VectorUInt r(*this); return r -= v; }
    VectorUInt operator|(const VectorUInt& v) const { VectorUInt r(*this); return r |= v; }
    VectorUInt operator^(const VectorUInt& v) const { VectorUInt r(*this); return r ^= v; }
    VectorUInt operator&(const VectorUInt& v) const { VectorUInt r(*this); return r &= v; }

    VectorUInt operator*(unsigned int x) const { VectorUInt r(*this); return r *= x; }
    VectorUInt operator/(unsigned int x) const { VectorUInt r(*this); return r /= x; }
    VectorUInt operator%(unsigned int x) const { VectorUInt r(*this); return r %= x; }

    // порівняння
    bool operator==(const VectorUInt& v) const {
        for (int i = 0; i < size; i++) if (data[i] != v.data[i]) return false;
        return true;
    }
    bool operator!=(const VectorUInt& v) const { return !(*this == v); }
    bool operator>(const VectorUInt& v) const { return data[0] > v.data[0]; }
    bool operator<(const VectorUInt& v) const { return data[0] < v.data[0]; }
    bool operator>=(const VectorUInt& v) const { return !(*this < v); }
    bool operator<=(const VectorUInt& v) const { return !(*this > v); }

    // ()
    unsigned int operator()(int i) { return (*this)[i]; }

    // I/O
    friend ostream& operator<<(ostream& os, const VectorUInt& v) {
        for (int i = 0; i < v.size; i++) os << v.data[i] << " ";
        return os;
    }
    friend istream& operator>>(istream& is, VectorUInt& v) {
        for (int i = 0; i < v.size; i++) is >> v.data[i];
        return is;
    }
};

int VectorUInt::count = 0;

// ================= MATRIX =================
class MatrixUInt {
private:
    VectorUInt* arr;
    int n, m;
public:
    MatrixUInt(int n = 0, int m = 0, unsigned int val = 0) {
        this->n = n; this->m = m;
        arr = new VectorUInt[n];
        for (int i = 0; i < n; i++) arr[i] = VectorUInt(m, val);
    }

    ~MatrixUInt() { delete[] arr; }

    VectorUInt& operator[](int i) { return arr[i]; }

    // +
    MatrixUInt operator+(const MatrixUInt& x) {
        MatrixUInt r(n, m);
        for (int i = 0; i < n; i++) r[i] = arr[i] + x.arr[i];
        return r;
    }

    // *
    MatrixUInt operator*(unsigned int x) {
        MatrixUInt r(n, m);
        for (int i = 0; i < n; i++) r[i] = arr[i] * x;
        return r;
    }

    void print() {
        for (int i = 0; i < n; i++) cout << arr[i] << endl;
    }
};

// ================= ASSOC =================
class BankDB {
private:
    string name[100];
    int acc[100];
    int size = 0;
public:
    void add(string n, int a) {
        name[size] = n;
        acc[size++] = a;
    }

    int operator[](string n) {
        for (int i = 0; i < size; i++)
            if (name[i] == n) return acc[i];
        return -1;
    }

    string operator()(int a) {
        for (int i = 0; i < size; i++)
            if (acc[i] == a) return name[i];
        return "Not found";
    }
};

// ================= MENU =================
int main() {
    int choice;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Work with Vector\n";
        cout << "2. Work with Bank Database\n";
        cout << "3. Work with Matrix\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int size;
            cout << "\nEnter vector size: ";
            cin >> size;

            VectorUInt a(size), b(size);

            cout << "Enter elements for vector A:\n";
            cin >> a;

            cout << "Enter elements for vector B:\n";
            cin >> b;

            cout << "\nA + B = " << a + b << endl;
            cout << "A - B = " << a - b << endl;
            cout << "A | B = " << (a | b) << endl;
            cout << "A ^ B = " << (a ^ b) << endl;
            cout << "A & B = " << (a & b) << endl;

            unsigned int scalar;
            cout << "\nEnter scalar value: ";
            cin >> scalar;

            cout << "A * scalar = " << a * scalar << endl;
            cout << "A / scalar = " << a / scalar << endl;
        }

        if (choice == 2) {
            BankDB db;
            int n;

            cout << "\nHow many records to add? ";
            cin >> n;

            for (int i = 0; i < n; i++) {
                string name;
                int acc;

                cout << "Enter full name: ";
                cin >> name;

                cout << "Enter account number: ";
                cin >> acc;

                db.add(name, acc);
            }

            string searchName;
            cout << "\nEnter name to find account: ";
            cin >> searchName;

            cout << "Account number: " << db[searchName] << endl;

            int searchAcc;
            cout << "Enter account to find owner: ";
            cin >> searchAcc;

            cout << "Owner: " << db(searchAcc) << endl;
        }

        if (choice == 3) {
            int n, m;
            cout << "\nEnter matrix rows: ";
            cin >> n;

            cout << "Enter matrix columns: ";
            cin >> m;

            unsigned int val;
            cout << "Enter initial value: ";
            cin >> val;

            MatrixUInt matrix(n, m, val);

            cout << "\nMatrix:\n";
            matrix.print();

            unsigned int scalar;
            cout << "\nEnter scalar to multiply: ";
            cin >> scalar;

            MatrixUInt result = matrix * scalar;

            cout << "\nResult matrix:\n";
            result.print();
        }

    } while (choice != 0);

    cout << "\nProgram finished.\n";
    return 0;
}