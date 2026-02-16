#include <chrono>
#include <iostream>
#include <thread>
#include <unistd.h>

const unsigned int DEFAULT_WPM = 300;

std::chrono::milliseconds calculateDelayMsFromWpm(int wpmRate) {
  double wordsPerSecond = static_cast<double>(wpmRate) / 60.0;
  double displayTimeSeconds = static_cast<double>(1) / wordsPerSecond;

  return std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(displayTimeSeconds));
}

std::string highlightWord(std::string word) {
  std::string final;
  unsigned int length = word.length();
  bool longword = length > 7;
  std::string buffer = "   ";
  if (length > 2) {
    final += word[0];
    word.erase(0, 1);
    buffer.erase(0, 1);
  }
  if (longword) {
    final += word[0];
    word.erase(0, 1);
    buffer.erase(0, 1);
  }
  final += "\x1b[1m";
  final += "\033[1;31m";
  final += word[0];
  word.erase(0, 1);
  final += "\x1b[0m";
  final += "\033[0m";
  final += word;

  return buffer + final;
}

void presentWord(const std::string word, const unsigned int wpm) {
  // Clear the line
  std::cout << "\33[2K\r";
  // Print the word
  std::cout << highlightWord(word) << std::flush;
  // Delay
  std::this_thread::sleep_for(calculateDelayMsFromWpm(wpm));
  // Pause longer on the end of sentances.
  if (word[word.length() - 1] == ',')
    std::this_thread::sleep_for(calculateDelayMsFromWpm(wpm * 2));
  else if (word[word.length() - 1] == '.')
    std::this_thread::sleep_for(calculateDelayMsFromWpm(wpm));
}

int main(int argc, char *argv[]) {
  unsigned int wpm = DEFAULT_WPM;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-w" || arg == "--words-per-minute") {
      if (i + 1 < argc) {
        wpm = std::stof(argv[++i]);
      }
    }
  }

  // Disable cursor blinking
  std::cout << "\033[?25l";

  while (!std::cin.eof()) {
    std::string word;
    std::cin >> word;
    presentWord(word, wpm);
  }

  // Re-enable cursor blinking
  std::cout << "\033[?25h";
  return 0;
}
