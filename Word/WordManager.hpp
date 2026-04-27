#pragma once
#include <vector>
#include <string>

class WordManager {
private:
    std::vector<std::string> words;
    std::string currentWord;
    std::string hiddenWord;
    int lives = 6;

public:
    void loadWords(const std::string& filename);
    void chooseRandomWord();
    bool guessLetter(char c);

    std::string getHiddenWord() const;
    std::string getWord() const;

    bool isComplete() const;
    bool isGameOver() const;
    int getLives() const;
};