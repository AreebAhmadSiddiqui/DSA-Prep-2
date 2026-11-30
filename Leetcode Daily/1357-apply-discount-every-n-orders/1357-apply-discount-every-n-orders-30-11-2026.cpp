class Cashier {
public:
    // Just follow whatever is said in the question

    int cnt;
    unordered_map<int,int> mp; // product -> price (O(1) lookup)
    int disc;
    int n;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        cnt=0;
        disc=discount;
        for(int i=0;i<products.size();i++){
            mp[products[i]]=prices[i];
        } 
        this->n=n;   
    }
    
    double getBill(vector<int> product, vector<int> amount) {

        cnt++; // increase the customer cnt;
        double bill=0;
        for(int i=0;i<product.size();i++){
            bill+=amount[i]*mp[product[i]];
        }

        if(cnt==n){ // give discount
            bill=bill*((100-disc)/100.0);
            cnt=0; // reset
        }

        return bill;

    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */