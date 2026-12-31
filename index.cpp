#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <chrono>

//Eyyow
//Eyyow
//Eyyow
//Eyyow
//Eyyow
//Eyyow
//Yo King
//Yo King
//Yo King
//Yo King


// category
const std::string categories[] = {"Makanan dan Minuman", "Tagihan", "Hiburan", "Pendidikan"};

// item structure
struct Item{
    std::string name;
    int qty;
    int price;
    int category;
};

// item transaction
struct Transaction{
    std::string name;
    Item items[10];
    int qty;
    int nominal;
};

void printTitle(std::string text){
    for(auto &i : text ){
        i = (char) toupper(i);
    }
    std::cout << "---------------------------------------+ \n" 
    << text
    << "\n---------------------------------------+" << "\n";

}

// void printLabel(std::string label, std::string content){
//     std::cout << label << ": " << content << "\n";
// }

// void printLabel(std::string label, int content){
//     std::cout << label << ": " << content << "\n";
// }

void printText(std::string text, bool newline = false){
    std::cout << text;
    if(!newline) std::cout << "\n";
}

void inputData(std::string label, std::string &content){
    printText(label, true);
    std::cin >> content;
}

void inputData(std::string label, char &content){
    printText(label, true);
    std::cin.ignore();
    do{
        std::cin >> content;

        if(std::to_string(content).empty()){
            printText("Please fill in the blank!\n" + label, true);
            std::cin.clear(); 
            std::cin.ignore(10000, '\n');
        }
    }while(std::to_string(content).empty());
}

void inputData(std::string label, int &content){
    printText(label, true);
    while(!(std::cin >> content)){
        printText("Input only numbers!\n" + label, true);
        std::cin.clear(); 
        std::cin.ignore(10000, '\n'); 
    }
}

// show all categories available
void categoryList(){
    printText("Category List");
    for(int i = 0; i < 4; i++){
        printText(std::to_string((i+1)) + ". " + categories[i] + " | ", true);
    }
}

// show all trancastions available
void transactionList(const Transaction data[], int iteration){
    for(int i = 0; i <= iteration-1; i++){ //noted
        printText(std::to_string((i+1)) + ". " + 
        data[i].name + // Transaction name
        ": Rp" + std::to_string(data[i].nominal) + // transaction nominal
        " (" + std::to_string(data[i].qty) + " items) - "); // item(s) in one treansaction
    }
}


