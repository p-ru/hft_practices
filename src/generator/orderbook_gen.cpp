#include <iostream>
#include <random>
#include <algorithm>
#include <map>

using namespace std;

#define NUM_ENTRIES 1000000

class OrderBook {
    multimap<int,int> orders;
    int n_shares = 0;
public:
    void add(int price, int size) {
        orders.emplace(price, size);
        n_shares += size;
    }
    void remove( int pos ) {
        auto it = orders.begin();
        advance(it, pos);
        n_shares -= it->second;
        orders.erase(it);
    }
    int buy(int shares) {
        n_shares -= shares;
        int cost = 0;
        while( shares>0 ) {
            auto it = orders.begin();
            int size = min(shares, it->second);
            shares -= size;
            cost += size*it->first;
            it->second -= size;
            if( it->second==0 )
                orders.erase(it);
        }
        return cost;
    }
    int num_orders() const {
        return orders.size();
    }
    int num_shares() const {
        return n_shares;
    }
};

int main() {

    // order book
    OrderBook ob;

    // rng
    std::random_device rd;
    mt19937 mt1(rd());
    uniform_real_distribution<double> prob(0.0,1.0);

    int n_lines = 0;
    int price_median = 1000;

    while( true ) {
        //cout << "debug: orders=" << ob.num_orders() << " shares=" << ob.num_shares() << " ";
        
        // the last transaction is a buy of a large number of shares, 
        // to prevent hacks keeping only small portion of the order book
        if (++n_lines == NUM_ENTRIES) {
            uniform_int_distribution<int> last_order_size_gen(ob.num_shares()*5/10,ob.num_shares()*9/10);
            int shares_to_buy = last_order_size_gen(mt1);
            ob.buy(shares_to_buy);
            cout << "= " << shares_to_buy << endl;
            break;
        }

        // 2% chance of a buy on 1000 orders
        double buy_threshold = 0.02 * ob.num_orders() / 1000.0;
        if (prob(mt1) < buy_threshold && ob.num_shares() > 0) { 
            // buy some shares - smaller amounts more aften than larger
            double p = prob(mt1); // 0..1
            int shares_to_buy = max(1, (int)(ob.num_shares()/4*(p*p))); // up to a quarter of the order book
            ob.buy(shares_to_buy);
            cout << "= " << shares_to_buy << endl;
            continue;
        } 
        
        // 50% chance of remove on 1000 orders
        double remove_threshold = 0.5 * ob.num_orders()/1000.0;
        if( prob(mt1) < remove_threshold && ob.num_orders()>0 ) {
            // remove order
            int pos = uniform_int_distribution<int>(0,ob.num_orders()-1)(mt1);
            ob.remove(pos);
            cout << "- " << pos << endl;
            continue;
        }
        
        // random walk for price median, don't go below 500
        if( price_median<500 || prob(mt1) < 0.5 )
            price_median++;
        else
            price_median--;

        // price as normal distribution around median
        normal_distribution<double> price_dist(price_median,price_median/10.0);
        int price = max(1, (int)price_dist(mt1) );

        // size from 1 to 500 shares
        uniform_int_distribution<int> add_order_size(1,500); 
        int size = add_order_size(mt1);

        // add order
        ob.add(price, size);
        cout << "+ " << price << " " << size << endl;
    }

    // buy 1000 shares and report the total cost to stderr
    cerr << ob.buy(1000) << endl;
    return 0;
}
