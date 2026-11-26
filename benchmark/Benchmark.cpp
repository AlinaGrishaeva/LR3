#include <benchmark/benchmark.h>
#include <string>

#include "Array.h"
#include "ForwardList.h"
#include "DoublyList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "StringSet.h"

static void ArrayPushBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        Array data;
        for (int i = 0; i < 1000; ++i) data.push("value");
        benchmark::DoNotOptimize(data.length());
    }
}
BENCHMARK(ArrayPushBenchmark);

static void ForwardListPushBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        ForwardList data;
        for (int i = 0; i < 1000; ++i) data.pushTail("value");
        benchmark::DoNotOptimize(data.toArray().size());
    }
}
BENCHMARK(ForwardListPushBenchmark);

static void DoublyListPushBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        DoublyList data;
        for (int i = 0; i < 1000; ++i) data.pushTail("value");
        benchmark::DoNotOptimize(data.toArray().size());
    }
}
BENCHMARK(DoublyListPushBenchmark);

static void QueuePushBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        Queue data;
        for (int i = 0; i < 1000; ++i) data.push("value");
        benchmark::DoNotOptimize(data.toArray().size());
    }
}
BENCHMARK(QueuePushBenchmark);

static void StackPushBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        Stack data;
        for (int i = 0; i < 1000; ++i) data.push("value");
        benchmark::DoNotOptimize(data.toArray().size());
    }
}
BENCHMARK(StackPushBenchmark);

static void HashTableInsertBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        HashTable data(2003);
        for (int i = 0; i < 1000; ++i) {
            data.insertLinear(std::to_string(i), "value");
        }
        benchmark::DoNotOptimize(data.toArray().size());
    }
}
BENCHMARK(HashTableInsertBenchmark);

static void AVLTreeInsertBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        AVLTree data;
        for (int i = 0; i < 1000; ++i) data.insert(std::to_string(i));
        benchmark::DoNotOptimize(data.toArray().size());
    }
}
BENCHMARK(AVLTreeInsertBenchmark);

static void StringSetInsertBenchmark(benchmark::State& state) {
    for (auto _ : state) {
        StringSet data;
        for (int i = 0; i < 1000; ++i) data.add(std::to_string(i));
        benchmark::DoNotOptimize(data.size());
    }
}
BENCHMARK(StringSetInsertBenchmark);
