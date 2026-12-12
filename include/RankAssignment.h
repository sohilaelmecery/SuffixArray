// Suffix array: first linear scan and new rank assignment
#ifndef RANK_ASSIGNMENT_H
#define RANK_ASSIGNMENT_H

#include <iostream>
#include <vector>
using namespace std;

// returns the second rank of the tag pair, or -1 if i+k is outside the string
template <class T>
int secondRank(const vector<T>& ranks, int i, int k)
{
   int n=ranks.size();
   if(i+k<n) return ranks[i+k];
   return -1;
}

// checks if suffixes a and b have the same tag pair
template <class T>
bool sameTagPair(const vector<T>& ranks, int a, int b, int k)
{
   if(ranks[a]!=ranks[b]) return false;
   return secondRank(ranks,a,k)==secondRank(ranks,b,k);
}

// sortedSuffixes must already be sorted by tag pairs
// stores the new rank in each suffix and returns the number of distinct ranks
template <class S, class T>
int assignNewRanks(vector<S>& sortedSuffixes, const vector<T>& oldRanks, int k)
{
   int i;
   int n=sortedSuffixes.size();
   int rank=0;

   if(n==0) return 0;

   sortedSuffixes[0].newRank=0;

   for(i=1; i<n; i++)
   {
      int previous=sortedSuffixes[i-1].id;
      int current=sortedSuffixes[i].id;

      if(!sameTagPair(oldRanks,previous,current,k)) rank++;

      sortedSuffixes[i].newRank=rank;
   }

   return rank+1;
}

// inverse[i] is the rank of the suffix that starts at index i
template <class T>
void printIteration(int iteration, const vector<T>& inverse)
{
   int i;
   int n=inverse.size();

   cout<<"Iteration "<<iteration<<": ";
   for(i=0; i<n; i++) cout<<inverse[i]<<" ";
   cout<<endl;
}

#endif