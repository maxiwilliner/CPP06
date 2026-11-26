#include "ScalarConverter.hpp"
#include <cstdlib>
#include <climits>
#include <cfloat>
#include <cmath>
#include <cctype>
#include <iomanip>
#include <limits>
#include <cerrno>

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& other) {
    (void)other;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other) {
    (void)other;
    return *this;
}

ScalarConverter::~ScalarConverter() {}

static bool isNan(double d) {
    return (d != d);
}

static bool isInf(double d) {
    return (d == std::numeric_limits<double>::infinity() ||
            d == -std::numeric_limits<double>::infinity());
}

static void printChar(double d) {
    std::cout << "char: ";
    if (isNan(d) || isInf(d) || d < 0.0 || d > 127.0) {
        std::cout << "impossible" << std::endl;
    } else if (!std::isprint(static_cast<int>(d))) {
        std::cout << "Non displayable" << std::endl;
    } else {
        std::cout << "'" << static_cast<char>(d) << "'" << std::endl;
    }
}

static void printInt(double d) {
    std::cout << "int: ";
    if (isNan(d) || isInf(d) ||
        d < static_cast<double>(INT_MIN) || d > static_cast<double>(INT_MAX)) {
        std::cout << "impossible" << std::endl;
    } else {
        std::cout << static_cast<int>(d) << std::endl;
    }
}

static void printFloat(double d) {
    std::cout << "float: ";
    if (isNan(d)) {
        std::cout << "nanf" << std::endl;
    } else if (isInf(d)) {
        if (d < 0)
            std::cout << "-inff" << std::endl;
        else
            std::cout << "+inff" << std::endl;
    } else {
        float f = static_cast<float>(d);
        if (f == static_cast<long long>(f) && f > -1000000.0f && f < 1000000.0f) {
            std::cout << std::fixed << std::setprecision(1) << f << "f" << std::endl;
            std::cout.unsetf(std::ios::fixed);
        } else {
            std::cout << f << "f" << std::endl;
        }
    }
}

static void printDouble(double d) {
    std::cout << "double: ";
    if (isNan(d)) {
        std::cout << "nan" << std::endl;
    } else if (isInf(d)) {
        if (d < 0)
            std::cout << "-inf" << std::endl;
        else
            std::cout << "+inf" << std::endl;
    } else {
        if (d == static_cast<long long>(d) && d > -1000000.0 && d < 1000000.0) {
            std::cout << std::fixed << std::setprecision(1) << d << std::endl;
            std::cout.unsetf(std::ios::fixed);
        } else {
            std::cout << d << std::endl;
        }
    }
}

void ScalarConverter::convert(const std::string& literal) {
    // 1. Check pseudo-literals
    if (literal == "nan" || literal == "+inf" || literal == "-inf" || literal == "inf") {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: " << literal << "f" << std::endl;
        std::cout << "double: " << literal << std::endl;
        return;
    }
    if (literal == "nanf" || literal == "+inff" || literal == "-inff" || literal == "inff") {
        std::string d_str = literal.substr(0, literal.length() - 1);
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: " << literal << std::endl;
        std::cout << "double: " << d_str << std::endl;
        return;
    }

    // 2. Check char literal
    if (literal.length() == 1 && !std::isdigit(literal[0]) && std::isprint(literal[0])) {
        char c = literal[0];
        int i = static_cast<int>(c);
        float f = static_cast<float>(c);
        double d = static_cast<double>(c);

        printChar(d);
        std::cout << "int: " << i << std::endl;
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << f << "f" << std::endl;
        std::cout << "double: " << d << std::endl;
        std::cout.unsetf(std::ios::fixed);
        return;
    }
    if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'') {
        char c = literal[1];
        int i = static_cast<int>(c);
        float f = static_cast<float>(c);
        double d = static_cast<double>(c);

        printChar(d);
        std::cout << "int: " << i << std::endl;
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << f << "f" << std::endl;
        std::cout << "double: " << d << std::endl;
        std::cout.unsetf(std::ios::fixed);
        return;
    }

    // 3. Check Float literal (ends with f/F, has decimal point or digits)
    if (literal.length() > 1 && (literal[literal.length() - 1] == 'f' || literal[literal.length() - 1] == 'F')) {
        char* endptr = NULL;
        errno = 0;
        double val = std::strtod(literal.c_str(), &endptr);
        if (endptr != literal.c_str() && (*endptr == 'f' || *endptr == 'F') && *(endptr + 1) == '\0') {
            float f = static_cast<float>(val);
            char c = static_cast<char>(f);
            int i = static_cast<int>(f);
            double d = static_cast<double>(f);

            printChar(static_cast<double>(f));
            printInt(static_cast<double>(f));
            printFloat(static_cast<double>(f));
            printDouble(d);
            (void)c;
            (void)i;
            return;
        }
    }

    // 4. Check Double or Int literal
    char* endptr = NULL;
    errno = 0;
    double val = std::strtod(literal.c_str(), &endptr);
    if (endptr != literal.c_str() && *endptr == '\0') {
        // If it has a decimal point, it was written as a double literal
        if (literal.find('.') != std::string::npos) {
            double d = val;
            char c = static_cast<char>(d);
            int i = static_cast<int>(d);
            float f = static_cast<float>(d);

            printChar(d);
            printInt(d);
            printFloat(static_cast<double>(f));
            printDouble(d);
            (void)c;
            (void)i;
            return;
        }

        // Check if fits in int
        errno = 0;
        long lval = std::strtol(literal.c_str(), &endptr, 10);
        if (endptr != literal.c_str() && *endptr == '\0' &&
            errno != ERANGE && lval >= INT_MIN && lval <= INT_MAX) {
            int i = static_cast<int>(lval);
            char c = static_cast<char>(i);
            float f = static_cast<float>(i);
            double d = static_cast<double>(i);

            printChar(static_cast<double>(i));
            std::cout << "int: " << i << std::endl;
            printFloat(static_cast<double>(f));
            printDouble(d);
            (void)c;
            return;
        }

        // Int overflow but valid double
        printChar(val);
        printInt(val);
        printFloat(val);
        printDouble(val);
        return;
    }

    // Invalid literal
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: impossible" << std::endl;
    std::cout << "double: impossible" << std::endl;
}
