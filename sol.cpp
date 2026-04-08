#include <bits/stdc++.h>
using namespace std;

const int MX = 1e5;

int main() {
  ios_base::sync_with_stdio(0), cin.tie(0);

  int n, k;
  cin >> n >> k;

  assert(n >= 1 and n <= MX);
  assert(k >= 0 and k <= MX);

  string str;
  cin >> str;

  for (auto ch : str) {
    assert(ch >= 'a' and ch <= 'z');
  }

  int cnt = 0;
  for (int i = 0; i < n / 2; i++) {
    if (str[i] != str[n - i - 1]) {
      cnt++;
    }
  }

  if (cnt > k) {
    cout << "-1\n";
    return 0;
  }

  vector<bool> changed(n, false);
  
  for (int i = 0; i < n / 2; i++) {
    if (str[i] != str[n - i - 1]) {
      int u = i, v = n - i - 1;
      char ch = min(str[u], str[v]);
      str[u] = str[v] = ch;
      changed[u] = changed[v] = true;
      k--;
    }
  }
  
  if (k > 0) {
    for (int i = 0; i < n / 2; i++) {
      if (str[i] != 'a') {
        int u = i, v = n - i - 1;
        if (changed[i]) {
          if (k > 0) {
            str[u] = str[v] = 'a';
            k--;
          }
        } else {
          if (k > 1) {
            str[u] = str[v] = 'a';
            k -= 2;
          }
        }
      }
    }
  }

  if ((k > 0) && (n % 2 == 1)) {
    if (str[n / 2] != 'a') {
      str[n / 2] = 'a';
    }
  }

  cout << str << "\n";
  
  return 0;
}