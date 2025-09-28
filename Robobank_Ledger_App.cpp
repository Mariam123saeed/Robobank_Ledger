/***********************************************************************************************************************
 * ******************************************* Auther: Mariam Saeed  ***************************************************
 * ******************************************* Date  : 25/9/2025      ***************************************************
************************************************************************************************************************/

#include <iostream>
#include <memory>
#include <cstring>
#include "Robobank_Ledger.hpp"
#include "Robobank_Calculator.hpp"

/********************************************************************************************************************** */
/*This function is implemented this way to: demonstrate each ledger function individually with user input
It uses smart pointers for memory management and allows users to test each function separately.*/

void test_ledger_functions()
{
    std::cout << "=== RoboBank Ledger Functions Test ===" << std::endl;
    
    const int AC_CAPACITY = 10;
    const int TX_CAPACITY = 10;
    
     
    std::unique_ptr<const char*[]> account_ids = std::make_unique<const char*[]>(AC_CAPACITY);
    std::unique_ptr<int[]> account_balances = std::make_unique<int[]>(AC_CAPACITY);
    std::unique_ptr<const char*[]> transaction_ids = std::make_unique<const char*[]>(TX_CAPACITY);
    std::unique_ptr<int[]> transaction_types = std::make_unique<int[]>(TX_CAPACITY);
    std::unique_ptr<int[]> transaction_amounts = std::make_unique<int[]>(TX_CAPACITY);
    std::unique_ptr<std::string> current_account = std::make_unique<std::string>("");
    
    int account_count = 0;     //Number of accounts that can be stored
    int transaction_count = 0;  //Number of transactions that can be stored
    
    // Initialize arrays
    for (int i = 0; i < AC_CAPACITY; i++) {
        account_balances[i] = 0;
        account_ids[i] = nullptr;
    }
    
    while (1) {
        int choice;
        std::cout << "\n=== Ledger Functions Menu ===" << std::endl;
        std::cout << "1. Find Account Index" << std::endl;
        std::cout << "2. Create Account" << std::endl;
        std::cout << "3. Apply One Transaction" << std::endl;
        std::cout << "4. Apply All Transactions" << std::endl;
        std::cout << "5. Get Balance of Account" << std::endl;
        std::cout << "6. Bank Summary" << std::endl;
        std::cout << "7. Show All Accounts" << std::endl;
        std::cout << "8. Exit" << std::endl;
        std::cout << "Enter your choice (1-8): ";
        std::cin >> choice;
        
        switch (choice) {
            case 1: // Find Account Index
            {
                std::cout << "\n--- Find Account Index ---" << std::endl;
                std::cout << "Enter account ID to search for: ";
                std::cin >> *current_account;
                
                int index = find_account_index(account_ids.get(), account_count, current_account->c_str());
                if (index != -1) {
                    std::cout << "Account found at index: " << index << std::endl;
                    std::cout << "Balance: " << account_balances[index] << " cents" << std::endl;
                } else {
                    std::cout << "Account not found!" << std::endl;
                }
                break;
            }
            
            case 2: // Create Account
            {
                std::cout << "\n--- Create Account ---" << std::endl;
                std::cout << "Enter new account ID: ";
                std::cin >> *current_account;
                
                int index = get_or_create_account(account_ids.get(), account_balances.get(), 
                                                AC_CAPACITY, account_count, current_account->c_str());
                if (index != -1) 
                {
                    std::cout << "Account created successfully at index: " << index << std::endl;
                    std::cout << "Total accounts: " << account_count << std::endl;
                } 
                else
                {
                    std::cout << "Failed to create account!" << std::endl;
                }
                break;
            }
            
            case 3: // Apply One Transaction
            {
                std::cout << "\n--- Apply One Transaction ---" << std::endl;
                std::cout << "Transaction types: 0=Deposit, 1=Withdrawal, 2=Fee, 3=Interest, 4=TransferIn, 5=TransferOut" << std::endl;
                
                std::cout << "Enter account ID: ";
                std::cin >> *current_account;
                
                int type, amount;
                std::cout << "Enter transaction type (0-5): ";
                std::cin >> type;
                
                std::cout << "Enter amount in cents: ";
                std::cin >> amount;
                
                // Store transaction for later use in apply_all
                if (transaction_count < TX_CAPACITY) {
                    transaction_ids[transaction_count] = strdup(current_account->c_str());
                    transaction_types[transaction_count] = type;
                    transaction_amounts[transaction_count] = amount;
                    transaction_count++;
                }
                
                apply_one(account_ids.get(), account_balances.get(), AC_CAPACITY, account_count,
                         current_account->c_str(), type, amount);
                break;
            }
            
            case 4: // Apply All Transactions
            {
                std::cout << "\n--- Apply All Transactions ---" << std::endl;
                std::cout << "Applying " << transaction_count << " transactions..." << std::endl;
                
                for (int i = 0; i < transaction_count; i++) 
                {
                    std::cout << "Transaction " << (i + 1) << ": " << transaction_ids[i]
                              << ", Type: " << transaction_types[i]
                              << ", Amount: " << transaction_amounts[i] << std::endl;
                }
                
                apply_all(transaction_ids.get(), transaction_types.get(), transaction_amounts.get(), 
                         transaction_count, account_ids.get(), account_balances.get(), AC_CAPACITY, account_count);
                break;
            }
            
            case 5: // Get Balance of Account
            {
                std::cout << "\n--- Get Balance of Account ---" << std::endl;
                std::cout << "Enter account ID: ";
                std::cin >> *current_account;
                
                int balance = balance_of(account_ids.get(), account_balances.get(), account_count, current_account->c_str());
                std::cout << "Account " << *current_account << " balance: " << balance 
                          << " cents ($" << (balance / 100.0) << ")" << std::endl;
                break;
            }
            
            case 6: // Bank Summary
            {
                std::cout << "\n--- Bank Summary ---" << std::endl;
                std::unique_ptr<int> total_deposits = std::make_unique<int>(0);
                std::unique_ptr<int> total_withdrawals = std::make_unique<int>(0);
                std::unique_ptr<int> total_fees = std::make_unique<int>(0);
                std::unique_ptr<int> total_interest = std::make_unique<int>(0);
                std::unique_ptr<int> net_exposure = std::make_unique<int>(0);
                
                bank_summary(transaction_types.get(), transaction_amounts.get(), transaction_count,
                           account_balances.get(), account_count,
                           *total_deposits, *total_withdrawals, *total_fees, *total_interest, *net_exposure);
                
                std::cout << "Bank Summary Results:" << std::endl;
                std::cout << "Total Deposits: $" << (*total_deposits / 100.0) << std::endl;
                std::cout << "Total Withdrawals: $" << (*total_withdrawals / 100.0) << std::endl;
                std::cout << "Total Fees: $" << (*total_fees / 100.0) << std::endl;
                std::cout << "Total Interest: $" << (*total_interest / 100.0) << std::endl;
                std::cout << "Net Exposure: $" << (*net_exposure / 100.0) << std::endl;
                break;
            }
            
            case 7: // Show All Accounts
            {
                std::cout << "\n--- All Accounts ---" << std::endl;
                std::cout << "Total accounts: " << account_count << std::endl;
                for (int i = 0; i < account_count; i++) 
                {
                    std::cout << "Index " << i << ": " << account_ids[i] 
                              << " - " << account_balances[i] << " cents ($" 
                              << (account_balances[i] / 100.0) << ")" << std::endl;
                }
                break;
            }
            
            case 8: // Exit
            {
                std::cout << "\n--- Cleanup ---" << std::endl;
                // Cleanup dynamically allocated strings
                for (int i = 0; i < transaction_count; i++)
                {
                    free((void*)transaction_ids[i]);
                }
                std::cout << "Exiting... All memory managed by smart pointers!" << std::endl;
                return;
            }
            
            default:
                std::cout << "Invalid choice! Please enter 1-8." << std::endl;
                break;
        }
    }
}

/********************************************************************************************************************** */
/*This function is implemented this way to: provide the main application interface
It allows users to test individual ledger functions with full control over input.*/

void RoboBank_Ledger_APP()
{
    std::cout << "==================================================" << std::endl;
    std::cout << "ROBOBANK LEDGER FUNCTIONS TESTER" << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << "Test each ledger function individually with your own data!" << std::endl;
    
    test_ledger_functions();
}

