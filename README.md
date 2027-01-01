Play in your terminal :smiler:

Mode format -> *a.bcde

The dot is there to check if the mode is valid; the other checks in place are that the first digit is from 0-5, and that if there are no possible words after filtering, or a major mode formatting error, then the program will end.

To simulate regular Wordle, "Mode: 0" is sufficient.

# \* - Mode Toggles

**\* - if 'a', enters "no replace" mode**

No replace mode will not repeat answers and end the program when there are no more. Perfect for testing memory! Otherwise, leave a _ in that position (or don't, future formats may require it though)

**\* - if 'b', enters "side B" mode**

Side B mode will take the answer list of the possible guesses list, instead of the possible answers list. Using this correctly could give you information about possible words with certain letter combinations.

**\* - if 'c', enters "full replace" mode**

Full replace mode acts like no replace mode, but when the answer list is empty, it replaces all words at once. This is good for avoiding dry streaks for certain words that will occur in normal mode.

**\* - if 'd', enters "clean" mode**

Won't show the mode at the top of the terminal. Good if you're used to how it was before.

# **a - # of guesses to filter answers for**

For example:

Mode: 2

The input after should be of the format:
```
crane __a_E
lambs _A___
```
Then the answer list will filter for words that will give `__a_E` for crane and `_A___` for lambs, which are WAIVE, GAFFE, GAUZE, VAGUE, GAUGE, HAUTE, and PAYEE. To sate curiosity, BUGGY is an optimal guess here.


# **b - # of guesses to perform automatically (For tree practice should be a+1)**

# **c - # of automatic guesses taken from filter list (For tree practice should be b-1, which is a)**

For example: 
```
Mode: 2.3
crane _____
sloth _____
crane sloth pudgy
```
...will filter for words that share no letters with crane or sloth, then on each wordy start, automatically guesses crane sloth pudgy for you.
```
Mode: 2.32
crane _____
sloth _____
pudgy
```
...will do the same thing, but since c = 2, the first two automatic guesses were taken from the word filtering (crane, sloth).

# **d - one of <, >, or =**

# **e - # of words left after all automatic guesses have been executed, can be 2-digit**

For example:
```
Mode: 1.21=1
crane _____
sloth
```
...will filter for words that are the only word left after guessing crane and sloth. Some words like this include:
```
sloth s_oT_ -> GUSTO
sloth S___h -> SUSHI
sloth s_O__ -> KIOSK
...
```
If d is < or > then it is quite self-explanatory what happens.


Extra thing(s) to note:
- If there are four or more words in the possible answer list, then the word can never be any of the last two, for variance. There is currently no configuration for this.
- Guessing `exit` or `quit` will exit the program.
- Guessing `back` will go back to mode selection.
- Guessing `skip` will skip the word.
- Guessing `word` will show the possible words from the given information.
- Guessing `size` will show the number of words in the wordlist, or remaining words in no-replace mode including the current word. (as of v1.3.1)

- Filtering with extra letters works. For example, `1 _____y _____y` will filter for all words that have a y.

- Failing will not do anything different than guessing correctly (yes this means you have no way to tell if you got it on guess 6); this is more of a practice tool than a game.
- If you hadn't gathered it already, \_ is gray, lowercase letters are yellow, uppercase letters are green.