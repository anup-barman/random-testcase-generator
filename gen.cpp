#include "bits/stdc++.h"
using namespace std;
using ll = long long;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ll ran(ll a, ll b) {
  uniform_int_distribution<ll> dist(a, b);
  return dist(rng);
}

int main(int argc, char* argv[]) {
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  // Default parameters
  int n = ran(1, 100000);
  int type = ran(1, 6);
  ll max_coord = 1000000000;
  ll max_val = 1000000000;

  // Allow passing arguments via command line: ./gen [N] [type] [max_coord] [max_val]
  if (argc > 1) n = atoi(argv[1]);
  if (argc > 2) type = atoi(argv[2]);
  if (argc > 3) max_coord = atoll(argv[3]);
  if (argc > 4) max_val = atoll(argv[4]);

  cout << n << "\n";

  for (int i = 0; i < n; i++) {
    ll s, e, v;

    // Value is generally completely random, though you can tweak this
    v = ran(1, max_val);

    if (type == 1) {
      // TYPE 1: Completely Random Intervals
      s = ran(0, max_coord - 1);
      e = ran(s + 1, max_coord);
    } else if (type == 2) {
      // TYPE 2: Short Intervals
      s = ran(0, max_coord - 2);
      ll max_len = min((ll)1000, max_coord - s);
      ll len = ran(1, max_len);
      e = s + len;
    } else if (type == 3) {
      // TYPE 3: Dense Overlaps / Clustered
      ll restricted_max = min((ll)5000, max_coord);
      s = ran(0, restricted_max - 1);
      e = ran(s + 1, restricted_max);
    } else if (type == 4) {
      // TYPE 4: Russian Doll / Nested
      if (ran(1, 10) <= 2) {
        s = ran(0, max_coord / 10);
        e = ran(max_coord - (max_coord / 10), max_coord);
        v = ran(max_val / 2, max_val);
      } else {
        s = ran(0, max_coord - 1);
        e = ran(s + 1, max_coord);
      }
    } else if (type == 5) {
      // TYPE 5: Maximum Overflow Tester (Chained)
      ll step = max_coord / n;
      if (step == 0) step = 1;

      s = i * step;
      e = s + step;

      if (e > max_coord) {
        s = max_coord - 1;
        e = max_coord;
      }
      v = max_val;
    } else {
      // TYPE 6: Worst-Case Tester
      s = max_coord - n + i;
      if (s < 0) s = 0;  // Safety check just in case N > max_coord
      e = max_coord;
      v = max_val - ran(0, 100);
    }

    cout << s << " " << e << " " << v << "\n";
  }

  return 0;
}