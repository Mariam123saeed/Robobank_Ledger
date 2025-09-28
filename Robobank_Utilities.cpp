/***********************************************************************************************************************
 * ******************************************* Auther: Mariam Saeed  ***************************************************
 * ******************************************* Date  : 24/9/2025      ***************************************************
************************************************************************************************************************/
#include <iostream>
#include <cmath>
#include <string>
#include "Robobank_Utilities.hpp"

/******************************************************************************************************************/
/*This function is implemented this way to: provide flexible rounding options for financial calculations
It supports both HalfUp and HalfEven rounding policies for precise financial operations*/
int round_to_cents (double value , std::string policy)
{
    int result;
    // Handle HalfUp rounding policy (standard rounding)
    if(policy  == "HalfUp")
    {
        return static_cast<int>(std::round(value));
        std::cout << "Applied HalfUp rounding to: " << value << " -> " << result << std::endl;
    }
    // Handle HalfEven rounding policy (banker's rounding)
    else if (policy  == "HalfEven")
    {
       int floorVal = static_cast<int>(std::floor(value));
       double fraction = value - floorVal;
        // Determine rounding based on fractional part
        if (fraction > 0.5) 
        {
            return floorVal + 1;     // Round up if fraction > 0.5
        }
        else if (fraction < 0.5) 
        {
            return floorVal;        // Round down if fraction < 0.5
        }
        else 
        { 
            // fraction == 0.5 exactly
            if (floorVal % 2 == 0) 
            {
                return floorVal;     // Round down in case Even number   
            } 
            else 
            {
                return floorVal + 1; // Round Up in case odd number  
            }
        }
        std::cout << "Applied HalfEven rounding to: " << value << " -> " << result << std::endl;
    }
    else
    {
        // Default to HalfUp if unknown policy provided
        std::cout << "Warning: Unknown rounding policy, using HalfUp as default" << std::endl;
        result = static_cast<int>(std::round(value));
    }
    
    return result;
     
}
/********************************************************************************************************************** */
/*This function is implemented this way to: validate interest rates and percentages
It ensures rates are within acceptable bounds for financial calculations*/
bool validate_rate(double rate) 
{
    // Check if rate is non-negative and within reasonable bounds
    if (rate >= 0.0 && rate <= 1.0) 
    {
        return true;
    } 
    else 
    {
        std::cout << "Validation failed: Rate " << rate << " is out of bounds!" << std::endl;
        return false;
    }
}
/********************************************************************************************************************** */
/*This function is implemented this way to: ensure financial amounts are non-negative
It prevents negative values in financial transactions which could lead to errors*/
bool validate_non_negative(int amount)
{
    // Check if amount is non-negative
    if (amount >= 0) 
    {
        return true;
    } 
    else 
    {
         std::cout << "Validation failed: Amount " << amount << " is negative!" << std::endl;
        return false;
    }
}
/********************************************************************************************************************** */
/*This function is implemented this way to: calculate percentages of amounts with proper rounding
It's useful for calculating taxes, tips, discounts, and other percentage-based calculations*/    
int percent_of(int amount,double rate,std:: string rounding)
{
    // Validate the rate
    if (!validate_rate(rate)) 
    {
        std::cout << "Error: Invalid rate provided for percentage calculation!" << std::endl;
        return 0;
    }
    // Calculate the portion based on the rate
    double portion = (amount * rate);
    int percent = round_to_cents(portion,rounding);
    std::cout << "Percentage calculated: " << (rate * 100) << "% of $" << (amount / 100.0) << " = $" << (percent / 100.0) << std::endl;
    return percent;
}

