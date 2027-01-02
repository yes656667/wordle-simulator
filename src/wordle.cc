#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <random>

bool endProgram = false;


std::unordered_map<std::string, bool> wordlist;
std::random_device dev;
std::mt19937 rng(dev());

int replace = 0; //b
bool showMode = true; //d
void restoreDefaults()
{
    replace = 0;
    showMode = true;
}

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

    //greens
    for(int i = 0; i < 5; i++)
    {
        if(guess[i] == ans[i])
        {
            feedback[i] = guess[i]-' '; //uppercasing :frog:
            ans[i] = '+';
            guess[i] = '-';
        }
    }

    //yellows (after greens are exhausted)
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

    //revolutionary letter detection
    for(int i = 5; i < guess.length(); i++) 
    {
        feedback += '_';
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

std::vector<std::string> getPossibleWords(std::vector<std::string>& answerlist, std::string totalFeedback, std::vector<std::string> guesses)
{
    std::vector<std::string> possibleWordList;
    for(const std::string& ans : answerlist)
    {
        std::string totalAnsFB = "";
        for(const std::string& guess : guesses) totalAnsFB += wordFeedback(guess, ans); // O(N * M) but M is max 5 so it's basically O(N) :smiler:
        if(totalAnsFB == totalFeedback) possibleWordList.push_back(ans);
    }
    return possibleWordList;
}

/**
 * Simulates Wordle. Takes in an answerlist and optional automatic guesses, then repeats the following forever (until guess == exit):
 * Picks random word
 * Performs automatic guesses
 * Asks for input guess
 * Outputs word feedback _ar_E
 * If guess is incorrect repeats from "Asks for input guess"
 * If guess is correct (or goes over 6 guesses) picks another random word
 */
void wordleSim(std::vector<std::string>& answerlist, std::vector<std::string> guesses, std::string mode)
{
    std::vector<std::string> answerCopy;
    if(replace == 2) answerCopy = answerlist;
    std::string lastans = "";
    std::string lastans2 = "";
    std::string ans = "";
    std::uniform_int_distribution<std::mt19937::result_type> randint(0,answerlist.size()-1);
    while(true && answerlist.size() > 0)
    {   
        if(replace == 1 || replace == 2) randint.param(std::uniform_int_distribution<std::mt19937::result_type>::param_type(0, answerlist.size()-1));

        //picks a random word that is not one of the last two
        int ansIndex = randint(rng);
        ans = answerlist[ansIndex];
        while((ans == lastans || ans == lastans2) && answerlist.size() > 3)
        {
            ansIndex = randint(rng);
            ans = answerlist[ansIndex];
        }
        lastans2 = lastans;
        lastans = ans;
        
        std::cout << "\nDone! Guess: \n";

        std::string guess = "";
        std::string feedbackUI = "";
        std::string totalFeedback = "";
        std::vector<std::string> totalGuesses;
        for(int i = 0; guess != ans && i < 6; i++)
        {
            //Automatic guessing
            if(guesses.size() > i && guesses[i] != "") guess = guesses[i];
            else std::cin >> guess;
            

            //Check if guess is valid
            while(guess.length() != 5 || (!wordlist[guess]))
            {
                //How to exit the program normally
                if(guess == "exit" || guess == "quit")
                {
                    endProgram = true;
                    return;
                }
                if(guess == "back") return;
                if(guess == "skip") break;

                if(guess == "size") std::cout << "Words left: " << answerlist.size() << '\n';
                else if(guess == "word") 
                {
                    std::vector<std::string> wordsLeft = getPossibleWords(answerlist, totalFeedback, totalGuesses);
                    for(int j = 0; j < wordsLeft.size(); j++)
                    {
                        std::cout << wordsLeft[j] << '\t';
                        if(j % 6 == 5) std::cout << '\n';
                    }
                    std::cout << '\n';
                }
                else std::cout << "Invalid guess.\n";
                std::cin >> guess;
            }
            if(guess == "skip") break;


            //add feedback to feedback data
            std::string feedback = wordFeedback(guess, ans);

            feedbackUI += guess + " - " + feedback + "\n";
            totalGuesses.push_back(guess);
            totalFeedback += feedback;

            //clear terminal for organization
            system("cls");

            //output current total feedback
            if(showMode) std::cout << "Mode: " << mode << '\n';
            std::cout << feedbackUI;
        }

        //no replace mode
        if(replace == 1 || replace == 2) answerlist.erase(answerlist.begin() + ansIndex);
        if(replace == 2 && answerlist.size() == 0) answerlist = answerCopy;
    }
}

std::vector<std::string> modeFilter(std::vector<std::string>& answerlist, std::vector<std::string> starters, std::vector<std::string> starterFBs, std::vector<std::string> guesses, std::string mode)
{
    //A map of a feedback string from the automatic guesses into the list of words that match that feedback
    std::unordered_map<std::string, std::vector<std::string>> wordsLeft;

    //The new answer list after filtering
    std::vector<std::string> newlist;

    //Time to filter answers from answerlist
    for(std::string s : answerlist)
    {
        //Flag for if the answer is valid
        bool validAns = true;

        //The total feedback string (for d and e)
        std::string totalFB = "";

        for(int i = 0; i < starters.size(); i++)
        {
            //checks if the feedback from each word in the filter matches this specific answer
            std::string fb = wordFeedback(starters[i], s);

            //if one of them doesn't match then kill it
            if(fb != starterFBs[i])
            {
                validAns = false;
                break;
            }
        }

        if(validAns)
        {
            //this is one of the words that works :) if there are too many or too little then d and e will kill it later
            if(mode.length() > 4) 
            {
                for(const std::string s2 : guesses) totalFB += wordFeedback(s2, s);
                wordsLeft[totalFB].push_back(s);
            }
            else newlist.push_back(s);
        }
    }
    if(mode.length() > 5)
    {
        //execution chamber for too unique/too common possibilities, quite self-explanatory
        for(std::unordered_map<std::string, std::vector<std::string>>::iterator it = wordsLeft.begin(); it != wordsLeft.end(); it++)
        {
            bool wordCountMatches = false;
            
            //e can be a two-digit
            int wordsLeftGiven = std::stoi(mode.substr(5));
            if(mode[4] == '=') wordCountMatches = it->second.size() == wordsLeftGiven;
            else if(mode[4] == '<') wordCountMatches = it->second.size() < wordsLeftGiven;
            else if(mode[4] == '>') wordCountMatches = it->second.size() > wordsLeftGiven;
            if(wordCountMatches)
            {
                for(std::string s : it->second)
                {
                    newlist.push_back(s);
                }
            }
        }
    }
    return newlist;
}

int main() {

    //Reading files and extracting into map and vector
    std::vector<std::string> answerlistsideB;
    std::ifstream f("../data/wordlist.txt");
    std::string s;
    
    while(std::getline(f, s))
    {
        wordlist[s] = true;
        answerlistsideB.push_back(s);
    }

    f.close();

    std::ifstream af("../data/answerlist.txt");
    std::vector<std::string> answerlist;
    answerlist.reserve(2315);
    std::string s2;
    while(std::getline(af, s2))
    {
        answerlist.push_back(s2);
    }  
    af.close();
    
    //Gets the mode from the user
    std::string mode;

    while(endProgram == false)
    {
        restoreDefaults();
        std::cout << "Mode (*a.bcde): ";
        std::cin >> mode;
        std::string totalMode = mode;
        std::vector<std::string>* answerlistPtr = &answerlist;
        while(mode.length() == 2 || (mode.length() > 2 && mode[1] != '.')) 
        {
            if(mode[0] == 'a')
            {
                replace = 1;
            }
            if(mode[0] == 'b')
            {
                answerlistPtr = &answerlistsideB;
            }
            if(mode[0] == 'c')
            {
                replace = 2;
            }
            if(mode[0] == 'd')
            {
                showMode = false;
            }
            if(mode[1] != '.') mode = mode.substr(1);
        }
        //The filtering guesses
        std::vector<std::string> starters;

        //How the answers are filtered
        std::vector<std::string> starterFBs;

        //The automatic guesses
        std::vector<std::string> guesses;

        //The new answer list after filtering
        std::vector<std::string> newlist;

        if(mode.length() > 0)
        {
            starters.resize(mode[0]-48);
            starterFBs.resize(mode[0]-48);
        }
        if(mode.length() > 2)
        {
            guesses.resize(mode[2]-48);
        }

        if(mode == "exit") return 0;

        if(mode == "0") newlist = answerlist;

        else if(mode.length() > 0)
        {
            //format checker
            if(mode[2] > '5' || mode[2] < '0')
            {
                std::cout << "Invalid Mode. [ENTER] to continue.\n";
                return -1;
            }
            if(mode.length() > 1 && mode[1] != '.')
            {
                std::cout << "Invalid Mode. [ENTER] to continue.\n";
                return -1;
            }
            //getting filtering inputs
            for(int i = 0; i < mode[0]-48; i++) std::cin >> starters[i] >> starterFBs[i];

            //if the mode is this long then there is b, which does automatic guesses
            if(mode.length() > 2)
            {
                for(int i = 0; i < mode[2]-48; i++)
                {
                    //what c does
                    if(mode.length() > 3 && mode[3] > i+48)
                    {
                        guesses[i] = starters[i];
                        continue;
                    }

                    //gets the other guesses manually
                    std::cin >> guesses[i];
                }
            }

            newlist = modeFilter(*answerlistPtr, starters, starterFBs, guesses, mode);
            
        }
        //checker
        if(newlist.size() == 0) 
        {
            std::cout << "No possible words. [ENTER] to continue.\n";
            std::string garb;
            std::getline(std::cin, garb);
            std::getline(std::cin, garb);
            system("cls");
            continue;
        }

        //it begins
        if(starters.size() > 0) totalMode += "\nFilters:";
        for(int i = 0; i < starters.size(); i++) totalMode += ' ' + starters[i] + ' ' + starterFBs[i];
        wordleSim(newlist, guesses, totalMode);
        system("cls");
    }
}