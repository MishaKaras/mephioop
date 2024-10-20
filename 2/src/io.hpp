/**
 * @file io.hpp
 * @brief Declaration of input-output utility functions.
 * 
 * This file contains the declarations of utility functions for handling input 
 * and output operations, including error processing, reading integers and 
 * doubles, and string manipulation.
 */

#ifndef IO_HPP
#define IO_HPP
#include <iostream>
#include <limits>
#include <string>
namespace Prog2 {
    /// @brief Processes input errors and clears the input stream.
    /// @param in The input stream to process.
    /// This function handles errors that occur during input operations. It clears 
    /// the error state of the input stream and ignores the rest of the current line.
    void process_error(std::istream& in);
    /// @brief Reads an integer from the input stream within a specified range.
    /// @param in The input stream to read from.
    /// @param min The minimum acceptable value (default is the lowest possible integer).
    /// @param max The maximum acceptable value (default is the highest possible integer).
    /// @return The integer value read from the input stream.
    int getint(std::istream& in, int min = std::numeric_limits<int>::lowest(), int max = std::numeric_limits<int>::max());
    /// @brief Reads a double from the input stream.
    /// @param in The input stream to read from.
    /// @return The double value read from the input stream.
    double getdouble(std::istream& in);
    /// @brief Reads a line of text from the input stream.
    /// @param in The input stream to read from.
    /// @return The line of text read from the input stream.
    std::string readline(std::istream& in);
    /// @brief Trims whitespace from both ends of a string.
    /// @param str The string to trim.
    /// @return A new string with whitespace removed from both ends.
    std::string trim(const std::string& str);
}
#endif