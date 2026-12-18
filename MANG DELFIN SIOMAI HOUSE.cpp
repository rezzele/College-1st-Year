// MANG DELFIN SIOMAI HOUSE
// CASHIER SYSTEM


#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <cstdlib>

using namespace std;

// -----------------------------
// DATA STRUCTURES
// -----------------------------

struct Product {
    string code;
    string name;
    string category;
    string servingDescription;
    int unitsPerServing;
    string unitName;
    int priceCentavos;
    int stock; // Stock is measured in servings, not individual pieces.
};

struct Order {
    Product product;
    int quantity; // Number of servings ordered.
};

// Sample product catalog. Prices and stock are example values.
vector<Product> products = {
    {"01", "PORK SIOMAI",        "SIOMAI",   "4 pcs",       4, "pcs",     3500, 60},
    {"02", "JAPANESE SIOMAI",    "SIOMAI",   "4 pcs",       4, "pcs",     4500, 50},
    {"03", "BEEF SIOMAI",        "SIOMAI",   "4 pcs",       4, "pcs",     4000, 45},
    {"04", "CHICKEN SIOMAI",     "SIOMAI",   "4 pcs",       4, "pcs",     3500, 55},
    {"05", "EXTRA RICE",         "ADD-ONS",  "1 cup",       1, "cup",    1500, 50},
    {"06", "EXTRA CHILI SAUCE",  "ADD-ONS",  "1 serving",   1, "serving", 500, 40},
    {"07", "GULAMAN",            "DRINKS",   "8 fl oz",     1, "cup",    1500, 40},
    {"08", "BOTTLED WATER",      "DRINKS",   "500 ml",      1, "bottle", 2000, 65}
};

// -----------------------------
// GENERAL HELPER FUNCTIONS
// -----------------------------

void clearScreen() {
    // ANSI clear-screen sequence. If your compiler/terminal does not
    // support ANSI, remove this function's cout line.
    cout << "\033[2J\033[H";
}

void pauseScreen() {
    cout << "\nPress ENTER to continue...";
    string ignored;
    if (!getline(cin, ignored)) {
        exit(0); // Input stream closed.
    }
}

string moneyText(int centavos) {
    ostringstream output;
    output << "PHP " << fixed << setprecision(2)
           << (centavos / 100.0);
    return output.str();
}

bool readInteger(const string& prompt, int& value) {
    string line;

    cout << prompt;
    if (!getline(cin, line)) {
        if (cin.eof()) {
            exit(0); // Input stream closed; avoid looping forever.
        }
        return false;
    }

    stringstream input(line);
    char extraCharacter;

    if (!(input >> value) || (input >> extraCharacter)) {
        return false;
    }

    return true;
}

bool parseMoneyToCentavos(const string& input, int& centavos) {
    // Accepts formats such as 100, 100.5, and 100.50.
    // Rejects negative values, commas, and more than two decimal places.
    if (input.empty()) {
        return false;
    }

    size_t decimalPoint = input.find('.');
    if (decimalPoint != string::npos &&
        input.find('.', decimalPoint + 1) != string::npos) {
        return false;
    }

    string pesosText = (decimalPoint == string::npos)
        ? input : input.substr(0, decimalPoint);
    string centsText = (decimalPoint == string::npos)
        ? "" : input.substr(decimalPoint + 1);

    if (pesosText.empty()) {
        pesosText = "0";
    }

    if (centsText.size() > 2) {
        return false;
    }

    for (char character : pesosText) {
        if (character < '0' || character > '9') {
            return false;
        }
    }

    for (char character : centsText) {
        if (character < '0' || character > '9') {
            return false;
        }
    }

    if (centsText.size() == 1) {
        centsText += "0";
    } else if (centsText.empty()) {
        centsText = "00";
    }

    long long pesos = 0;
    stringstream pesoParser(pesosText);
    if (!(pesoParser >> pesos) || pesos > 20000000LL) {
        return false;
    }

    int centavoPart = 0;
    stringstream centavoParser(centsText);
    if (!(centavoParser >> centavoPart)) {
        return false;
    }

    long long total = pesos * 100 + centavoPart;
    if (total > 2000000000LL) {
        return false;
    }

    centavos = static_cast<int>(total);
    return true;
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    if (!getline(cin, value)) {
        exit(0); // Input stream closed.
    }
    return value;
}

