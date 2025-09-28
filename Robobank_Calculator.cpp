/***********************************************************************************************************************
 * ******************************************* Auther: Mariam Saeed  ***************************************************
 * ******************************************* Date  : 24/9/2025      ***************************************************
************************************************************************************************************************/

#include <iostream>
#include <cmath>
#include <string>
#include "Robobank_Utilities.hpp"
#include "Robobank_Calculator.hpp"

/******************************************************************************************************************/
/*This function is implemented this way to: handle deposit operations while ensuring data validation
It checks if the deposit amount is non-negative before processing the transaction*/
int apply_deposit(int balance, int amount)
{
    // Validate that the deposit amount is non-negative
    if (!validate_non_negative(amount)) 
    {
        std::cout << "Error: Deposit amount cannot be negative!" << std::endl;
        // Return original balance if validation fails 
        return balance; 
    }
    // Add the deposit amount to the current balance
    balance = balance + amount ;
    std::cout << "Deposit successful: $" << (amount / 100.0) << " added to account" << std::endl;
    return balance;
}
/******************************************************************************************************************/
/*This function is implemented this way to: handle withdrawal operations with proper validation
It ensures withdrawal amounts are non-negative but allows overdrafts (negative balances) 
since overdraft rules are handled later by Accounts module.*/
int apply_withdrawal(int balance, int amount)
{
    // Validate that the withdrawal amount is non-negative
    if (!validate_non_negative(amount)) 
    {
        std::cout << "Error: Withdrawal amount cannot be negative!" << std::endl;
        return balance; 
    }
    
    // Subtract the withdrawal amount from the current balance
    // NOTE: Overdrafts are allowed - negative balances are handled by Accounts module
    balance = balance - amount;
    std::cout << "Withdrawal successful: $" << (amount / 100.0) << " deducted from account" << std::endl;
    std::cout << "New balance: $" << (balance / 100.0) << std::endl;
    
    return balance;
}
/*******************************************************************************************************************/
/*This function is implemented this way to: apply fees to an account with validation
It ensures fee amounts are non-negative and properly deducted*/
int apply_fee(int balance, int fee)
{
    // Validate that the fee amount is non-negative
    if (!validate_non_negative(fee)) 
    {
        std::cout << "Error: Fee amount cannot be negative!" << std::endl;
         // Return original balance if validation fails
        return balance;
    }
    balance = balance - fee ;
    std::cout << "Fee applied: $" << (fee / 100.0) << " deducted from account" << std::endl;
    std::cout << "New balance: $" << (balance / 100.0) << std::endl;
    return balance;
}
/*****************************************************************************************************************/
/*This function is implemented this way to: calculate simple interest using the formula I = P * R * T
It handles different day count conventions and rounding policies*/
int simple_interest(int base, double apr, int days, int day_count_basis, std:: string rounding)
{
    // Validate the interest rate
    if (!validate_rate(apr)) 
    {
        std::cout << "Error: Invalid interest rate provided!" << std::endl;
        return 0; // Return 0 if validation fails
    }
    // Calculate interest using the formula: I = P * R * (days/day_count_basis) / 100
    double interest = (base * apr * (static_cast<double>(days) / day_count_basis))/100;
    // Apply the specified rounding policy
    int result= round_to_cents(interest,rounding);
    std::cout << "Simple interest calculated: $" << (result / 100.0) << std::endl;
    return result;

}
/********************************************************************************************************************/
/*This function is implemented this way to: calculate compound interest using the formula A = P(1 + r/n)^(nt)
It handles multiple compounding periods per year and different rounding methods*/
int compound_amount(int principal, double apr, int years, int compounds_per_year, std::string rounding)
{
    // Validate the interest rate
    if (!validate_rate(apr)) 
    {
        std::cout << "Error: Invalid interest rate provided!" << std::endl;
        return principal; // Return principal if validation fails
    }
    // Calculate the periodic interest rate
    double rate_per_time = apr / compounds_per_year;
    // Calculate the total number of compounding periods
    int total_time = years * compounds_per_year;
    // Calculate future value using compound interest formula
    double future_value = principal * (std::pow(rate_per_time +1,total_time)) ;
    // Apply the specified rounding policy
    int result = round_to_cents(future_value, rounding);
    std::cout << "Compound amount calculated: $" << (result / 100.0) << std::endl;
    return result;
}
/******************************************************************************************************************/
/*This function is implemented this way to: convert currency amounts using exchange rates
It searches for currency codes in arrays and performs conversion through USD as base currency*/
int fx_convert(int amount,const std::string from_currency,const std::string to_currency,const std::string currencies[],const double rates[],int size,const std::string rounding)
{
    double from_rate = -1 ;
    double to_rate = -1 ;
    // Search for both currency codes in the arrays
    for (int i= 0;i<size;i++)
    {
        if(currencies[i] == from_currency)
        {
            from_rate =  rates[i];
        }
        if(currencies[i] == to_currency)
        {
            to_rate = rates[i];
        }
    } 
    // Check if both currencies were found
    if (from_rate == -1 || to_rate == -1)
    {
        std::cout << "Error: Currency not found in FX table" << std::endl;
        return amount; // Return original amount if currency not found
    }
    //Convert from source currency to USD 
    double amount_in_usd = amount / from_rate;
    //Convert from USD to target currency
    double converted = amount_in_usd * to_rate;
    // Apply the specified rounding policy
    int result = round_to_cents(converted, rounding);
    std::cout << "Currency conversion: " << (amount / 100.0) << " " << from_currency << " = " << (result / 100.0) << " " << to_currency << std::endl;
    return result;
}
 