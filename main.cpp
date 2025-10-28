#include <exception>
#include <iostream>
#include <span>
#include <string>
#include <string_view>

void largest_pattern_substring(std::string_view substr,
                               const std::string& pattern) {
  size_t max_substr_length = 0;
  size_t pattern_length = pattern.size();

  while (!substr.empty()) {
    size_t current_substr_length = 0;

    for (size_t i = 0; i < substr.size(); ++i) {
      char ch = substr[i];

      // сравниваем текущий символ с символами в паттерне
      if (ch == pattern[current_substr_length % pattern_length]) {
        ++current_substr_length;
      } else {
        break;  // прерываем цикл при несовпадении
      }
    }

    // обновляем максимальную найденную длину
    max_substr_length = std::max(max_substr_length, current_substr_length);

    // удаляем префикс, чтобы перейти к следующим символам в построке
    substr.remove_prefix(std::max(current_substr_length, size_t(1)));
  }

  std::cout << max_substr_length << std::endl;
}

constexpr static std::string pattern = "youit";

int main(int argc, char* argv[]) {
  try {
    // ПРОВЕРКА ВВОДА
    if (argc - 1 < 2) throw std::exception();

    auto test_num = std::stoi(argv[1]);

    if (test_num != argc - 2 || test_num == 0) throw std::exception();

    // для удобной работы инициализируем диапазон
    std::span<char*> tests(argv + 2, test_num);

    for (std::string_view str : tests) {
      largest_pattern_substring(str, pattern);
    }

    return 0;
  }

  // ОБРАБОТКА ИСКЛЮЧЕНИЙ
  catch (...) {
    std::cout << "Error! Wrong Input! Usage: num_of_tests(int) <args>(strings)"
              << '\n';
  }
}
