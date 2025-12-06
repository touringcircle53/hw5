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
    int pos, // the position in the word (basically the index) that we are currently at
    const std::string& in, 
    const std::set<std::string>& dict,
    std::string floatingLeft, // the floating characters that are still left to be added to the word
    std::string& current, // the combination of characters we are currently looking at
    std::set<std::string>& results // set of real words that can be found in the dictionary and that satisfy the given structure (length and fixed characters) and contain the floating characters
); 

// Definition of primary wordle function

std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    std::set<std::string> results;
    std::string current;
    
    generateWords(0, in, dict, floating, current, results);
    return results; 

}

// Define any helper functions here

void generateWords(
    int pos,
    const std::string& in,
    const std::set<std::string>& dict,
    std::string floatingLeft,
    std::string& current,
    std::set<std::string>& results) 
{
    int n = in.size();

    if (pos == n) { // if this is the case, we have a character at every slot (since pos started at 0, and size() function gives the length and not the index of the last character)
        if (floatingLeft.empty() && dict.find(current) != dict.end()) { // we determine if it's a word in the dictionary
            results.insert(current); // if it is, we add it to the set of possible words
        }
        return;
    }

    if (in[pos] != '-') { // if this position is fixed, we copy it down to current and move on
        current.push_back(in[pos]); 
        generateWords(pos + 1, in, dict, floatingLeft, current, results); // we recurse to next character
        current.pop_back();
        return;
    }

    int blanksLeft = 0; 
    for (int i = pos; i < n; i++) { // we count how many blank characters are left including this one (since we made it past the last 'if')
        if (in[i] == '-') {
            blanksLeft++;
        }
    }

    for (int i = 0; i < (int)floatingLeft.size(); ++i) { // we try placing each floating letter in here, this helps eliminate going through extra iterations where the combinations of character's don't even have the floating characters, and then deleting them. Now we just iterate on 'templates' of words that contain the floating characters as well 
        char c = floatingLeft[i];
        std::string newFloating;

        for (int j = 0; j < (int)floatingLeft.size(); ++j) { // we make a newFloating (which is just floatingLeft without the i-th floating character)
            if (j == i) {
                continue;
            }
            newFloating.push_back(floatingLeft[j]);
        }

        current.push_back(c); // we add this floating character to current
        generateWords(pos + 1, in, dict, newFloating, current, results); // and we recurse
        current.pop_back(); // we pop, and in the next iteration of the loop we'll try placing the next floating in this spot, until we have gone through all of the posibilities of replacing this '-' with a floating character
    }

    if (blanksLeft > (int)floatingLeft.size()) { // if we've gone through all the possibililties of floating characters in this pos, and there are still enough '-' for all the floatings to populate (aside from this one), we can try filling it with a random character
        for (char c = 'a'; c <= 'z'; ++c) {
            current.push_back(c);
            generateWords(pos + 1, in, dict, floatingLeft, current, results);
            current.pop_back();
        }
    }
}
