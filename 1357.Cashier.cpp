#include "shdstd-cpp.h"

using namespace std;

class Cashier {
private:
	unordered_map<int, int> priceMap;
	int discountTarget;
	int customerCount;
	int customerDiscount;
public:
	Cashier(int n, int discount, vector<int>& products, vector<int>& prices);
	double getBill(vector<int> product, vector<int> amount);
};

Cashier::Cashier(int n, int discount, vector<int> &products, vector<int> &prices) {
	discountTarget = n;
	customerCount = 0;
	customerDiscount = discount;

	int size = products.size();
	priceMap = unordered_map<int, int>();

	for (int i = 0; i < size; ++i) {
		int id = products[i] - 1;
		int price = prices[i];
		priceMap[id] = price;
	}
}

double Cashier::getBill(vector<int> product, vector<int> amount) {
	int32_t price = 0;
	for (int i = 0; i < product.size(); ++i) {
		int id = product[i] - 1;
		int a = amount[i];

		price += priceMap[id] * a;
	}

	double res = (double)price;
	if (++customerCount % discountTarget == 0) {
		return res * (((double)(100 - customerDiscount)) / 100);
	}
	return res;
}
