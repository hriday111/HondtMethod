// HondtMethod.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <tuple>
using namespace std;




void insert(int value, int *n, tuple<int, int> *A, int idx)
{
	//find free spot first
	A[(*n) + 1] = make_tuple(value, idx);
	(*n)++;
	tuple<int,int> temp;
	int i = *n;
	while (i != 1) {
		if (A[i / 2] > A[i]) { break; }

		temp = A[i];
		A[i] = A[i / 2];
		A[i / 2] = temp;
		i = i / 2;
		
	}
}

void heapify(int* n, tuple<int, int>* A, int heapify_where) {
	int l = 2 * heapify_where;      // index on the left		    // we assume left (l) is already heapified or fixed
	int r = 2 * heapify_where + 1; // index on the right           // same for right (r)
	int smallest = heapify_where;

	if (l < *n && get<0>(A[l]) < get<0>(A[heapify_where])) { smallest = l; }

	if (r < *n && get<0>(A[r]) < get<0>(A[smallest])) { smallest = r; }

	if (smallest != heapify_where)
	{
		tuple<int,int> temp;
		temp = A[heapify_where];
		A[heapify_where] = A[smallest];
		A[smallest] = temp;
		heapify(n, A, smallest);
	}
}

int popHeap(int* n, tuple<int,int> *A)
{
	if (*n <= 0) { return 0; }
	if (*n == 1) { (*n)--; return get<0>(A[1]); }

	tuple<int,int> root = A[1];
	A[1] = A[*n];
	(*n)--;

	int heapify_where = 1;
	// To fix our broken Heap. 
	heapify(n, A, heapify_where);

	return 1;

}
int main()
{
	int z=0;



	vector<int> votes;
	string line;
	int n, s;
	getline(cin, line);
	

	int nr_of_parties = 0;
	istringstream(line) >> z;
	while (z)
	{
		getline(cin, line);
		istringstream(line) >> n;
		tuple<int, int>* A= new tuple<int, int>[n+1];
		//int* A = new int[n + 1];
		//getline(cin, line);
		istringstream(line) >> s;


		getline(cin, line);
		votes.clear();
		istringstream firstString(line);
		
		for (int i = 0; i < n; i++)
		{
			int val;
			firstString >> val;
			votes.push_back(val);
			insert(val, &nr_of_parties, A, i+1);
		}
		z--;
		cout << n << " =? " << nr_of_parties << ". The first element in tree is " << get<0>(A[1])<<" with idx "<< get<1>(A[1]) << endl;
	}
	
	
}