const Product* findProductByCode(const vector<Product>& catalog,
                                 const string& code) {
    for (const Product& product : catalog) {
        if (product.code == code) {
            return &product;
        }
    }
    return nullptr;
}

int findOrderIndex(const vector<Order>& orderList, const string& code) {
    for (size_t i = 0; i < orderList.size(); ++i) {
        if (orderList[i].product.code == code) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int calculateSubtotal(const vector<Order>& orderList) {
    int subtotal = 0;

    for (const Order& order : orderList) {
        subtotal += order.product.priceCentavos * order.quantity;
    }

    return subtotal;
}

// -----------------------------
// PRODUCT DISPLAY
// -----------------------------

void displayProductTable(const vector<Product>& catalog) {
    cout << left
         << setw(7)  << "CODE"
         << setw(24) << "PRODUCT"
         << setw(16) << "SERVING"
         << right
         << setw(14) << "PRICE"
         << setw(10) << "STOCK"
         << "\n";

    cout << string(71, '-') << "\n";

    string currentCategory;

    for (const Product& product : catalog) {
        if (product.category != currentCategory) {
            currentCategory = product.category;
            cout << "\n[" << currentCategory << "]\n";
        }

        cout << left
             << setw(7)  << product.code
             << setw(24) << product.name
             << setw(16) << product.servingDescription
             << right
             << setw(14) << moneyText(product.priceCentavos)
             << setw(10) << product.stock
             << "\n";
    }

    cout << "\nNOTE: Stock is counted by serving/order, not by individual pieces.\n";
}

void viewProducts(const vector<Product>& catalog) {
    clearScreen();
    cout << "===============================================\n";
    cout << "          MANG DELFIN SIOMAI HOUSE\n";
    cout << "               AVAILABLE PRODUCTS\n";
    cout << "===============================================\n\n";

    displayProductTable(catalog);
    pauseScreen();
}

// -----------------------------
// ORDER DISPLAY AND MANAGEMENT
// -----------------------------

void displayOrder(const vector<Order>& orderList) {
    cout << left
         << setw(7)  << "CODE"
         << setw(24) << "PRODUCT"
         << right
         << setw(9)  << "QTY"
         << setw(15) << "UNIT PRICE"
         << setw(15) << "AMOUNT"
         << "\n";

    cout << string(70, '-') << "\n";

    if (orderList.empty()) {
        cout << "Your order is currently empty.\n";
        return;
    }

    for (const Order& order : orderList) {
        int amount = order.product.priceCentavos * order.quantity;

        cout << left
             << setw(7)  << order.product.code
             << setw(24) << order.product.name
             << right
             << setw(9)  << order.quantity
             << setw(15) << moneyText(order.product.priceCentavos)
             << setw(15) << moneyText(amount)
             << "\n";

        cout << "       Serving: " << order.product.servingDescription
             << " x " << order.quantity << "\n";
    }

    cout << string(70, '-') << "\n";
    cout << right << setw(55) << "SUBTOTAL: "
         << moneyText(calculateSubtotal(orderList)) << "\n";
}

void addItem(vector<Order>& orderList, vector<Product>& catalog) {
    clearScreen();
    cout << "============== ADD ITEM ==============\n\n";
    displayProductTable(catalog);

    string code = readLine("\nEnter product code (X to go back): ");

    if (code == "x" || code == "X") {
        return;
    }

    Product* selectedProduct = nullptr;

    for (Product& product : catalog) {
        if (product.code == code) {
            selectedProduct = &product;
            break;
        }
    }

    if (selectedProduct == nullptr) {
        cout << "\nInvalid product code.\n";
        pauseScreen();
        return;
    }

    if (selectedProduct->stock <= 0) {
        cout << "\nThis product is out of stock.\n";
        pauseScreen();
        return;
    }

    cout << "\nSelected: " << selectedProduct->name
         << " (" << selectedProduct->servingDescription << ")"
         << "\nPrice per serving: "
         << moneyText(selectedProduct->priceCentavos)
         << "\nAvailable servings: " << selectedProduct->stock << "\n";

    int quantity;

    if (!readInteger("Enter quantity (servings): ", quantity) ||
        quantity <= 0 || quantity > selectedProduct->stock) {
        cout << "\nInvalid quantity. Enter a whole number from 1 to "
             << selectedProduct->stock << ".\n";
        pauseScreen();
        return;
    }

    int existingIndex = findOrderIndex(orderList, code);

    if (existingIndex >= 0) {
        orderList[existingIndex].quantity += quantity;
    } else {
        orderList.push_back({*selectedProduct, quantity});
    }

    // Reserve the selected stock for this current transaction.
    selectedProduct->stock -= quantity;

    cout << "\nItem successfully added to the order.\n";
    pauseScreen();
}

void removeItem(vector<Order>& orderList, vector<Product>& catalog) {
    clearScreen();
    cout << "============== REMOVE ITEM ==============\n\n";
    displayOrder(orderList);

    if (orderList.empty()) {
        pauseScreen();
        return;
    }

    string code = readLine("\nEnter product code to remove (X to go back): ");

    if (code == "x" || code == "X") {
        return;
    }

    int index = findOrderIndex(orderList, code);

    if (index < 0) {
        cout << "\nThat product is not in your current order.\n";
        pauseScreen();
        return;
    }

    int orderedQuantity = orderList[index].quantity;
    int quantity;

    if (!readInteger("Quantity to remove: ", quantity) ||
        quantity <= 0 || quantity > orderedQuantity) {
        cout << "\nInvalid quantity. Enter a number from 1 to "
             << orderedQuantity << ".\n";
        pauseScreen();
        return;
    }

    // Return removed servings to the product stock.
    for (Product& product : catalog) {
        if (product.code == code) {
            product.stock += quantity;
            break;
        }
    }

    orderList[index].quantity -= quantity;

    if (orderList[index].quantity == 0) {
        orderList.erase(orderList.begin() + index);
    }

    cout << "\nItem quantity successfully updated.\n";
    pauseScreen();
}

void cancelOrder(vector<Order>& orderList, vector<Product>& catalog) {
    if (orderList.empty()) {
        cout << "\nThere is no order to cancel.\n";
        pauseScreen();
        return;
    }

    string confirmation = readLine(
        "\nCancel this entire order? (Y/N): "
    );

    if (confirmation != "Y" && confirmation != "y") {
        cout << "\nCancellation stopped. Your order is unchanged.\n";
        pauseScreen();
        return;
    }

    // Restore every reserved item to stock.
    for (const Order& order : orderList) {
        for (Product& product : catalog) {
            if (product.code == order.product.code) {
                product.stock += order.quantity;
                break;
            }
        }
    }

    orderList.clear();
    cout << "\nOrder successfully cancelled.\n";
    pauseScreen();
}

// -----------------------------
// PAYMENT AND RECEIPT
// -----------------------------

void printReceipt(const vector<Order>& orderList,
                  int cashTendered,
                  int change,
                  int transactionNumber,
                  const string& paymentMode,
                  const string& referenceNumber) {
    clearScreen();

    int subtotal = calculateSubtotal(orderList);

    cout << "========================================\n";
    cout << "        MANG DELFIN SIOMAI HOUSE\n";
    cout << "              SALES RECEIPT\n";
    cout << "========================================\n";
    cout << "Transaction No.: " << transactionNumber << "\n";
    cout << "----------------------------------------\n";

    cout << left
         << setw(20) << "ITEM"
         << right
         << setw(5)  << "QTY"
         << setw(14) << "PRICE"
         << "\n";

    cout << "----------------------------------------\n";

    for (const Order& order : orderList) {
        int amount = order.product.priceCentavos * order.quantity;

        cout << left << setw(20) << order.product.name
             << right << setw(5) << order.quantity
             << setw(14) << moneyText(amount)
             << "\n";
        cout << "  " << order.product.servingDescription
             << " per serving\n";
    }

    cout << "----------------------------------------\n";
    cout << left << setw(25) << "SUBTOTAL:"
         << right << moneyText(subtotal) << "\n";
    cout << left << setw(25) << "TOTAL:"
         << right << moneyText(subtotal) << "\n";
    cout << left << setw(25) << "PAYMENT MODE:"
         << right << paymentMode << "\n";
    if (!referenceNumber.empty()) {
        cout << left << setw(25) << "REFERENCE NO.:"
             << right << referenceNumber << "\n";
    }
    cout << left << setw(25) << "AMOUNT PAID:"
         << right << moneyText(cashTendered) << "\n";
    cout << left << setw(25) << "CHANGE:"
         << right << moneyText(change) << "\n";

    cout << "========================================\n";
    cout << "       THANK YOU FOR YOUR VISIT!\n";
    cout << "========================================\n";

    pauseScreen();
}

// Payment mode selection. Returns false if the cashier chooses to go back.
bool selectPaymentMode(const vector<Order>& orderList, string& paymentMode) {
    while (true) {
        clearScreen();
        cout << "============ PAYMENT MODE ============\n\n";
        displayOrder(orderList);
        cout << "\nTOTAL PAYMENT: "
             << moneyText(calculateSubtotal(orderList)) << "\n\n";

        cout << "[1] CASH\n";
        cout << "[2] GCASH\n";
        cout << "[3] MAYA\n";
        cout << "[4] CREDIT/DEBIT CARD\n";
        cout << "[0] BACK TO ORDER MENU\n\n";

        int choice;

        if (!readInteger("Select payment mode: ", choice)) {
            cout << "\nInvalid input. Please enter a number.\n";
            pauseScreen();
            continue;
        }

        switch (choice) {
            case 1: paymentMode = "CASH";             return true;
            case 2: paymentMode = "GCASH";            return true;
            case 3: paymentMode = "MAYA";             return true;
            case 4: paymentMode = "CREDIT/DEBIT CARD"; return true;
            case 0: return false;
            default:
                cout << "\nPlease select an option from 0 to 4.\n";
                pauseScreen();
                break;
        }
    }
}

// Returns true if the sale was completed, false if the cashier cancelled
// the payment (the order stays open).
bool processPayment(const vector<Order>& orderList,
                    int transactionNumber,
                    const string& paymentMode) {
    clearScreen();

    cout << "============== CHECKOUT ==============\n\n";
    displayOrder(orderList);

    int total = calculateSubtotal(orderList);
    cout << "\nPAYMENT MODE:  " << paymentMode << "\n";
    cout << "TOTAL PAYMENT: " << moneyText(total) << "\n\n";

    // Cashless payments (GCash, Maya, card) are charged the exact total
    // and recorded with a reference number.
    if (paymentMode != "CASH") {
        string reference;

        while (true) {
            reference = readLine("Enter reference/approval number (X to go back): ");

            if (reference == "x" || reference == "X") {
                return false;
            }

            if (reference.empty()) {
                cout << "Reference number cannot be empty.\n";
                continue;
            }

            break;
        }

        printReceipt(orderList, total, 0, transactionNumber,
                     paymentMode, reference);
        return true;
    }

    while (true) {
        string cashInput = readLine("Enter cash tendered (PHP, X to go back): ");

        if (cashInput == "x" || cashInput == "X") {
            return false;
        }

        int cashCentavos;

        if (!parseMoneyToCentavos(cashInput, cashCentavos)) {
            cout << "Invalid cash amount. Please try again.\n";
            continue;
        }

        if (cashCentavos < total) {
            cout << "Insufficient payment. You still need "
                 << moneyText(total - cashCentavos) << ".\n";
            continue;
        }

        int change = cashCentavos - total;
        printReceipt(orderList, cashCentavos, change, transactionNumber,
                     paymentMode, "");
        return true;
    }
}

// -----------------------------
// TRANSACTION MENU
// -----------------------------

void newTransaction(vector<Product>& catalog, int& transactionNumber) {
    vector<Order> orderList;

    while (true) {
        clearScreen();

        cout << "===============================================\n";
        cout << "          MANG DELFIN SIOMAI HOUSE\n";
        cout << "                NEW TRANSACTION\n";
        cout << "===============================================\n\n";

        displayOrder(orderList);

        cout << "\n[1] ADD ITEM\n";
        cout << "[2] REMOVE ITEM\n";
        cout << "[3] CHECKOUT\n";
        cout << "[4] CANCEL ORDER\n";
        cout << "[0] RETURN TO MAIN MENU\n\n";

        int choice;

        if (!readInteger("Select an option: ", choice)) {
            cout << "\nInvalid input. Please enter a number.\n";
            pauseScreen();
            continue;
        }

        switch (choice) {
            case 1:
                addItem(orderList, catalog);
                break;

            case 2:
                removeItem(orderList, catalog);
                break;

            case 3:
                if (orderList.empty()) {
                    cout << "\nYou cannot checkout an empty order.\n";
                    pauseScreen();
                    break;
                }

                {
                    string paymentMode;

                    // Order menu -> payment mode -> checkout
                    if (!selectPaymentMode(orderList, paymentMode)) {
                        break; // Back to the order menu.
                    }

                    if (processPayment(orderList, transactionNumber, paymentMode)) {
                        ++transactionNumber;
                        return; // Sale completed; reserved stock remains deducted.
                    }
                }
                break;

            case 4:
                cancelOrder(orderList, catalog);
                if (orderList.empty()) {
                    return;
                }
                break;

            case 0:
                if (!orderList.empty()) {
                    cout << "\nYou still have items in your order.\n";
                    string answer = readLine(
                        "Return to main menu and cancel this order? (Y/N): "
                    );

                    if (answer == "Y" || answer == "y") {
                        for (const Order& order : orderList) {
                            for (Product& product : catalog) {
                                if (product.code == order.product.code) {
                                    product.stock += order.quantity;
                                    break;
                                }
                            }
                        }
                        return;
                    }
                } else {
                    return;
                }
                break;

            default:
                cout << "\nPlease select an option from 0 to 4.\n";
                pauseScreen();
                break;
        }
    }
}

// -----------------------------
// MAIN MENU
// -----------------------------

int main() {
    int transactionNumber = 1;
    bool running = true;

    while (running) {
        clearScreen();

        cout << "===============================================\n";
        cout << "          MANG DELFIN SIOMAI HOUSE\n";
        cout << "               CASHIER SYSTEM\n";
        cout << "===============================================\n\n";

        cout << "[1] NEW TRANSACTION\n";
        cout << "[2] VIEW PRODUCTS\n";
        cout << "[0] EXIT SYSTEM\n\n";

        int choice;

        if (!readInteger("Select an option: ", choice)) {
            cout << "\nInvalid input. Please enter a number.\n";
            pauseScreen();
            continue;
        }

        switch (choice) {
            case 1:
                newTransaction(products, transactionNumber);
                break;

            case 2:
                viewProducts(products);
                break;

            case 0:
                running = false;
                break;

            default:
                cout << "\nInvalid option. Select 0, 1, or 2.\n";
                pauseScreen();
                break;
        }
    }

    clearScreen();
    cout << "===============================================\n";
    cout << "    THANK YOU FOR USING OUR CASHIER SYSTEM!\n";
    cout << "===============================================\n";

    return 0;
}
