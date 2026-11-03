#include <iostream>
#include <string>
using namespace std;

char seqSearch(string &list, int &comparisons) {
    comparisons = 0;

    for (int i = 0; i < (int) list.size() - 1; i += 2) {
        comparisons++;

        if (list[i] != list[i + 1]) {
            return list[i];
        }
    }

    return list.back();
}

char binarySearch(string &list, int &comparisons) {
    int left = 0;
    int right = (int) list.size() - 1;
    comparisons = 0;

    while (left <= right) {
        int mid = (left + right) / 2;
        comparisons++;

        if (mid > 0 && list[mid] == list[mid - 1]) {
            if (mid % 2 == 1) {
                left = mid + 1;
            }
            else {
                right = mid - 2;
            }
        }
        else if (mid + 1 < (int) list.size() && list[mid] == list[mid + 1]) {
            if (mid % 2 == 0) {
                left = mid + 2;
            }
            else {
                right = mid - 1;
            }
        }
        else {
            return list[mid];
        }
    }

    return '\0';
}

int main() {
    int n;
    if (!(cin >> n)) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        string list;
        if (!(cin >> list)) {
            return 0;
        }

        int seqComparisons;
        int binaryComparisons;
        char seqCharacter = seqSearch(list, seqComparisons);
        char binaryCharacter = binarySearch(list, binaryComparisons);

        cout << seqCharacter << " " << seqComparisons << " "
             << binaryCharacter << " " << binaryComparisons << endl;
    }

    return 0;
}
