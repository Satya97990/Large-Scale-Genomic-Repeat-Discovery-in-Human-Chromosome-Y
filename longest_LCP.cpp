#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <fstream>
#include <divsufsort.h>

using namespace std;


string read_fasta(const string &filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error opening file\n";
        exit(1);
    }

    string line, genome;
    while (getline(file, line)) {
        if (!line.empty() && line[0] != '>') {
            genome += line;
        }
    }

    genome += '$';   
    return genome;
}


//Generates random DNA 

string random_dna(long long n) {
    string s;
    s.reserve(n + 1);

    char bases[4] = {'A','C','G','T'};

//Using fixed seed so result is reproducible
    mt19937 rng(123);
    uniform_int_distribution<int> dist(0,3);

    for (long long i = 0; i < n; i++) {
        s += bases[dist(rng)];
    }

    s += '$';
    return s;
}


//Kasai Algorithm

vector<int> build_lcp(const string &text, const vector<int> &sa) {
    int n = text.size();
    vector<int> rank(n, 0);
    vector<int> lcp(n, 0);

    for (int i = 0; i < n; i++)
        rank[sa[i]] = i;

    int h = 0;

    for (int i = 0; i < n; i++) {

        if (rank[i] == 0) {
            h = 0;
            continue;
        }

        int j = sa[rank[i] - 1];

        while (i + h < n && j + h < n &&
               text[i + h] == text[j + h]) {
            h++;
        }

        lcp[rank[i]] = h;

        if (h > 0)
            h--;
    }

    return lcp;
}

//Function to compute longest repeat

void compute_longest_repeat(const string &text) {

    int n = text.size();
    vector<int> sa(n);

    auto t1 = chrono::high_resolution_clock::now();
    divsufsort((const unsigned char*)text.c_str(), sa.data(), n);
    auto t2 = chrono::high_resolution_clock::now();

    cout << "SA time: "
         << chrono::duration<double>(t2 - t1).count()
         << " sec\n";

    auto t3 = chrono::high_resolution_clock::now();
    vector<int> lcp = build_lcp(text, sa);
    auto t4 = chrono::high_resolution_clock::now();

    cout << "LCP time: "
         << chrono::duration<double>(t4 - t3).count()
         << " sec\n";
    auto t5 = chrono::high_resolution_clock::now();
    int max_len = 0;
    int idx = 0;

    for (int i = 1; i < n; i++) {
        if (lcp[i] > max_len) {
            max_len = lcp[i];
            idx = i;
        }
    }
    auto t6 = chrono::high_resolution_clock::now();
    cout << "Longest repeat search time: "
         << chrono::duration<double>(t6 - t5).count()
         << " sec\n";

    cout << "Longest repeat length = " << max_len << endl;

    if (max_len > 0) {
        cout << "Positions: "
             << sa[idx] << " and "
             << sa[idx - 1] << endl;
    }
}




int main() {

//Real Chromosome
    cout << "Processing chromosome Y...\n";
    string text = read_fasta("chromosomeY.fasta");
    cout << "Length = " << text.size() << endl;

    compute_longest_repeat(text);

    cout << "\n-----------------------------------\n";

//Random DNA
    cout << "Processing random DNA sequence...\n";

    long long N = 62460029;
    string random_text = random_dna(N);

    cout << "Random sequence length = "
         << random_text.size() << endl;

    compute_longest_repeat(random_text);

    return 0;
}
