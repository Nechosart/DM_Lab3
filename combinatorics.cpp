#include <iostream>

using namespace std;

struct Element {
    char value[7];
};

int getId(const char c, const char *keyset, const int KEYSET_SIZE) {
    for (int i = 0; i < KEYSET_SIZE; ++i)
        if (c == keyset[i])
            return i;
    return -1;
}

bool isLargerThan(Element &el1, Element &el2, const char *keyset, const int KEYSET_SIZE) {
    for (int i = 0; i < 6; ++i) {
        int id1 = getId(el1.value[i], keyset, KEYSET_SIZE);
        int id2 = getId(el2.value[i], keyset, KEYSET_SIZE);
        if (id1 > id2) return true;
        else if (id2 > id1) return false;
    }
    return false;
}

void MergeSortByKeyset(Element *&array, const int ARRAY_SIZE, const char *keyset, const int KEYSET_SIZE) {
    Element* arrayRead = array;
    Element* arrayWrite = new Element[ARRAY_SIZE];

    int step = 2;
    int stepHalf = 1;
    while (stepHalf < ARRAY_SIZE) {
        int idx = 0;
        for (int i = 0; i + stepHalf < ARRAY_SIZE; i += step) {
            int i1 = i;
            int i1_end = i + stepHalf;
            int i2 = i1_end;
            int i2_end = i + step; if (i2_end > ARRAY_SIZE) i2_end = ARRAY_SIZE;

            while (i1 < i1_end && i2 < i2_end) {
                if (isLargerThan(arrayRead[i1], arrayRead[i2], keyset, KEYSET_SIZE))
                    arrayWrite[idx++] = arrayRead[i2++];
                else
                    arrayWrite[idx++] = arrayRead[i1++];
            }

            if (i2 < i2_end) { i1 = i2; i1_end = i2_end; }
            for (; i1 < i1_end; ++i1)
                arrayWrite[idx++] = arrayRead[i1];
        }
        for (; idx < ARRAY_SIZE; ++idx)
            arrayWrite[idx] = arrayRead[idx];

        Element* t = arrayRead;
        arrayRead = arrayWrite;
        arrayWrite = t;

        stepHalf = step;
        step <<= 1;
    }

    if (arrayWrite == array) array = arrayRead;
    delete[] arrayWrite;
}


int calcBinom(int k, int n) {
    int result = 1;
    for (int i = n; i > n - k; --i) result *= i;
    for (int i = k; i > 1; --i) result /= i;
    return result;
}



int main() {
    const int KEYSET_SIZE = 6;
    char keyset[KEYSET_SIZE] = { '1', '2', '3', '4', '5', '6' };

    const int ARRAY_SIZE = 12;
    Element *array = new Element[ARRAY_SIZE];
    Element arrayCopyFrom[ARRAY_SIZE] = {
        "234561", "231456", "165432", "156423", "543216", "541236", 
        "231465", "314562", "432561", "654321", "654312", "435612"
    };
    for (int i = 0; i < ARRAY_SIZE; ++i)
        array[i] = arrayCopyFrom[i];

    cout << "Дано елементи множини:\n\t{ ";
    for (int i = 0; i < KEYSET_SIZE; ++i) 
        cout << keyset[i] << ", ";

    cout << "}\nОригінальний лексикографічний порядок:\n\t";
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        for (int j = 0; j < 6; ++j)
            cout << array[i].value[j];
        cout << " ";
    }
    cout << "\n";
    
    MergeSortByKeyset(array, ARRAY_SIZE, keyset, KEYSET_SIZE);

    cout << "Результат сортування:\n\t";
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        for (int j = 0; j < 6; ++j)
            cout << array[i].value[j];
        cout << " ";
    }
    cout << "\n\n";

    delete[] array;



    const int N = 8;

    cout << "Розкладання (x+y)^8:\n\t";
    cout << "x^" << N << " + ";
    for (int i = 1; i < N; ++i) {
        cout << calcBinom(i, N) << "*x^" << N-i << "*y^" << i << " + ";
    }
    cout << "y^" << N << "\n\n";

    return 0;
}
