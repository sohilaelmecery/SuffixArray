#pragma once
#include <vector>
#include "common.h"

using namespace std;

template<typename Type, typename Comparator>
void merge(vector<Type> &items, int left, int mid, int right, const Comparator &comp) {
    vector<Type> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid) {
        if (j > right) break;

        // items[i] < items[j]
        if (comp(items[i], items[j])) {
            temp.push_back(items[i]);
            i++;
        }
        // items[j] < items[i]
        else if (comp(items[j], items[i])) {
            temp.push_back(items[j]);
            j++;
        } else {
            // In case they are equal, push the left element first
            temp.push_back(items[i]);
            i++;
        }
    }

    while (i <= mid) {
        temp.push_back(items[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(items[j]);
        j++;
    }

    for (int k = 0; k < temp.size(); k++) {
        items[left + k] = temp[k];
    }
}


template<typename Type, typename Comparator>
void mergeSort(vector<Type> &items, int left, int right, const Comparator &comp) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(items, left, mid, comp);
    mergeSort(items, mid + 1, right, comp);

    merge(items, left, mid, right, comp);
}


struct TagComparator {
    vector<int> ranks;
    int k;
    int n;

    TagComparator(const vector<int> &r, int offset, int size) {
        ranks = r;
        k = offset;
        n = size;
    }

    bool operator()(const Suffix &a, const Suffix &b) const {
        // First rank of both suffixes
        int firstA = ranks[a.id];
        int firstB = ranks[b.id];

        // Second rank of suffix A
        int secondA;

        if (a.id + k < n) {
            secondA = ranks[a.id + k];
        } else {
            secondA = -1;
        }

        // Second rank of suffix B
        int secondB;

        if (b.id + k < n) {
            secondB = ranks[b.id + k];
        } else {
            secondB = -1;
        }

        // Compare the tag pairs
        if (firstA != firstB) {
            return firstA < firstB;
        }

        return secondA < secondB;
    }
};


struct IDComparator {
    bool operator()(const Suffix &a, const Suffix &b) const {
        return a.id < b.id;
    }
};
