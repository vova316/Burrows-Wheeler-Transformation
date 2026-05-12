#ifndef BWT_H
#define BWT_H

#include <string>
#include <vector>
#include <utility>

class BWT{
public:
    static std::pair<std::string, int> encode(const std::string &s);
    static std::string decode(const std::string &s, int n);

private:
    static int find_pos_by_index(std::vector<std::string>& vec, std::string c, int ind);
    static std::pair<std::string, int> find_last_char(std::vector<std::string>& l, std::vector<std::string>& f, std::pair<std::string, int> p);
};

#endif // BWT_H
