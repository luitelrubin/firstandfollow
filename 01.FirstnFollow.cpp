#include <iostream>
#include <cctype>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <algorithm>

using namespace std;

struct Production
{
    char lhs;
    string rhs;
};

class GrammarAnalyzer
{
private:
    vector<Production> productions;
    map<char, set<char>> firstSets;
    map<char, set<char>> followSets;

public:
    GrammarAnalyzer(const vector<Production> &prods)
        : productions(prods) {}

    set<char> FIRST(char c)
    {
        set<char> result;

        if (firstSets.count(c))
            return firstSets[c];

        if (!isupper(c))
        {
            result.insert(c);
            return result;
        }

        for (const auto &prod : productions)
        {
            if (prod.lhs == c)
            {
                if (prod.rhs == "#")
                {
                    result.insert('#');
                }
                else
                {
                    bool allEpsilon = true;
                    for (char symbol : prod.rhs)
                    {
                        set<char> subResult = FIRST(symbol);
                        for (char ch : subResult)
                        {
                            if (ch != '#')
                                result.insert(ch);
                        }
                        if (subResult.find('#') == subResult.end())
                        {
                            allEpsilon = false;
                            break;
                        }
                    }
                    if (allEpsilon)
                        result.insert('#');
                }
            }
        }

        firstSets[c] = result;
        return result;
    }

    set<char> FOLLOW(char c)
    {
        set<char> result;

        if (followSets.count(c))
            return followSets[c];

        if (c == productions[0].lhs)
            result.insert('$');

        for (const auto &prod : productions)
        {
            for (size_t j = 0; j < prod.rhs.length(); j++)
            {
                if (prod.rhs[j] == c)
                {
                    if (j + 1 < prod.rhs.length())
                    {
                        bool allEpsilon = true;
                        for (size_t k = j + 1; k < prod.rhs.length(); k++)
                        {
                            set<char> firstOfSymbol = FIRST(prod.rhs[k]);
                            for (char ch : firstOfSymbol)
                            {
                                if (ch != '#')
                                    result.insert(ch);
                            }
                            if (firstOfSymbol.find('#') == firstOfSymbol.end())
                            {
                                allEpsilon = false;
                                break;
                            }
                        }
                        if (allEpsilon && prod.lhs != c)
                        {
                            set<char> followOfLhs = FOLLOW(prod.lhs);
                            for (char ch : followOfLhs)
                                result.insert(ch);
                        }
                    }
                    else if (prod.lhs != c)
                    {
                        set<char> followOfLhs = FOLLOW(prod.lhs);
                        for (char ch : followOfLhs)
                            result.insert(ch);
                    }
                }
            }
        }

        followSets[c] = result;
        return result;
    }

    void printProductions() const
    {
        cout << "Grammar rules:\n";
        for (const auto &prod : productions)
            cout << prod.lhs << "=" << prod.rhs << "\n";
    }

    void printFirstSets(const vector<char> &symbols)
    {
        cout << "\nFirst Sets:\n";
        for (char symbol : symbols)
        {
            auto firstSet = FIRST(symbol);
            cout << "First(" << symbol << ") = { ";
            bool first = true;
            for (char ch : firstSet)
            {
                if (!first)
                    cout << ", ";
                cout << ch;
                first = false;
            }
            cout << " }\n";
        }
    }

    void printFollowSets(const vector<char> &symbols)
    {
        cout << "\nFollow Sets:\n";
        for (char symbol : symbols)
        {
            auto followSet = FOLLOW(symbol);
            cout << "Follow(" << symbol << ") = { ";
            bool first = true;
            for (char ch : followSet)
            {
                if (!first)
                    cout << ", ";
                cout << ch;
                first = false;
            }
            cout << " }\n";
        }
    }
};

int main()
{
    // vector<Production> productions = {
    //     {'X', "TnS"}, {'X', "Rm"}, {'T', "q"}, {'T', "#"},
    //     {'S', "p"},   {'S', "#"},  {'R', "om"}, {'R', "ST"}};

    vector<Production> productions ={
        {'S',"ABC"},{'A',"a"},{'A',"#"},{'B',"b"},{'C',"c"},{'C',"#"}
    };

    vector<char> symbols = {'S', 'A', 'B', 'C'};

    GrammarAnalyzer analyzer(productions);

    analyzer.printProductions();
    analyzer.printFirstSets(symbols);
    analyzer.printFollowSets(symbols);

    return 0;
}
