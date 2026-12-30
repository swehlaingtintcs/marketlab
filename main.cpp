#include <iostream> 
#include <string>
#include <cassert>
#include <stdexcept>
#include <sstream> 
#include "Order.h"
#include "OrderBook.h"
using namespace std; 

int main() { 
    OrderBook book; 
    string command; 

    while(getline(cin, command)) { 
        istringstream input(command); 
        string action; 

        input >> action; 

        if (action == "quit") { 
            break; 
        }

        else if (action == "show") { 
            book.printBook(cout); 
        }

        else if (action == "limit") { 
            string side; 
            int id, price, quantity; 

            if (!(input >> side >> id >> price >> quantity)) { 
                cout << "Format: limit <buy|sell> <id> <priceTicks> <quantity>\n"; 
                continue; 
            }

            Side orderSide;  
            if (side == "buy") { 
                orderSide = Side::Buy; 
            }
            else if (side == "sell") { 
                orderSide = Side::Sell; 
            }
            else { 
                cout << "Invalid order type\n"; 
                continue; 
            }

            Order order{id, orderSide, price, quantity}; 
            try { 
                auto trades = book.limitOrder(order); 
                for (const Trade& trade : trades) { 
                    cout << "Trade: buy #" << trade.buyOrderID 
                        << " matched sell #" << trade.sellOrderID 
                        << " | " << trade.filledQuantity << " shares" 
                        << " @ " << trade.executionPrice << " ticks\n"; 
                }
            }
            catch (const std::invalid_argument& error) { 
                cout << "Order rejected: " << error.what() << endl; 
            }
        }

        else if (action == "market") { 
            string side; 
            int id, quantity; 

            if (!(input >> side >> id >> quantity)) { 
                cout << "Format: limit <buy|sell> <id> <quantity>\n"; 
                continue; 
            }

            Side orderSide; 
            if (side == "buy") { 
                orderSide = Side::Buy; 
            }
            else if (side == "sell") { 
                orderSide = Side::Sell; 
            }
            else { 
                cout << "Invalid order type\n"; 
                continue; 
            }

            Order order{id, orderSide, 0, quantity}; 
            try { 
                auto trades = book.marketOrder(order); 
                for (const Trade& trade : trades) { 
                    cout << "Trade: buy #" << trade.buyOrderID 
                        << " matched sell #" << trade.sellOrderID 
                        << " | " << trade.filledQuantity << " shares" 
                        << " @ " << trade.executionPrice << " ticks\n"; 
                }
            }
            catch (const std::invalid_argument& error) { 
                cout << "Order rejected: " << error.what() << endl; 
            }
        }

        else { 
            cout << "Unknown command\n"; 
        }


    }
}