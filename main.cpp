#include <iostream> 
#include <cstdlib>
#include <ctime>
using std::string;
using std::cout;
using std::cin;
using std::endl;

struct Card{
    string rank;
    string suit;
    int value;
};

void dealCard(Card deck[], int& deckIndex, Card hand[], int& handSize){
    hand[handSize]=deck[deckIndex];
    handSize++;
    deckIndex++;
}


void printHand(const Card arr[], int size){
    // print array
    for (int i=0; i<size; i++){
        if (i==size-1){
            cout << arr[i].rank << " of " << arr[i].suit << "s";
        }
        else{
            cout << arr[i].rank << " of " << arr[i].suit << "s, ";
        }
    }
}

void shuffleDeck(Card arr[]){
    //bubble sort except swap with rand index
    for (int i = 51; i > 0; i--) {
        int j= rand() % (i + 1);
        Card temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void buildDeck(Card arr[]){
    // Loop through array of size 52 and randomly 
    // assign each index a card value
    string suits[4] = { "Heart", "Diamond", "Club", "Spade" };
    string ranks[13] = { "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King" };
    int values[13]   = {  11,    2,   3,   4,   5,   6,   7,   8,   9,  10,   10,     10,      10   };

    int index = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            arr[index].suit = suits[s];
            arr[index].rank = ranks[r];
            arr[index].value = values[r];
            index++;
        }
    }
    //ai assisted
}

int handTotal(Card arr[], int size){
    int sum=0;
    for (int i=0; i<size; i++){
        sum+=arr[i].value;
    }
    return sum;
}

int main(){

    srand(time(0)); 
    const int max=12;
    int play=1;
    int balance=100;

    while (play==1 && balance>0){
        Card deck[52];
        buildDeck(deck);
        shuffleDeck(deck);
        int deckIndex=0;
        int playerHandSize=0;
        int dealerHandSize=0;
        Card playerHand[max];
        Card dealerHand[max];

        cout << endl << endl << " ---- Welcome to Blackjack ----" << endl;
        cout << "Starting balance: $" << balance << endl;
        cout << "Enter bet amount ($): ";
        int bet;
        cin >> bet;
        cout << endl;
        while (bet>balance || bet<=0){
            if (bet>balance){
                cout << "You don't have enough in your balance!" << endl;
            }
            else{
                cout << "Enter a valid bet amount." << endl;
            }
            cout << "Enter bet amount ($): ";
            cin >> bet;
        }
    
        cout << endl << " ---- Dealing Cards ----" << endl;
        dealCard(deck, deckIndex, playerHand, playerHandSize);
        dealCard(deck, deckIndex, playerHand, playerHandSize);
        cout << endl << "Your hand: ";
        printHand(playerHand, playerHandSize);
        cout << endl << "Total: " << handTotal(playerHand, playerHandSize) << endl;
        dealCard(deck, deckIndex, dealerHand, dealerHandSize);
        dealCard(deck, deckIndex, dealerHand, dealerHandSize);
        cout << "Dealer's hand: " << dealerHand[0].rank << " of " << dealerHand[0].suit << "s, [Hidden Card]" << endl;

        int hit=2;
        cout << endl << "Would you like to (1) hit or (2) stay?: " << endl;
        cin >> hit;
        while (hit==1){
            dealCard(deck, deckIndex, playerHand, playerHandSize);
            cout << "You drew: " << playerHand[playerHandSize-1].rank << " of " << playerHand[playerHandSize-1].suit << "s. " << endl;
            printHand(playerHand, playerHandSize);
            cout << endl << "Total: " << handTotal(playerHand, playerHandSize) << endl;

            if (handTotal(playerHand, playerHandSize)==21){
                cout <<"Blackjack!" << endl;
                hit=2;
            }
            else if (handTotal(playerHand, playerHandSize)>21){
                cout << "Bust!" << endl;
                hit=2;
            }
            else{
                cout << endl << "Would you like to (1) hit or (2) stay?: " << endl;
                cin >> hit;
            }
        }
        
        if (handTotal(playerHand, playerHandSize)<=21){
            cout << endl << "Dealer's turn: " << endl;
            while (handTotal(dealerHand, dealerHandSize)< 17){
                dealCard(deck,deckIndex,dealerHand, dealerHandSize);
                cout << "Dealer draws: " << dealerHand[dealerHandSize-1].rank << " of " << dealerHand[dealerHandSize-1].suit << "s." << endl;
            }
            printHand(dealerHand, dealerHandSize);
            cout << endl << "Total: " << handTotal(dealerHand, dealerHandSize) << endl;
        }
        
        cout << endl;
        if (handTotal(playerHand, playerHandSize)>21){
            cout << "You lose!" << endl;
            balance-=bet;
        }
        else if (handTotal(dealerHand, dealerHandSize)>21 || handTotal(playerHand, playerHandSize) > handTotal(dealerHand, dealerHandSize)){
            cout << "You win!" << endl;
            balance+=bet;
        }
        else if (handTotal(dealerHand, dealerHandSize)==handTotal(playerHand, playerHandSize)){
            cout << "It's a tie!";

        }
        else{
            cout << "You lose!" << endl;
            balance-=bet;
        }

        cout << endl << "New balance: $" << balance <<endl;
        if (balance==0){
            cout <<"Sorry, you're out of money! But we'll give you 10$ if you want to keep playing." << endl;
            balance+=10;
        }
    cout << "Would you like to play again? 1 for yes, 2 for no: ";
    cin >> play;
    }
    return 0;
}