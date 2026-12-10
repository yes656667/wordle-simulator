#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <random>

std::unordered_map<std::string, bool> wordlist;
std::random_device dev;
std::mt19937 rng(dev());

void debug()
{
    std::cout << "hi\n";
}
void debug(int n)
{
    std::cout << "hi\n" << n << "\n";
}
void debug(std::string n)
{
    std::cout << "hi\n" << n << "\n";
}

std::string wordFeedback(std::string guess, std::string ans)
{
    std::string feedback = "_____";
    for(int i = 0; i < 5; i++)
    {
        if(guess[i] == ans[i])
        {
            feedback[i] = guess[i]-' '; //uppercasing :frog:
            ans[i] = '+';
            guess[i] = '-';
        }
    }
    for(int i = 0; i < 5; i++) //yeah I'd use a map to make it not O(N^2) but no one's doing a 4000 letter wordle anyways
    {
        for(int j = 0; j < 5; j++)
        {
            if(guess[i] == ans[j])
            {
                feedback[i] = guess[i];
                ans[j] = '_';
                break;
            }
        }
    }
    return feedback;
}



void wordleSim(std::vector<std::string>& answerlist, std::vector<std::string> guesses)
{
    std::string lastans = "";
    std::string lastans2 = "";
    std::string ans = "";
    std::uniform_int_distribution<std::mt19937::result_type> randint(0,answerlist.size()-1);
    while(true)
    {   
        if(answerlist.size() > 2) ans = answerlist[randint(rng)];
        while((ans == lastans || ans == lastans2) && answerlist.size() > 2)
        {
            ans = answerlist[randint(rng)];
        }
        lastans2 = lastans;
        lastans = ans;
        std::cout << "\nDone! Guess: \n";
        std::string guess = "";
        

        std::string feedbackUI = "";

        for(int i = 0; guess != ans && i < 6; i++)
        {
            if(guesses.size() > i && guesses[i] != "") guess = guesses[i];
            else std::cin >> guess;
            if(guess == "exit") return;
            while(guess.length() != 5 || (!wordlist[guess]))
            {
                std::cout << "Invalid guess.\n";
                std::cin >> guess;
            }
            feedbackUI += guess + " - " + wordFeedback(guess, ans) + "\n";
            std::cout << "\n\n\n\n\n\n\n\n\n" + feedbackUI;
        }
    }
}

int main() {
    std::ifstream f("wordlist.txt");
    std::string s;
    
    while(std::getline(f, s))
    {
        wordlist[s] = true;
    }

    f.close();

    std::ifstream af("answerlist.txt");
    std::vector<std::string> answerlist;
    answerlist.reserve(2315);
    std::string s2;
    while(std::getline(af, s2))
    {
        answerlist.push_back(s2);
    }  
    af.close();
    
    std::string mode;
    std::cout << "Mode: ";
    std::cin >> mode;
    
    std::vector<std::string> starters;
    std::vector<std::string> starterFBs;
    std::vector<std::string> guesses;
    std::vector<std::string> newlist;
    std::unordered_map<std::string, std::vector<std::string>> wordsLeft;


    if(mode.length() > 0)
    {
        starters.resize(mode[0]-48);
        starterFBs.resize(mode[0]-48);
    }
    if(mode.length() > 2)
    {
        guesses.resize(mode[2]-48);
    }

    if(mode == "0")
    {
        newlist = answerlist;
    }

    else if(mode.length() > 0)
    {
        for(int i = 0; i < mode[0]-48; i++) std::cin >> starters[i] >> starterFBs[i];

        if(mode.length() > 2)
        {
            for(int i = 0; i < mode[2]-48; i++)
            {
                
                if(mode.length() > 3 && mode[3] > i+48)
                {
                    guesses[i] = starters[i];
                    continue;
                }
                std::cin >> guesses[i];
            }
        }
        for(std::string s : answerlist)
        {
            bool validAns = true;
            std::string totalFB = "";
            for(int i = 0; i < starters.size(); i++)
            {
                std::string fb = wordFeedback(starters[i], s);
                if(fb != starterFBs[i])
                {
                    validAns = false;
                    break;
                }
            }
            if(validAns)
            {
                if(mode.length() > 4) 
                {
                    for(const std::string s2 : guesses) totalFB += wordFeedback(s2, s);
                    wordsLeft[totalFB].push_back(s);
                }
                else newlist.push_back(s);
            }
        }
        if(mode.length() > 4)
        {
            for(std::unordered_map<std::string, std::vector<std::string>>::iterator it = wordsLeft.begin(); it != wordsLeft.end(); it++)
            {
                bool wordCountMatches = false;
                if(mode.length() > 5)
                {
                    if(mode[4] == '=') wordCountMatches = it->second.size() == mode[5]-48;
                    else if(mode[4] == '>') wordCountMatches = it->second.size() < mode[5]-48;
                    else if(mode[4] == '<') wordCountMatches = it->second.size() > mode[5]-48;
                }
                else wordCountMatches = it->second.size() <= mode[4]-48;
                if(wordCountMatches)
                {
                    for(std::string s : it->second)
                    {
                        newlist.push_back(s);
                    }
                }
            }
        }
    }
    if(newlist.size() == 0) return 0;
    wordleSim(newlist, guesses);
}