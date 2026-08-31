//Wallet system
//this project aims to make Wallet system

#include<iostream>
#include<string>
#include<memory>

//custom code!

class Wallet{

    protected:
        double balance = 0.0;

    private:
        std::string ownerName;
        std::string walletId;
    
    public:
    Wallet(std::string ownerName, std::string walletId) {
        this->ownerName = ownerName;
        this->walletId = walletId;
    }

    virtual ~Wallet() {}

    virtual bool processPayment (double amount) = 0; //virtual pure method which does not affect any external functions but still must be overrided


    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "Deposited: $" << amount << " | Current Balance: $" << balance << "\n";
        } else {
            std::cout << "Deposit amount must be positive!\n";
        }
    }


    void operator+(Wallet& other) {
        // Add other's balance to this balance
        this->balance += other.balance;
        // Reset other's balance to 0
        other.balance = 0.0;
        std::cout << "[Merge] Transferred all funds! Target Wallet Balance: $" << this->balance << "\n";
    }
    

    double getBalance() const { return balance; }

};


class PersonalWallet : public Wallet {
    private:
        double dailyLimit;
        double spentToday;
    
    public:
        PersonalWallet(std::string ownerName, std::string walletId, double limit) : Wallet(ownerName, walletId) {
            this->dailyLimit = limit;   // Sets the daily spending limit
            this->spentToday = 0.0;     // Every new wallet starts with $0 spent today
        }
    bool processPayment(double amount) override {
        if(this->balance>=amount && (this->spentToday+amount) <= dailyLimit){ 
            this->balance = this->balance - amount;
            this->spentToday = this->spentToday + amount;
            return 1;
        }
        else{std::cout<<"Not valid due to lack of balance!"; return 0;}
    }

};


class BuisnessWallet : public Wallet {
    private:
    double feePercentage = 0.02;
    double overdraftLimit = 500.00;

    public:
        BuisnessWallet(std::string ownerName, std::string walletId, double feePercentage, double overdraftLimit) : Wallet(ownerName, walletId){
            this->overdraftLimit = overdraftLimit;
            this->feePercentage = feePercentage;
        } 

    bool processPayment(double amount) override{
        auto fee = amount * feePercentage;
        double totalCost = amount + fee;
        if ((this->balance - totalCost) >= -overdraftLimit) {
            this->balance = this->balance - totalCost; // Deduct the total cost from balance
            return 1; // Payment successful
        } 
        else {std::cout << "Transaction rejected: Exceeds overdraft limit!";return 0;}


    }

};

//generated for sample runs!

int main() {
    //std::cout << "==================================================\n";
    std::cout << "SCENARIO 1: Testing Personal Wallet (Polymorphism)\n";
    //std::cout << "==================================================\n";

    // 1. Create a base pointer pointing to a PersonalWallet (Limit: $500)
    Wallet* userWallet = new PersonalWallet("James", "ktm1234", 500.00);

    // 2. Deposit $1000
    userWallet->deposit(1000.00);

    // 3. Attempt to pay $600 (Should FAIL -> exceeds daily limit of $500)
    std::cout << "\nAttempting $600 payment:\n";
    userWallet->processPayment(600.00);

    // 4. Attempt to pay $300 (Should SUCCEED -> within limit and has balance)
    std::cout << "\nAttempting $300 payment:\n";
    userWallet->processPayment(300.00);
    std::cout << "Wallet balance after payment: $" << userWallet->getBalance() << "\n";


    //std::cout << "\n==================================================\n";
    std::cout << "SCENARIO 2: Testing Business Wallet & Overdraft\n";
    //std::cout << "==================================================\n";

    // 5. Create a BusinessWallet (Fee: 2% i.e. 0.02, Overdraft: $500)
    BuisnessWallet bizWallet("Tech Corp", "biz5678", 0.02, 500.00);
    bizWallet.deposit(200.00);

    // 6. Demonstrate an Overdraft Transaction
    // Paying $600 with 2% fee cost = $612. 
    // Balance becomes: 200 - 612 = -412. This is valid since -$412 >= -$500 limit.
    std::cout << "\nAttempting $600 business payment (with fees):\n";
    bizWallet.processPayment(600.00);
    std::cout << "Business Wallet balance: $" << bizWallet.getBalance() << "\n";


    //std::cout << "\n==================================================\n";
    std::cout << "SCENARIO 3: Operator Overloading (Wallet Merge)\n";
    //std::cout << "==================================================\n";

    // Current Balances: PersonalWallet (userWallet) has $700. BusinessWallet has -$412.
    std::cout << "Before Merge:\n";
    std::cout << "Personal Wallet Balance: $" << userWallet->getBalance() << "\n";
    std::cout << "Business Wallet Balance: $" << bizWallet.getBalance() << "\n";

    // 7. Use overloaded + operator to merge userWallet into bizWallet
    // Math: -412.00 + 700.00 = 288.00
    bizWallet + (*userWallet); 

    std::cout << "\nAfter Merge:\n";
    std::cout << "Personal Wallet Balance: $" << userWallet->getBalance() << " (Should be 0)\n";
    std::cout << "Business Wallet Balance: $" << bizWallet.getBalance() << " (Should be 288)\n";


    // Clean up dynamic memory
    delete userWallet;

    return 0;
}