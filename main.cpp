#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <algorithm>
#include <utility>

using namespace std;

template<typename A, typename B>
std::pair<B,A> flip_pair(const std::pair<A,B> &p)
{
    return std::pair<B,A>(p.second, p.first);
}

template<typename A, typename B>
std::multimap<B,A> flip_map(const std::map<A,B> &src)
{
    std::multimap<B,A> dst;
    std::transform(src.begin(), src.end(), std::inserter(dst, dst.begin()), 
                   flip_pair<A,B>);
    return dst;
}

int main()  {
    ifstream file("input.txt");
    string str;
    map<string, int> ids;
    while(getline(file, str)) {
        if(ids.contains(str)) {
            int val = ids.at(str);
            ids.at(str) = val + 1;
        } else {
            ids.insert({ str, 1 });
        }
    }

    multimap<int, string> sorted = flip_map(ids);

    int max_mul = 1;
    int min_mul = 1;
    multimap<int, string>::iterator end_itr = sorted.end();
    multimap<int, string>::iterator begin_itr = sorted.begin();
    for(int i = 0; i < 3; i++) {
        max_mul *= stoi((--end_itr)->second);
        min_mul *= stoi((begin_itr++)->second);
    }
    cout << "multiplyt of most common: " << max_mul << endl;
    cout << "multiply of least common: " << min_mul;
}
