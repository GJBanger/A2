#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>
#include <fstream>

class ArrayGenerator {
private:
    std::mt19937 gen;
public:
    ArrayGenerator() : gen(std::random_device{}()) {}
    std::vector<int> generateRandomArray(int size, int minVal = 0, int maxVal = 6000) {
        std::uniform_int_distribution<int> dist(minVal, maxVal);
        std::vector<int> arr(size);
        for (int i = 0; i < size; ++i) {
            arr[i] = dist(gen);
        }
        return arr;
    }
    std::vector<int> generateReversedArray(int size) {
        std::vector<int> arr = generateRandomArray(size);
        std::sort(arr.rbegin(), arr.rend());
        return arr;
    }
    std::vector<int> generateAlmostSortedArray(int size, int swapsCount = 10) {
        std::vector<int> arr = generateRandomArray(size);
        std::sort(arr.begin(), arr.end());
        std::uniform_int_distribution<int> dist(0, size - 1);
        for (int i = 0; i < swapsCount; ++i) {
            int idx1 = dist(gen);
            int idx2 = dist(gen);
            std::swap(arr[idx1], arr[idx2]);
        }
        return arr;
    }
};

class SortTester {
private:
    template<typename T>
    static void merge(std::vector<T>& arr, int left, int mid, int right) {
        std::vector<T> temp(right - left + 1);
        int i = left, j = mid + 1, k = 0;
        
        while (i <= mid && j <= right) {
            if (arr[i] <= arr[j]) temp[k++] = arr[i++];
            else temp[k++] = arr[j++];
        }
        
        while (i <= mid) temp[k++] = arr[i++];
        while (j <= right) temp[k++] = arr[j++];
        
        for (int p = 0; p < k; p++) {
            arr[left + p] = temp[p];
        }
    }

    template<typename T>
    static void insertionSort(std::vector<T>& arr, int left, int right) {
        for (int i = left + 1; i <= right; i++) {
            T key = arr[i];
            int j = i - 1;
            while (j >= left && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

public:
    template<typename T>
    static void mergeSort(std::vector<T>& arr, int left, int right) {
        if (left >= right) return;
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }

    template<typename T>
    static void hybridSort(std::vector<T>& arr, int left, int right, int threshold) {
        if (right - left + 1 <= threshold) {
            insertionSort(arr, left, right);
            return;
        }
        
        int mid = left + (right - left) / 2;
        hybridSort(arr, left, mid, threshold);
        hybridSort(arr, mid + 1, right, threshold);
        merge(arr, left, mid, right);
    }

    template<typename Func>
    static long long measureTime(Func sortFunc, std::vector<int>& arr) {
        auto start = std::chrono::high_resolution_clock::now();
        sortFunc();
        auto elapsed = std::chrono::high_resolution_clock::now() - start;
        return std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
    }
};

void runExperiments() {
    ArrayGenerator generator;
    const int minSize = 500;
    const int maxSize = 100000;
    const int step = 100;
    const int repeats = 5;
    
    std::vector<int> thresholds = {5, 10, 20, 30, 50};
    
    std::ofstream out("results.csv");
    out << "ArrayType,Size,Threshold,Time\n";
    
    for (int size = minSize; size <= maxSize; size += step) {
        std::cout << "Testing size: " << size << std::endl;
        std::vector<std::vector<int>> testArrays = {
            generator.generateRandomArray(size),
            generator.generateReversedArray(size),
            generator.generateAlmostSortedArray(size)
        };
        
        std::vector<std::string> types = {"Random", "Reversed", "AlmostSorted"};
        
        for (int i = 0; i < testArrays.size(); i++) {
            long long totalTime = 0;
            for (int r = 0; r < repeats; r++) {
                auto arr = testArrays[i];
                totalTime += SortTester::measureTime([&]() {
                    SortTester::mergeSort(arr, 0, arr.size() - 1);
                }, arr);
            }
            out << types[i] << "," << size << ",Standard," << totalTime/repeats << "\n";
            for (int threshold : thresholds) {
                totalTime = 0;
                for (int r = 0; r < repeats; r++) {
                    auto arr = testArrays[i];
                    totalTime += SortTester::measureTime([&]() {
                        SortTester::hybridSort(arr, 0, arr.size() - 1, threshold);
                    }, arr);
                }
                out << types[i] << "," << size << "," << threshold << "," << totalTime/repeats << "\n";
            }
        }
    }
    out.close();
}

int main() {
    runExperiments();
    return 0;
}