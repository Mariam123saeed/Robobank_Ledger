#ifndef ROBOBANK_UTILITIES_HPP
#define ROBOBANK_UTILITIES_HPP

#include <iostream>
#include <string>

int round_to_cents (double value , std::string policy);
bool validate_rate(double rate);
bool validate_non_negative(int amount);
int percent_of(int amount,double rate,std:: string rounding);


#endif