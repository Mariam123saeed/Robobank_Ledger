#ifndef ROBOBANK_CALCULATOR_HPP
#define ROBOBANK_CALCULATOR_HPP

#include <iostream>
#include <string>

// 1. Balance Operations
int apply_deposit(int balance, int amount);
int apply_withdrawal(int balance, int amount);
int apply_fee(int balance, int fee);

// 2. Interest
int simple_interest(int base, double apr, int days, int day_count_basis, std::string rounding);
int compound_amount(int principal, double apr, int years, int compounds_per_year, std::string rounding);

// 3. Currency Conversion
int fx_convert(int amount,const std::string from_currency,const std::string to_currency,const std::string currencies[],
               const double rates[],int size,const std::string rounding);

// 4. Robobank app            
void display_balance(int balance);
void RoboBank_action(int choice); 
void RoboBank_APP();
 

#endif
