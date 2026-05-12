#include "bwt.h"
#include <algorithm>

    std::pair<std::string, int> BWT::encode(const std::string &s) {
        if(s == "") return {"", -1};
        std::vector<std::string> arr = {s};
        for(int i = 1; i < s.length(); ++i){
            arr.push_back(s.substr(s.length() - i, i) + s.substr(0, s.length() - i));
        }
        std::sort(arr.begin(), arr.end());
        int offset = std::distance(arr.begin(), std::find(arr.begin(), arr.end(), s));
        std::string output;
        for(auto row : arr){
            output += row.substr(row.length() - 1, 1);
        }
        return {output, offset};
    }

    std::string BWT::decode(const std::string &s, int n) {
        if(s == "" || n == -1) return "";
        std::vector<std::string> l;
        for (char c : s) {
            l.push_back(std::string(1, c));
        }
        auto f = l;
        std::sort(f.begin(), f.end());
        auto point = std::make_pair(l.at(n), find_pos_by_index(l, l.at(n), n));
        std::string ans = point.first;

        for(int i = 0; i < l.size() - 1; ++i){
            point = find_last_char(l, f, point);
            ans = point.first + ans;
        }
        return ans;
    }

    int BWT::find_pos_by_index(std::vector<std::string>& vec, std::string c, int ind){
        int counter_pos = 0;
        std::string current_c;
        for(int i = 0; i <= ind; ++i){
            current_c = vec.at(i);
            if(current_c == c){
                counter_pos++;
                if(i == ind){
                    return counter_pos;
                }
            }
        }
        return -1;
    }

    std::pair<std::string, int> BWT::find_last_char(std::vector<std::string>& l, std::vector<std::string>& f, std::pair<std::string, int> p){
        int counter_pos = 0;
        std::string current_c;
        std::string c = p.first;
        int pos = p.second;
        for(int i = 0; i < l.size(); ++i){
            current_c = f.at(i);
            if(current_c == c){
                counter_pos++;
                if(counter_pos == pos){
                    return {l.at(i), find_pos_by_index(l, l.at(i), i)};
                }
            }
        }
        return {};
    }

