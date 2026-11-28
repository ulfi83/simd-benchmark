#pragma once
#ifndef BRANCHLESS_TOUPPER_TOUPPER_HPP
#define BRANCHLESS_TOUPPER_TOUPPER_HPP

#include <cstddef>

void str_toupper1(char* str, std::size_t count);
void str_toupper2(char* str, std::size_t count);
void str_toupper3(char* str, std::size_t count);
void str_toupper4(char* str, std::size_t count);
void str_toupper5(char* str, std::size_t count);

std::size_t num_uppercase1(const char* str, std::size_t count);
std::size_t num_uppercase2(const char* str, std::size_t count);

#endif //BRANCHLESS_TOUPPER_TOUPPER_HPP
