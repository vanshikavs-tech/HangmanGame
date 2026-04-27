#include "WordManager.hpp"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

void WordManager::loadWords(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;

    while (file >> word) {
        words.push_back(word);
    }
}

void WordManager::chooseRandomWord() {
    std::srand(std::time(nullptr));
    currentWord = words[std::rand() % words.size()];
    hiddenWord = std::string(currentWord.size(), '_');
    lives = 6;
}

bool WordManager::guessLetter(char c) {
    bool found = false;

    for (int i = 0; i < currentWord.size(); i++) {
        if (std::toupper(currentWord[i]) == c) {
            hiddenWord[i] = currentWord[i];
            found = true;
        }
    }

    if (!found) lives--;

    return found;
}

std::string WordManager::getHiddenWord() const {
    return hiddenWord;
}

std::string WordManager::getWord() const {
    return currentWord;
}

bool WordManager::isComplete() const {
    return hiddenWord == currentWord;
}

bool WordManager::isGameOver() const {
    return lives <= 0;
}

int WordManager::getLives() const {
    return lives;
}