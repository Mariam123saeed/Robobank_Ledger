#include <iostream>
#include <cstring>
#include "Robobank_Ledger.hpp"
#include "Robobank_Calculator.hpp"

/***********************************************************************************************************************
 * Purpose: Locate where an account is stored in the accounts array. Returns its position or –1 if it does not exist.
 * Uses linear scan; compares C-strings; read-only.
 ***********************************************************************************************************************/

int find_account_index(const char** ac_account_id, int ac_count, const char* account_id)
{
    for (int i{0};i<ac_count ;i++)
    {
        if (std::strcmp(ac_account_id[i], account_id) == 0) 
        {
            return i;
        }
    }
    return -1;
}
/***********************************************************************************************************************
 * Purpose: Ensure an account exists in memory. If found, return its index; if missing, add it with balance = 0.
 * If not found, append account_id with starting balance 0 and increment ac_count.
 * Assume capacity is sufficient.
 ***********************************************************************************************************************/
int get_or_create_account(const char** ac_account_id, int* ac_balance, int ac_capacity, int& ac_count, const char* account_id) 
{
    // First, try to find existing account
    int index = find_account_index(ac_account_id, ac_count, account_id);
    
    if (index != -1) {
        return index; // Account exists
    }
    
    // Account doesn't exist - create new one
    if (ac_count >= ac_capacity) {
        std::cout << "Error: Account capacity exceeded!" << std::endl;
        return -1;
    }
    
    // Add new account
    ac_account_id[ac_count] = account_id; // Store the pointer (assuming account_id persists)
    ac_balance[ac_count] = 0; // Starting balance
    int new_index = ac_count;
    ac_count++; // Increment account count
    return new_index;
}
/***********************************************************************************************************************
 * Purpose: Apply a single transaction to an account. Calls the right Calculator function based on transaction type.
 * Reuses Calculator: 
 * - Deposit/Interest/TransferIn → apply_deposit
 * - Withdrawal/Fee/TransferOut → apply_withdrawal or apply_fee
 * Balance may go negative (overdraft rules are out of scope).
 ***********************************************************************************************************************/
void apply_one(const char** ac_account_id, int* ac_balance, int ac_capacity, int& ac_count, const char* account_id, int tx_type, int amount_cents)
{
    //get or creat the account :
    int account_index = get_or_create_account(ac_account_id,ac_balance,ac_capacity,ac_count,account_id);
    if(account_index == -1)
    {
        std::cerr << "Error: Failed to access account " << account_id << std::endl;
         return;
    }

    int current_balance = ac_balance[account_index];
     
    
    // Apply transaction based on type
    switch (tx_type) 
    {
        case TX_DEPOSIT:
        case TX_INTEREST:
        case TX_TRANSFER_IN:
            // Use deposit logic
            current_balance = apply_deposit(current_balance, amount_cents);
            break;
            
        case TX_WITHDRAWAL:
        case TX_TRANSFER_OUT:
            // Use withdrawal logic
            current_balance = apply_withdrawal(current_balance, amount_cents);
            break;
            
        case TX_FEE:
            // Use fee logic
            current_balance = apply_fee(current_balance, amount_cents);
            break;
            
        default:
            std::cout << "Error: Unknown transaction type " << tx_type << std::endl;
            return;
    }
    // Update the balance
    ac_balance[account_index] = current_balance;
    
    //output  
    std::cout << "Applied transaction: " << account_id 
              << " type=" << tx_type 
              << " amount=" << amount_cents 
              << " balance=" << current_balance << std::endl;

}
/***********************************************************************************************************************
 * Purpose: Process the entire transaction list. Loops over every transaction and updates account balances in order.
 * Deterministic: results depend only on the arrays' current order.
 ***********************************************************************************************************************/
void apply_all(const char** tx_account_id, const int* tx_type, const int* tx_amount_cents, int tx_count, 
               const char** ac_account_id, int* ac_balance, int ac_capacity, int& ac_count) {
    
    std::cout << "Processing " << tx_count << " transactions..." << std::endl;
    
    for (int i = 0; i < tx_count; i++)
     {
        const char* account_id = tx_account_id[i];
        int type = tx_type[i];
        int amount = tx_amount_cents[i];
        
        apply_one(ac_account_id, ac_balance, ac_capacity, ac_count, account_id, type, amount);
    }
    
    std::cout << "Completed processing " << tx_count << " transactions. Total accounts: " << ac_count << std::endl;
}
/***********************************************************************************************************************
 * Purpose: Get the current balance of one account. Returns its balance, or 0 if the account does not exist.
 * Read-only; uses find_account_index.
 ***********************************************************************************************************************/
int balance_of(const char** ac_account_id, const int* ac_balance, int ac_count, const char* account_id) {
    int index = find_account_index(ac_account_id, ac_count, account_id);
    
    if (index == -1) {
        return 0; // Account not found - return 0 (policy)
    }
    
    return ac_balance[index];
}
/***********************************************************************************************************************
 * Purpose: Generate totals across the whole bank. Gives total deposits, withdrawals, fees, interest, and net exposure.
 * Totals are as posted from transactions; net is sum of computed balances.
 ***********************************************************************************************************************/
void bank_summary(const int* tx_type, const int* tx_amount_cents, int tx_count, 
                  const int* ac_balance, int ac_count,
                  int& out_total_deposits, int& out_total_withdrawals, int& out_total_fees, 
                  int& out_total_interest, int& out_net_exposure) 
{
    
    // Initialize outputs
    out_total_deposits = 0;
    out_total_withdrawals = 0;
    out_total_fees = 0;
    out_total_interest = 0;
    out_net_exposure = 0;
    
    // Process transactions
    for (int i = 0; i < tx_count; i++) 
    {
        int type = tx_type[i];
        int amount = tx_amount_cents[i];
        
        switch (type) {
            case TX_DEPOSIT:
            case TX_TRANSFER_IN:
                out_total_deposits += amount;
                break;
                
            case TX_WITHDRAWAL:
            case TX_TRANSFER_OUT:
                out_total_withdrawals += amount;
                break;
                
            case TX_FEE:
                out_total_fees += amount;
                break;
                
            case TX_INTEREST:
                out_total_interest += amount;
                break;
        }
    }
    
    // Calculate net exposure (sum of all account balances)
    for (int i = 0; i < ac_count; i++) {
        out_net_exposure += ac_balance[i];
    }
}
