# Assignment 1  

## Title  
**Implementation of Basic String Operations (Length, Copy, Reverse, Concatenation) using Character Arrays in C++ without String Library Functions**  


---

## Theory  
In C++, a string is a sequence of characters terminated by the null character `'\0'`. When we use **character arrays** instead of the `string` class, all operations (length, copy, reverse, concatenation) must be performed manually.  

### Operations Implemented  
1. **String Length** – Traverse until `'\0'` and count characters.  
2. **String Copy** – Copy characters one by one into a new array.  
3. **String Reverse** – Swap characters from both ends until the middle.  
4. **String Concatenation** – Append the second string to the end of the first.  

**Dynamic Memory Allocation** (`new` operator) allows runtime allocation of memory so that strings of varying lengths can be handled flexibly.  

---

## Code  
```cpp
#include <iostream>
using namespace std;

int strLen_sdm(char *str_sdm) {
    int length_sdm = 0;
    while (str_sdm[length_sdm] != '\0') {
        length_sdm++;
    }
    return length_sdm;
}

void strCopy_sdm(char *source_sdm, char *destination_sdm) {
    int i = 0;
    while (source_sdm[i] != '\0') {
        destination_sdm[i] = source_sdm[i];
        i++;
    }
    destination_sdm[i] = '\0';  
}

void strReverse_sdm(char *str_sdm) {
    int length_sdm = strLen_sdm(str_sdm);
    for (int i = 0; i < length_sdm / 2; i++) {
        char temp_sdm = str_sdm[i];
        str_sdm[i] = str_sdm[length_sdm - 1 - i];
        str_sdm[length_sdm - 1 - i] = temp_sdm;
    }
}

void strConcat_sdm(char *string1_sdm, char *string2_sdm) {
    int i = strLen_sdm(string1_sdm);
    int j = 0;
    while (string2_sdm[j] != '\0') {
        string1_sdm[i] = string2_sdm[j];
        i++;
        j++;
    }
    string1_sdm[i] = '\0';
}

int main() {
    int size1_sdm, size2_sdm;

    cout << "Enter size of first string: ";
    cin >> size1_sdm;
    cout << "Enter size of second string: ";
    cin >> size2_sdm;

    // Allocate dynamic memory
    char *str1_sdm = new char[size1_sdm + size2_sdm + 1];  
    char *str2_sdm = new char[size2_sdm + 1];  
    char *copy_sdm = new char[size1_sdm + 1];  

    cout << "Enter first string: ";
    cin >> str1_sdm;

    cout << "Enter second string: ";
    cin >> str2_sdm;

    cout << "Length of first string: " << strLen_sdm(str1_sdm) << endl;
    cout << "Length of second string: " << strLen_sdm(str2_sdm) << endl;

    strCopy_sdm(str1_sdm, copy_sdm);
    cout << "Copied string: " << copy_sdm << endl;

    strReverse_sdm(str1_sdm);
    cout << "Reversed first string: " << str1_sdm << endl;

    strConcat_sdm(str1_sdm, str2_sdm);
    cout << "Concatenated string: " << str1_sdm << endl;

    // Free dynamically allocated memory
    delete[] str1_sdm;
    delete[] str2_sdm;
    delete[] copy_sdm;

    return 0;
}
```
---
## Output
![alt text](1-1.png)

---
## Conclusion  
In this program, we implemented fundamental string operations such as length calculation, copy, reverse, and concatenation using character arrays in C++ without relying on built-in string functions.