#include "bits/stdc++.h"
using namespace std;
using ll = long long;

const int MX = 1e5;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ll ran(ll a, ll b) {
  uniform_int_distribution<ll> dist(a, b);
  return dist(rng);
}

int main() {
  // write random testcase generator here
}
