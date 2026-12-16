#include <iostream>
#include <vector>
#include <set>
using namespace std;

struct Suffix
{
    int id;
    int newRank = -1;
};

template <typename Type, typename Comparator>
void merge(vector<Type> &items, int left, int mid, int right, const Comparator &comp)
{
    vector<Type> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid)
    {
        if (j > right)
            break;

        // items[i] < items[j]
        if (comp(items[i], items[j]))
        {
            temp.push_back(items[i]);
            i++;
        }
        // items[j] < items[i]
        else if (comp(items[j], items[i]))
        {
            temp.push_back(items[j]);
            j++;
        }
        else
        {
            // In case they are equal, push the left element first
            temp.push_back(items[i]);
            i++;
        }
    }

    while (i <= mid)
    {
        temp.push_back(items[i]);
        i++;
    }

    while (j <= right)
    {
        temp.push_back(items[j]);
        j++;
    }

    for (int k = 0; k < temp.size(); k++)
    {
        items[left + k] = temp[k];
    }
}

template <typename Type, typename Comparator>
void mergeSort(vector<Type> &items, int left, int right, const Comparator &comp)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(items, left, mid, comp);
    mergeSort(items, mid + 1, right, comp);

    merge(items, left, mid, right, comp);
}

struct TagComparator
{
    vector<int> ranks;
    int k;
    int n;

    TagComparator(const vector<int> &r, int offset, int size)
    {
        ranks = r;
        k = offset;
        n = size;
    }

    bool operator()(const Suffix &a, const Suffix &b) const
    {
        // First rank of both suffixes
        int firstA = ranks[a.id];
        int firstB = ranks[b.id];

        // Second rank of suffix A
        int secondA;

        if (a.id + k < n)
        {
            secondA = ranks[a.id + k];
        }
        else
        {
            secondA = -1;
        }

        // Second rank of suffix B
        int secondB;

        if (b.id + k < n)
        {
            secondB = ranks[b.id + k];
        }
        else
        {
            secondB = -1;
        }

        // Compare the tag pairs
        if (firstA != firstB)
        {
            return firstA < firstB;
        }

        return secondA < secondB;
    }
};

struct IDComparator
{
    bool operator()(const Suffix &a, const Suffix &b) const
    {
        return a.id < b.id;
    }
};

vector<int> initializeRanks(const string &s)
{
    set<char> chars(s.begin(), s.end());
    chars.erase('$');
    vector<int> rankOf(256, 0);
    int r = 1;
    for (char c : chars)
        rankOf[(unsigned char)c] = r++;

    vector<int> ranks(s.size());
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == '$')
            ranks[i] = 0;
        else
            ranks[i] = rankOf[(unsigned char)s[i]];
    }

    return ranks;
}

// returns the second rank of the tag pair, or -1 if i+k is outside the string
template <class T>
int secondRank(const vector<T> &ranks, int i, int k)
{
    int n = ranks.size();
    if (i + k < n)
        return ranks[i + k];
    return -1;
}

// checks if suffixes a and b have the same tag pair
template <class T>
bool sameTagPair(const vector<T> &ranks, int a, int b, int k)
{
    if (ranks[a] != ranks[b])
        return false;
    return secondRank(ranks, a, k) == secondRank(ranks, b, k);
}

// sortedSuffixes must already be sorted by tag pairs
// stores the new rank in each suffix and returns the number of distinct ranks
template <class S, class T>
int assignNewRanks(vector<S> &sortedSuffixes, const vector<T> &oldRanks, int k)
{
    int i;
    int n = sortedSuffixes.size();
    int rank = 0;

    if (n == 0)
        return 0;

    sortedSuffixes[0].newRank = 0;

    for (i = 1; i < n; i++)
    {
        int previous = sortedSuffixes[i - 1].id;
        int current = sortedSuffixes[i].id;

        if (!sameTagPair(oldRanks, previous, current, k))
            rank++;

        sortedSuffixes[i].newRank = rank;
    }

    return rank + 1;
}

// inverse[i] is the rank of the suffix that starts at index i
template <class T>
void printIteration(int iteration, const vector<T> &inverse)
{
    int i;
    int n = inverse.size();

    cout << "Iteration " << iteration << ": ";
    for (i = 0; i < n; i++)
        cout << inverse[i] << " ";
    cout << endl;
}

vector<int> assignRanksByID(const vector<Suffix> &suf)
{
      vector<int> r2(suf.size());
      for (int i = 0; i < (int)suf.size(); i++)
          r2[suf[i].id] = suf[i].newRank;
      return r2;
}

vector<int> extractSA(const vector<int> &inverse)
{
      vector<int> sa(inverse.size());
      for (int i = 0; i < (int)inverse.size(); i++)
          sa[inverse[i]] = i;
      return sa;   
}

void printFinalSA(const vector<int> &sa)
{
     cout << "Final SA: ";
     for (int x : sa)
         cout << x << " ";
     cout << endl;
}

vector<int> buildSuffixArray(string s)
{
    if (s.empty() || s.back() != '$')
        s += '$';
    int n = s.size();

    vector<int> r1 = initializeRanks(s);
    printIteration(0, r1);
    int distinct = set<int>(r1.begin(), r1.end()).size();

    int k = 1;
    int iter = 1;
    while (distinct < n)
    {
        vector<Suffix> suf(n);
        for (int i = 0; i < n; i++)
            suf[i] = {i, 0};

        mergeSort(suf, 0, n - 1, TagComparator(r1, k, n));
        distinct = assignNewRanks(suf, r1, k);
        mergeSort(suf, 0, n - 1, IDComparator());
        r1 = assignRanksByID(suf);

        printIteration(iter, r1);

        k *= 2;
        iter++;
    }

    return extractSA(r1);
}



int main()
{
    string s;
    cin >> s;
    printFinalSA(buildSuffixArray(s));

    return 0;
}
