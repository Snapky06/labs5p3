#include "order.h"
#include <QCoreApplication>
#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std::chrono;

std::vector<order> generateOrders(int n){
    std::vector<order> orders;
    srand(static_cast<unsigned>(time(nullptr)));
    for(int i = 0 ; i < n ; i++){
        order o;
        o.id = static_cast<int>(i);
        o.amount = 10.0 + (rand() % 500);
        o.isInternational = (rand() % 10 < 3);
        orders.push_back(o);
    }
    return orders;
}

void sequential(std::vector<order>& orders){
    long long totalSales = 0;
    long long domesticSales = 0;
    long long internationalSales = 0;

    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();

    for(const auto& o : orders){
        totalSales += o.amount;
        if(o.isInternational){
            internationalSales += o.amount;
        }else{
            domesticSales += o.amount;
        }
    }

    auto elapsed = duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count();

    std::cout << "---Sequential---\n" ;
    std::cout << "\n---Total Sales -> " << totalSales;
    std::cout << "\n---Domestic Sales -> " << domesticSales;
    std::cout << "\n---International Sales -> " << internationalSales;
    std::cout << "\n---How Long Did Sequential Take ->" << elapsed << "ms";
    std::cout << "\n------------------------------------" << std::endl;
}

void workerFunction(const std::vector<order>& orders,
                    size_t start, size_t end,
                    long long& globalTotal,
                    long long& globalDomestic,
                    long long& globalInternational,
                    std::mutex& mtx){

    long long localTotal = 0;
    long long localDomestic = 0;
    long long localInternational = 0;

    for(size_t i = start; i < end; i++){
        const auto& o = orders[i];
        localTotal += o.amount;
        if(o.isInternational){
            localInternational += o.amount;
        }else{
            localDomestic += o.amount;
        }
    }

    std::lock_guard<std::mutex> lock(mtx);
    globalTotal += localTotal;
    globalDomestic += localDomestic;
    globalInternational += localInternational;
}

void parallel(std::vector<order>& orders){
    long long totalSales = 0;
    long long domesticSales = 0;
    long long internationalSales = 0;
    std::mutex mtx;
    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();

    size_t numThreads = std::thread::hardware_concurrency();
    if(numThreads == 0) numThreads = 4;

    std::vector<std::thread> threads;
    size_t baseChunk = orders.size() / numThreads;

    for(size_t i = 0; i < numThreads; i++){
        size_t start = i * baseChunk;
        size_t end;
        if (i == numThreads - 1) {
            end = orders.size();
        } else {
            end = (i + 1) * baseChunk;
        }

        threads.emplace_back(workerFunction,
                             std::cref(orders),
                             start,
                             end,
                             std::ref(totalSales),
                             std::ref(domesticSales),
                             std::ref(internationalSales),
                             std::ref(mtx));
    }

    for(auto& t : threads){
        t.join();
    }

    auto elapsed = duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count();

    std::cout << "---Parallel---\n" ;
    std::cout << "\n---Total Sales -> " << totalSales;
    std::cout << "\n---Domestic Sales -> " << domesticSales;
    std::cout << "\n---International Sales -> " << internationalSales;
    std::cout << "\n---How Long Did Parallel Take ->" << elapsed << "ms";
    std::cout << "\n------------------------------------" << std::endl;
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    auto orders = generateOrders(20000000);

    sequential(orders);
    parallel(orders);

    return 0;
}