void addTransaction(Transaction data[], int iteration){

    // trans name
    data[iteration].name = "TRANS " + std::to_string(iteration); 
    printText("\n> Transaction Name: " + data[iteration].name);
    
    // add items
    printText("\n> Add Items");
    unsigned int iterationItems = 0, nominalTransaction = 0;
    char decision;
    do{
        printText("  Item " + std::to_string(iterationItems+1));
        inputData("  Name: ", data[iteration].items[iterationItems].name);
        inputData("  Quantity: ", data[iteration].items[iterationItems].qty);
        inputData("  Price (per 1): ", data[iteration].items[iterationItems].price);

        // enter category
        categoryList();
        do{
            inputData("Category (1-4): ", data[iteration].items[iterationItems].category);
            if(data[iteration].items[iterationItems].category > 4 || data[iteration].items[iterationItems].category < 0){
                printText("Input only numbers in between 1-4!");
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
        }while(data[iteration].items[iterationItems].category > 4 || data[iteration].items[iterationItems].category < 0);

        int nominalItem = data[iteration].items[iterationItems].price * data[iteration].items[iterationItems].qty;
        nominalTransaction += nominalItem;

        iterationItems++;
        if(iterationItems > 0 && iterationItems < 10){
            bool error;
            do{
                inputData("\nAdd more item? (Y/N): ", decision);
                error = (decision != 'Y' && decision != 'y') && (decision != 'N' && decision != 'n');
                if(error == true){
                    printText("Input only \'Y\'/\'N\'\n");
                }
            } while(error == true);

        }
    } while ((decision == 'Y' || decision == 'y'));

    // automatically input transaction quantity & nominal
    data[iteration].nominal = nominalTransaction;
    data[iteration].qty = (iterationItems > 10 ? 10 : iterationItems) ;

    printText("\nYour transaction added successfully\n");
}


void sortingByName(const Transaction data[], int iteration);
void sortingByNominal(const Transaction data[], int iteration);

void showTransactionDetail(const Transaction data[], int transactionIndex);

void showTransactions(const Transaction data[], int iteration){
    
    if(iteration == 0){
        printText("No data yet");
    }

    transactionList(data, iteration);

    int showAction;
    bool showMenu_status = true;
    do{
        printText("\nMenu Lanjutan");
        printText("1. Filter by Day");
        printText("2. Sort by Nominal");
        printText("3. Show detail");
        printText("4. Quit");

        inputData("\n> Enter menu (1-4): ", showAction);

        switch (showAction){
        case 1:
            printText("\nFilter by Day");
            // sortingByName(data, iteration);
        break;
        
        case 2:
            printText("\nSorting by Nominal");
            // sortingByNominal(data, iteration);
        break;

        case 3:
            int transactionIndex;
            printText("\nTransaction Detail");
            transactionList(data, iteration);

            do{
                do {
                    printText("\n(Enter 0 to skip)");
                    inputData("> Transaction detail (numbers) : ", transactionIndex);
                    if(transactionIndex < 0 || transactionIndex > iteration){
                        printText("Input only numbers in between 0-" + std::to_string(iteration));
                        std::cin.clear(); 
                        std::cin.ignore(10000, '\n'); 
                    }
                } while(transactionIndex < 0 || transactionIndex > iteration);

                if(transactionIndex > 0){
                    showTransactionDetail(data, transactionIndex);
                }
            }while(transactionIndex != 0);
        break;

        default:
            printText("Goodbye");
            showMenu_status = false;
        break;
        }


    }while(showMenu_status);

    
}

void showTransactionDetail(const Transaction data[], int transactionIndex){
    std::string title = data[transactionIndex-1].name;
    for(auto &i : title ){
        i = (char) toupper(i);
    }
    printText("\n" + title + " (Rp" + std::to_string(data[transactionIndex-1].nominal) + ")");
    
    printText("List Item");
    int j = 0;
    for(Item item : data[transactionIndex-1].items){
        if(j++ >= data[transactionIndex-1].qty) break;

        printText(std::to_string(j) + ".  ", true);
        printText(item.name + "\t", true);
        printText(std::to_string(item.qty) + "x ", true);
        printText("Rp" + std::to_string(item.price), true);
        printText("\tsubtotal: Rp" + std::to_string(item.qty * item.price), true);
        printText("\t(" + categories[item.category-1] + ")");
    }

}

void menu(bool &statusOperation, int &selectedAction, Transaction data[], int &iterationTransaction){
    printTitle("Smart Dompet");
    printText("Choose Menu");
    printText("1. Add Transaction");
    printText("2. Show Transactions");
    printText("3. Quit");
    
    inputData("Enter menu (1-3): ", selectedAction);

    switch (selectedAction){
    case 1:
        printText("\nNew Transaction");
        printText("---------------------------------------+");
        addTransaction(data, iterationTransaction++);
        // iterationTransaction++;
        // printText("---------------------------------------+");
        break;

    case 2:
        printText("\nTransactions List");
        printText("---------------------------------------+");
        showTransactions(data, iterationTransaction);
        // printText("---------------------------------------+");
        break;
    
    default:
        printText("Goodbye");
        statusOperation = false;
        break;
    }
}

int main(){
    Transaction transaction[15];
    int selectedAction;
    int iterationTransaction = 0;

    bool statusOperation = true;

    // printTitle("Smart Dompet");

    while(statusOperation){
        menu(statusOperation, selectedAction, transaction, iterationTransaction);
    }
} 