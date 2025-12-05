#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void generateWords(
    int pos,
    const std::string& pattern,
    const std::set<std::string>& dict,
    std::string floatingLeft,
    std::string& current,
    std::set<std::string>& results);

// Definition of primary wordle function

std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    std::set<std::string> results;
    std::string current;
    
    generateWords(0, in, dict, flaoting, current, results);
    return results;

}

// Define any helper functions here

void generateWords(
    int pos,
    const std::string& pattern,
    const std::set<std::string>& dict,
    std::string floatingLeft,
    std::string& current,
    std::set<std::string>& results) 
{
    int n = pattern.size();

    if (pos == n) {
        if (floatingLeft.empty() && dict.find(current) != dict.end()) {
            results.insert(current);
        }
        return;
    }

    if (pattern[pos] != '-') {
        current.push_back(pattern[pos]);
        generateWords(pos + 1, pattern, dict, floatingLeft, current, results);
        current.pop_back();
        return;
    }

    int blanksLeft = 0;
    for (int i = pos; i < n; i++) {
        if (pattern[i] == '-') {
            blanksLeft++;
        }
    }

    for (int i = 0; i < (int)floatingLeft.size(); ++i) {
        char c = floatingLeft[i];
        std::string newFloating;

        for (int j = 0; j < (int)floatingLeft.size(); ++j) {
            if (j == i) {
                return;
            }
            newFloating.push_back(floatingLeft[j]);
        }

        current.push_back(c);
        generateWords(pos + 1, pattern, dict, newFloating, current, results);
        current.pop_back();
    }

    if (blanksLeft > (int)floatingLeft.size()) {
        for (char c = 'a'; c <= 'z'; ++c) {
            current.push_back(c);
            generateWords(pos + 1, pattern, dict, floatingLeft, current, results);
            current.pop_back();
        }
    }
}
