// D - Amin vs. Emad: Darkdown Dispatch
//
// Join the chunks into one string and remember, for every character, the
// arrival time of its chunk. Scan the string once and produce, in order, the
// time at which each visible character becomes available:
//   `...`   inline code: backticks invisible, every char inside is visible
//           and available when it arrives.
//   \c      escape: one visible char, available when c arrives.
//   ( ) [ ] bold / italic delimiters: invisible.
//   :name:  emoji: one visible char, available when the closing colon arrives.
//   other   visible, available when it arrives.
// (Assumes, as the statement's "unique rendering" guarantee implies, that an
// unescaped colon outside inline code always starts an emoji.)
//
// If visible character j (0-based) is available at time a_j, the console must
// start at s with s + j >= a_j for all j, so the answer is max_j (a_j - j).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    getline(cin, line);
    int k = stoi(line);
    vector<string> chunks(k);
    for (int i = 0; i < k; ++i) {
        getline(cin, chunks[i]);
        if (!chunks[i].empty() && chunks[i].back() == '\r') chunks[i].pop_back();  // CRLF safety
    }
    vector<long long> t(k);
    for (int i = 0; i < k; ++i) cin >> t[i];

    string s; vector<long long> at;
    for (int i = 0; i < k; ++i) {
        s += chunks[i];
        at.insert(at.end(), chunks[i].size(), t[i]);
    }

    long long best = LLONG_MIN, j = 0;
    auto emit = [&](long long avail) { best = max(best, avail - j); ++j; };

    size_t n = s.size(), i = 0;
    bool inCode = false;
    while (i < n) {
        char c = s[i];
        if (inCode) {
            if (c == '`') inCode = false;
            else emit(at[i]);
            ++i;
        } else if (c == '`') {
            inCode = true; ++i;
        } else if (c == '\\') {
            emit(at[i + 1]);  // valid input: a special character follows
            i += 2;
        } else if (c == '(' || c == ')' || c == '[' || c == ']') {
            ++i;
        } else if (c == ':') {
            size_t e = i + 1;
            while (e < n && s[e] != ':') ++e;  // lowercase letters up to closing colon
            emit(at[e]);
            i = e + 1;
        } else {
            emit(at[i]);
            ++i;
        }
    }
    cout << best << "\n";
}
