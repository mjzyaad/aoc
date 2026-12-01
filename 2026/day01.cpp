#include <iostream>
#include <fstream>
#include <map>

using namespace std;

typedef long long ll;

ifstream fin ("./inputs/day01.in");
map<ll, ll> mp;
vector<pair<ll, ll>> v;
ll n;

int sortByValue(const pair<ll, ll>& a, const pair<ll, ll>& b) {
    return a.second > b.second;
}

int main() {
    while (fin >> n) mp[n]++;
    for (auto x : mp) v.push_back(x);

    //  Part 1
    sort(v.begin(), v.end(), sortByValue);
    cout << v[0].first * v[1].first * v[2].first << endl;

    //  Part 2
    sort(v.rbegin(), v.rend(), sortByValue);
    cout << v[0].first * v[1].first * v[2].first << endl;

    return 0;
}