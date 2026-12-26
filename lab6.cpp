#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <cstring>
#include <type_traits>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

void CheckFile(std::ifstream& fin) {
    if (!fin) throw std::runtime_error("Input file error");
    fin >> std::ws;
    if (fin.peek() == EOF) throw std::runtime_error("Input file is empty");
}

template <typename T>
T validInput(std::istream& in) {
    T input{};
    std::string line;
    size_t pos = 0;
    if (!(in >> line)) throw std::runtime_error("Not enough data");
    if constexpr (std::is_integral_v<T>) input = std::stoi(line, &pos);
    else if constexpr (std::is_floating_point_v<T>) input = std::stod(line, &pos);
    else if constexpr (std::is_same_v< T, char*>) {
        input = new char[line.length() + 1];
        std::strcpy(input, line.c_str());
        pos = line.length();
    }
    if (pos != line.length()) throw std::invalid_argument("Wrong input");
    return input;
}

template <typename T>
void printMatrix(T** matrix, int size, std::ostream& out) {
    for (size_t i = 0; i < size; ++i) {
        for (size_t j = 0; j < size; ++j) {
            out << std::setw(15) << matrix[i][j] << '\t';
        }
        out << '\n';
    }
} 

template <typename T>
void ControlledSet(T** matrix, int size, std::istream& in) {
    for (size_t i = 0; i < size; ++i) {
        for (size_t j = 0; j < size; ++j) {
            matrix[i][j] = validInput<T>(in);
        }
    }
}

template <typename T>
void SetRandomly(T** matrix, int size) {
    std::cout << "Input interval of values\n";
    T left = validInput<T>(std::cin);
    T right = validInput<T>(std::cin);
    if (left > right) std::swap(left, right);
    std::random_device rd;
    std::mt19937 gen(rd());
    if constexpr (std::is_integral_v<T>) {
        std::uniform_int_distribution<int> dist(left, right);
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                matrix[i][j] = dist(gen);
            }
        }
    }
    else if constexpr (std::is_floating_point_v<T>) {
        std::uniform_real_distribution<double> dist(left, right);
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                matrix[i][j] = dist(gen);
            }
        }
    }
};

int choose(const char* options) {
    std::cout << options;
    int choice = validInput<int>(std::cin);
    return choice;
}

template <typename T>
T** CreateMatrix(int size) {
    T** matrix = new T*[size];
    for (size_t i = 0; i < size; ++i) {
        matrix[i] = new T[size]{};
    }
    return matrix;
}

template <typename T>
void DeleteMatrix(T** matrix, int size) {
    if (matrix != nullptr) {
        for (size_t i = 0; i < size; ++i) {
            if constexpr (std::is_same_v<T, char*>) {
                for (size_t j = 0; j < size; ++j) {
                    delete[] matrix[i][j];
                }
            }
            delete[] matrix[i];
        }
        delete[] matrix;
    }
}

template <typename T>
void Trans(T** to, T** from, int size) {
    for (size_t i = 0; i < size; ++i) {
        for (size_t j = 0; j < size; ++j) {
            if constexpr (std::is_same_v<T, char*>) {
                char* element = new char[std::strlen(from[j][i]) + 1];
                std::strcpy(element, from[j][i]);
                to[i][j] = element;
            }
            else to[i][j] = from[j][i];
        }
    }
}

template <typename T> 
void FirstMode(T** ref, T** transposed, int size) {
    ControlledSet<T>(ref, size, std::cin);
    std::ofstream fout("result.txt");
    if (!fout) throw std::runtime_error("Cannot create output file");
    Trans(transposed, ref, size);
    printMatrix<T>(transposed, size, fout);
}

template <typename T>
void LastMode(T** ref, T** transposed, int size) {
    std::ifstream fin("input.txt");
    CheckFile(fin);
    ControlledSet(ref, size, fin);
    Trans(transposed, ref, size);
    printMatrix<T>(transposed, size, std::cout);
}

template <typename T>
void NumericMatrix(int size) {
    const char setstr[] = "Choose work mode :\n1) setting from console, output to the text file\n"
        "2) setting randomly, output to the text file\n3) setting from the text file, output to console\n";
    int set = choose(setstr);
    if (set < 1 || set > 3) throw std::out_of_range("Input is out of options range");
    T** matrix = CreateMatrix<T>(size);
    T** transposed = CreateMatrix<T>(size);
    try {
        if (set == 1) FirstMode<T>(matrix, transposed, size);
        else if (set == 2) {
            SetRandomly<T>(matrix, size);
            std::ofstream fout("result.txt");
            if (!fout) throw std::runtime_error("Cannot create output file");
            std::cout << "Here's the source matrix :\n";
            printMatrix<T>(matrix, size, std::cout);
            std::cout << "Result is in result.txt";
            Trans(transposed, matrix, size);
            printMatrix<T>(transposed, size, fout);
        }
        else LastMode<T>(matrix, transposed, size);
        DeleteMatrix(matrix, size);
        DeleteMatrix(transposed, size);
    }
    catch (std::exception& e) {
        DeleteMatrix(matrix, size);
        DeleteMatrix(transposed, size);
        throw;
    }
}

void CharMatrix(int size) {
    const char setstr[] = "Choose work mode :\n1) setting from console, output to the text file\n"
        "2) setting from the text file, output to console\n";
    int set = choose(setstr);
    if (set < 1 || set > 2) throw std::out_of_range("Input is out of options range");
    char*** matrix = CreateMatrix<char*>(size);
    char*** transposed = CreateMatrix<char*>(size);
    try {
        if (set == 1) FirstMode<char*>(matrix, transposed, size);
        if (set == 2) LastMode<char*>(matrix, transposed, size);
        DeleteMatrix(matrix, size);
        DeleteMatrix(transposed, size);
    }
    catch (std::exception& e) {
        DeleteMatrix(matrix, size);
        DeleteMatrix(transposed, size);
        throw;
    }
}

int main() {
    const char type_data[] = "Choose type of the values to work with:\n"
        "1) integer numbers\n2) double numbers\n3) char literals\n";
    try {
        int size = choose("Input size of the matrix under 100\n");
        if (size < 1 || size > 100) throw std::out_of_range("Size of the matrix must be between 1 and 100");
        int data_type = choose(type_data);
        switch (data_type) {
        case 1: NumericMatrix<int>(size);
            break;
        case 2: NumericMatrix<double>(size);
            break;
        case 3: CharMatrix(size);
            break;
        default: throw std::invalid_argument("Wrong input");
        }
    }
    catch (std::exception& e) {
        std::cout << e.what();
    }
}
